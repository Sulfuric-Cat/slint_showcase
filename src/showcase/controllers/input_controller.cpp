#include "showcase/controllers/input_controller.h"

namespace showcase {

void connect_drag_and_drop(const slint::ComponentHandle<ui::AppWindow> &app)
{
    const auto &api = app->global<ui::DragDrop>();

    api.on_text_to_transfer([](const slint::SharedString &text) { return slint::DataTransfer(text); });

    // plain_text() looks through the platform's various "plain text" formats.
    api.on_transfer_to_text(
            [](const slint::DataTransfer &data) { return data.plain_text().value_or(slint::SharedString()); });

    api.on_accepts([](const slint::DataTransfer &data) { return data.has_plain_text(); });
}

bool select_language(const slint::ComponentHandle<ui::AppWindow> &app, std::string_view code)
{
    // The empty string selects the language of the source code (English).
    const bool source_language = code.empty() || code == "en";
    if (!slint::select_bundled_translation(source_language ? std::string_view() : code))
        return false;
    // Bundled translations re-evaluate every @tr() by themselves.
    app->global<ui::I18n>().set_language(source_language ? slint::SharedString("en") : slint::SharedString(code));
    return true;
}

void connect_translations(const slint::ComponentHandle<ui::AppWindow> &app)
{
    const slint::ComponentWeakHandle<ui::AppWindow> weak(app);
    app->global<ui::I18n>().on_select_language([weak](const slint::SharedString &code) {
        if (auto locked = weak.lock())
            select_language(*locked, std::string_view(code));
    });
}

} // namespace showcase
