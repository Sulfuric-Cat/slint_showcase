#include "showcase/app/application.h"

#include <catch2/catch_test_macros.hpp>

#include <slint-testing.h>

#include <string_view>

using showcase::Application;
using showcase::BackendInfo;
using showcase::core::Options;

namespace {

const BackendInfo testing_backend { .description = "testing backend", .custom_platform = false };

} // namespace

TEST_CASE("the window starts on the requested page", "[navigation]")
{
    {
        Application app(Options {}, testing_backend);
        CHECK(app.window()->get_current_page() == 0);
        CHECK(app.window()->get_current_title() == "Home");
        CHECK(app.window()->get_page_count() == 16);
    }
    {
        Options options;
        options.page = 3;
        Application app(options, testing_backend);
        CHECK(app.window()->get_current_title() == "Text");
    }
    {
        // An index past the last page opens the last page.
        Options options;
        options.page = 999;
        Application app(options, testing_backend);
        CHECK(app.window()->get_current_page() == 15);
    }
}

TEST_CASE("go-to clamps to the existing pages", "[navigation]")
{
    Application app(Options {}, testing_backend);
    auto window = app.window();

    window->invoke_go_to(5);
    CHECK(window->get_current_title() == "Layouts");
    window->invoke_go_to(-4);
    CHECK(window->get_current_page() == 0);
    window->invoke_go_to(100);
    CHECK(window->get_current_page() == window->get_page_count() - 1);
}

TEST_CASE("every page can be instantiated", "[navigation]")
{
    Application app(Options {}, testing_backend);
    auto window = app.window();
    window->show();

    const auto count_elements = [&window] {
        int elements = 0;
        slint::testing::ElementHandle::visit_elements(
            window, [&elements](slint::testing::ElementHandle) { ++elements; });
        return elements;
    };

    // The menu bar and the navigation are always there; a page adds its own elements.
    window->invoke_go_to(0);
    const int home_elements = count_elements();
    REQUIRE(home_elements > 60);

    for (int page = 1; page < window->get_page_count(); ++page) {
        window->invoke_go_to(page);
        INFO("page " << page << ": " << std::string_view(window->get_current_title()));
        CHECK(window->get_current_page() == page);
        CHECK(count_elements() > 60);
    }
    window->hide();
}

TEST_CASE("navigation entries are accessible list items", "[navigation][accessibility]")
{
    Application app(Options {}, testing_backend);
    auto window = app.window();
    window->show();

    const auto entries = slint::testing::ElementHandle::find_by_accessible_label(window, "Widgets");
    REQUIRE(entries.size() >= 1);
    const auto &entry = entries[0];
    CHECK(entry.accessible_role() == slint::language::AccessibleRole::ListItem);
    CHECK(entry.accessible_item_selected() == false);

    // What a screen reader's "activate" does.
    entry.invoke_accessible_default_action();
    CHECK(window->get_current_title() == "Widgets");
    CHECK(entry.accessible_item_selected() == true);

    window->hide();
}

TEST_CASE("a pointer click on a navigation entry opens its page", "[navigation]")
{
    Application app(Options {}, testing_backend);
    auto window = app.window();
    window->window().set_size(slint::LogicalSize({ 1180.0f, 800.0f }));
    window->show();

    const auto entries = slint::testing::ElementHandle::find_by_accessible_label(window, "Models");
    REQUIRE(entries.size() >= 1);
    const slint::LogicalPosition origin = entries[0].absolute_position();
    const slint::LogicalSize size = entries[0].size();
    REQUIRE(size.width > 0);
    const slint::LogicalPosition center({ origin.x + size.width / 2, origin.y + size.height / 2 });

    // The same events a windowing backend would deliver.
    window->window().dispatch_pointer_move_event(center);
    window->window().dispatch_pointer_press_event(center, slint::PointerEventButton::Left);
    window->window().dispatch_pointer_release_event(center, slint::PointerEventButton::Left);

    CHECK(window->get_current_title() == "Models");
    window->hide();
}
