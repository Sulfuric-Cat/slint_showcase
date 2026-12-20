#include "showcase/app/application.h"
#include "showcase/controllers/input_controller.h"

#include <catch2/catch_test_macros.hpp>

#include <slint-testing.h>

#include <string>
#include <string_view>

using showcase::Application;
using showcase::BackendInfo;
using showcase::core::Options;

namespace {

const BackendInfo testing_backend { .description = "testing backend", .custom_platform = false };

std::string title_at(const std::shared_ptr<slint::Model<ui::TodoItem>> &items, size_t row)
{
    const auto item = items->row_data(row);
    return item ? std::string(std::string_view(item->title)) : std::string("<no row>");
}

std::string cell(const Application &app, size_t row, size_t column)
{
    const auto rows = app.window()->global<ui::TableStore>().get_rows();
    const auto line = rows->row_data(row);
    if (!line)
        return "<no row>";
    const auto item = (*line)->row_data(column);
    return item ? std::string(std::string_view(item->text)) : std::string("<no cell>");
}

} // namespace

TEST_CASE("globals written in Slint are callable from C++", "[globals]")
{
    Application app(Options {}, testing_backend);
    const auto &counter = app.window()->global<ui::Counter>();

    CHECK(counter.get_value() == 3);
    CHECK_FALSE(counter.get_is_even());
    counter.invoke_add(5);
    CHECK(counter.get_value() == 8);
    CHECK(counter.get_is_even());
    CHECK(counter.invoke_squared() == 64);
}

TEST_CASE("the to-do list is sorted by priority and then by title", "[models]")
{
    Application app(Options {}, testing_backend);
    const auto &store = app.window()->global<ui::TodoStore>();

    CHECK(store.get_total() == 6);
    CHECK(store.get_open() == 4);
    const auto items = store.get_items();
    REQUIRE(items->row_count() == 6);
    CHECK(title_at(items, 0) == "Sketch the user interface");
    CHECK(title_at(items, 1) == "Write the business logic in C++");
    CHECK(title_at(items, 5) == "Translate the application");
}

TEST_CASE("filter and sort criteria are applied by the proxy models", "[models]")
{
    Application app(Options {}, testing_backend);
    const auto &store = app.window()->global<ui::TodoStore>();

    SECTION("text filter, ignoring case")
    {
        store.set_filter_text("THE");
        store.invoke_criteria_changed();
        // "Read the Slint documentation", "Sketch the user interface",
        // "Write the business logic in C++", "Translate the application"
        CHECK(store.get_items()->row_count() == 4);
        // Counts describe the whole list, not the filtered view.
        CHECK(store.get_total() == 6);
    }

    SECTION("hiding finished entries")
    {
        store.set_hide_done(true);
        store.invoke_criteria_changed();
        CHECK(store.get_items()->row_count() == 4);
    }

    SECTION("without sorting the source order is kept")
    {
        store.set_by_priority(false);
        store.invoke_criteria_changed();
        CHECK(title_at(store.get_items(), 0) == "Read the Slint documentation");
        CHECK(title_at(store.get_items(), 5) == "Ship it");
    }

    SECTION("a filter that matches nothing gives an empty list")
    {
        store.set_filter_text("no such entry");
        store.invoke_criteria_changed();
        CHECK(store.get_items()->row_count() == 0);
    }
}

TEST_CASE("to-do entries can be added and edited and removed", "[models]")
{
    Application app(Options {}, testing_backend);
    const auto &store = app.window()->global<ui::TodoStore>();

    store.invoke_add("Aardvark first", 1);
    CHECK(store.get_total() == 7);
    CHECK(store.get_open() == 5);
    CHECK(title_at(store.get_items(), 0) == "Aardvark first");
    // The derived models follow the source.
    CHECK(store.get_shouted()->row_count() == 7);
    CHECK(store.get_shouted()->row_data(6) == slint::SharedString("AARDVARK FIRST"));
    CHECK(title_at(store.get_newest_first(), 0) == "Aardvark first");

    SECTION("ticking an entry in the view reaches the source model")
    {
        auto item = *store.get_items()->row_data(0);
        item.done = true;
        // What the CheckBox in the list does: write the row through the proxies.
        store.get_items()->set_row_data(0, item);
        CHECK(store.get_open() == 4);
        CHECK(store.get_newest_first()->row_data(0)->done);
    }

    SECTION("removing uses the row of the sorted, filtered view")
    {
        store.set_filter_text("ship");
        store.invoke_criteria_changed();
        REQUIRE(store.get_items()->row_count() == 1);
        store.invoke_remove(0);
        CHECK(store.get_total() == 6);
        CHECK(store.get_items()->row_count() == 0);

        store.set_filter_text("");
        store.invoke_criteria_changed();
        for (size_t row = 0; row < store.get_items()->row_count(); ++row)
            CHECK(title_at(store.get_items(), row) != "Ship it");
    }

    SECTION("removing a row that does not exist changes nothing")
    {
        store.invoke_remove(99);
        store.invoke_remove(-1);
        CHECK(store.get_total() == 7);
    }

    SECTION("clearing finished entries")
    {
        store.invoke_clear_done();
        CHECK(store.get_total() == 5);
        CHECK(store.get_open() == 5);
    }
}

TEST_CASE("the custom model computes rows on demand", "[models]")
{
    Application app(Options {}, testing_backend);
    const auto rows = app.window()->global<ui::TableStore>().get_lazy_rows();

    CHECK(rows->row_count() == 1'000'000);
    const auto row = rows->row_data(26);
    REQUIRE(row.has_value());
    CHECK(std::string_view(*row).find("27") != std::string_view::npos);
    CHECK(std::string_view(*row).find("111") != std::string_view::npos);
    CHECK_FALSE(rows->row_data(1'000'000).has_value());
}

TEST_CASE("the table is sorted by the SortModel in C++", "[models]")
{
    Application app(Options {}, testing_backend);
    const auto &table = app.window()->global<ui::TableStore>();

    // Unsorted: the order of the source.
    CHECK(cell(app, 0, 0) == "Mercury");
    CHECK(cell(app, 7, 0) == "Neptune");

    table.invoke_sort(1, false); // diameter, descending: numeric, not alphabetic
    CHECK(cell(app, 0, 0) == "Jupiter");
    CHECK(cell(app, 7, 0) == "Mercury");

    table.invoke_sort(0, true); // name, ascending
    CHECK(cell(app, 0, 0) == "Earth");
    CHECK(cell(app, 7, 0) == "Venus");

    table.invoke_sort(2, true); // length of day
    CHECK(cell(app, 0, 0) == "Jupiter");
    CHECK(cell(app, 7, 0) == "Mercury");
}

TEST_CASE("pure callbacks implemented in C++", "[native]")
{
    Application app(Options {}, testing_backend);
    const auto &values = app.window()->global<ui::CppValues>();

    CHECK(values.invoke_describe_color(slint::Color::from_rgb_uint8(255, 128, 0)) == "#ff8000");
    CHECK(values.invoke_contrast_color(slint::Color::from_rgb_uint8(250, 250, 250))
        == slint::Color::from_rgb_uint8(0, 0, 0));
    CHECK(values.invoke_contrast_color(slint::Color::from_rgb_uint8(10, 10, 60))
        == slint::Color::from_rgb_uint8(255, 255, 255));
    CHECK(values.invoke_format_bytes(1'500'000.0f) == "1.5 MB");

    const auto parts =
        std::make_shared<slint::VectorModel<slint::SharedString>>(std::vector<slint::SharedString> { "Control", "S" });
    CHECK_FALSE(values.invoke_keys_from_parts(parts).to_string().empty());
    // Parts that are not a key combination give empty keys instead of failing.
    const auto nonsense = std::make_shared<slint::VectorModel<slint::SharedString>>(
        std::vector<slint::SharedString> { "NotAModifier", "NotAKey", "Extra" });
    CHECK(values.invoke_keys_from_parts(nonsense).to_string().empty());
}

TEST_CASE("build information is published to the UI", "[native]")
{
    Application app(Options {}, testing_backend);
    const ui::BuildInfo build = app.window()->global<ui::BuildInformation>().get_build();

    CHECK(build.slint_version == SLINT_VERSION_STRING);
    CHECK(build.backend == "testing backend");
    CHECK_FALSE(build.compiler.empty());
    REQUIRE(build.features);
    CHECK(build.features->row_count() > 0);
}

TEST_CASE("rendering the fractal produces an image of the requested size", "[native]")
{
    Application app(Options {}, testing_backend);
    const auto &fractal = app.window()->global<ui::Fractal>();

    fractal.invoke_render(ui::FractalView {}, 48, 32);
    const auto pixels = fractal.get_image().to_rgba8();
    REQUIRE(pixels.has_value());
    CHECK(pixels->width() == 48);
    CHECK(pixels->height() == 32);
    CHECK_FALSE(fractal.get_info().empty());

    // Requests that make no sense leave the previous image in place.
    fractal.invoke_render(ui::FractalView {}, 0, -5);
    CHECK(fractal.get_image().to_rgba8()->width() == 48);
}

TEST_CASE("images are decoded from memory", "[native]")
{
    Application app(Options {}, testing_backend);
    const auto &loader = app.window()->global<ui::ImageLoader>();

    loader.invoke_load();
    CHECK(std::string_view(loader.get_info()).find("load_from_data") != std::string_view::npos);
    CHECK(loader.get_image() != slint::Image());
}

TEST_CASE("text travels through a data-transfer value", "[drag-and-drop]")
{
    Application app(Options {}, testing_backend);
    const auto &api = app.window()->global<ui::DragDrop>();

    const slint::DataTransfer transfer = api.invoke_text_to_transfer("Cherry");
    CHECK(api.invoke_accepts(transfer));
    CHECK(api.invoke_transfer_to_text(transfer) == "Cherry");

    // A transfer without text is refused, and reads as an empty string.
    CHECK_FALSE(api.invoke_accepts(slint::DataTransfer()));
    CHECK(api.invoke_transfer_to_text(slint::DataTransfer()) == "");
}

TEST_CASE("bundled translations can be selected", "[i18n]")
{
    Application app(Options {}, testing_backend);
    const auto &i18n = app.window()->global<ui::I18n>();
    CHECK(i18n.get_language() == "en");

    i18n.invoke_select_language("de");
    CHECK(i18n.get_language() == "de");

    // An unknown language is refused and the current one stays.
    i18n.invoke_select_language("tlh");
    CHECK(i18n.get_language() == "de");
    CHECK_FALSE(showcase::select_language(app.window(), "tlh"));

    CHECK(showcase::select_language(app.window(), "fr"));
    CHECK(i18n.get_language() == "fr");
    CHECK(showcase::select_language(app.window(), ""));
    CHECK(i18n.get_language() == "en");
}

TEST_CASE("translated strings are shown in the selected language", "[i18n]")
{
    Options options;
    options.page = 15; // Translations and accessibility
    Application app(options, testing_backend);
    auto window = app.window();
    window->show();

    const auto shown = [&window](std::string_view text) {
        return !slint::testing::ElementHandle::find_by_accessible_label(window, text).empty();
    };
    CHECK(shown("Welcome to the Slint showcase"));

    // The .po files must use the context of the component holding the @tr()
    // strings, or the English text stays.
    REQUIRE(showcase::select_language(window, "de"));
    CHECK(shown("Willkommen in der Slint-Vorf\u00fchrung"));
    CHECK_FALSE(shown("Welcome to the Slint showcase"));

    window->hide();
}

TEST_CASE("the playground compiles source at run time", "[playground]")
{
    Application app(Options {}, testing_backend);
    const auto &playground = app.window()->global<ui::Playground>();
    if (!playground.get_available())
        SKIP("Slint was built without the interpreter");

    SECTION("valid source")
    {
        playground.invoke_compile(R"(
            export component Preview inherits Window {
                in property <string> greeting: "hi";
                callback pressed(count: int);
                Text { text: root.greeting; }
            }
        )");
        CHECK(playground.get_compiled());

        bool has_greeting = false;
        const auto members = playground.get_members();
        for (size_t row = 0; row < members->row_count(); ++row)
            has_greeting = has_greeting || *members->row_data(row) == "property greeting: string";
        CHECK(has_greeting);

        playground.invoke_set_greeting("changed");
        playground.invoke_close_preview();
        CHECK_FALSE(playground.get_compiled());
    }

    SECTION("source with an error")
    {
        playground.invoke_compile("export component Broken inherits Window { width: \"not a length\"; }");
        CHECK_FALSE(playground.get_compiled());

        bool has_error = false;
        const auto diagnostics = playground.get_diagnostics();
        for (size_t row = 0; row < diagnostics->row_count(); ++row)
            has_error = has_error || std::string_view(*diagnostics->row_data(row)).starts_with("error");
        CHECK(has_error);
    }

    SECTION("empty source")
    {
        playground.invoke_compile("");
        CHECK_FALSE(playground.get_compiled());
    }
}

TEST_CASE("the OpenGL page explains itself when there is no OpenGL renderer", "[opengl]")
{
    Application app(Options {}, testing_backend);
    const auto &scene = app.window()->global<ui::GlScene>();

    // The testing backend has no rendering notifier.
    CHECK_FALSE(scene.get_supported());
    CHECK_FALSE(scene.get_status().empty());
}
