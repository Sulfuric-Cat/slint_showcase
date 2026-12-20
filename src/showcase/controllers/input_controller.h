#pragma once

#include "app.h"

#include <slint.h>

namespace showcase {

/// Implements the DragDrop global of examples/input/drag-and-drop.slint:
/// `data-transfer` values are opaque in Slint, so C++ creates them from text and reads them back.
void connect_drag_and_drop(const slint::ComponentHandle<ui::AppWindow> &app);

/// Implements the I18n global of examples/i18n/language-switch.slint:
/// switching between the bundled translations.
void connect_translations(const slint::ComponentHandle<ui::AppWindow> &app);

/// Selects a bundled translation ("de", "fr"; "en" or "" for the source
/// language). Returns false when the language is not bundled.
bool select_language(const slint::ComponentHandle<ui::AppWindow> &app, std::string_view code);

} // namespace showcase
