# Examples

Every demo of the application is one file in [`examples/`](../examples).
A file imports nothing but `std-widgets.slint`, so you can copy it into your own project and place its component in a window.
CTest compiles each file on its own to keep it that way (`ctest -L examples`).

Where an example needs more than the file, its header says so:

- A **Needs** line lists images or fonts from [`data/`](../data), by their path relative to the example.
  Copy them along, or change the path.
- Examples with a `global` that C++ implements name the C++ file.
  That file in [`src/showcase/controllers/`](../src/showcase/controllers) holds the matching code, in a section headed by the example's path.

## Language

| File | Shows | C++ side |
|---|---|---|
| [`arrays-and-repetition.slint`](../examples/language/arrays-and-repetition.slint) | Arrays and repetition |  |
| [`change-handlers.slint`](../examples/language/change-handlers.slint) | `changed` handlers run after a property changed; `init` runs once when the element is created |  |
| [`colors.slint`](../examples/language/colors.slint) | Color functions and color spaces |  |
| [`components-and-children.slint`](../examples/language/components-and-children.slint) | Components, inheritance and `@children` |  |
| [`expressions-and-units.slint`](../examples/language/expressions-and-units.slint) | Expressions, typed units, the Math namespace and conversions |  |
| [`globals.slint`](../examples/language/globals.slint) | Functions, callbacks and globals |  |
| [`properties-and-bindings.slint`](../examples/language/properties-and-bindings.slint) | Properties and reactive bindings |  |
| [`strings.slint`](../examples/language/strings.slint) | String functions |  |
| [`structs-and-enums.slint`](../examples/language/structs-and-enums.slint) | Structs with default field values, enums, and anonymous structs |  |
| [`two-way-bindings.slint`](../examples/language/two-way-bindings.slint) | Two-way bindings |  |

## Shapes and effects

| File | Shows | C++ side |
|---|---|---|
| [`backdrop-blur.slint`](../examples/shapes/backdrop-blur.slint) | Backdrop blur: Rectangle { backdrop-blur } - frosted glass (FemtoVG and Skia renderers) |  |
| [`clip-opacity-and-visibility.slint`](../examples/shapes/clip-opacity-and-visibility.slint) | Clip, opacity and visibility: clip, opacity, visible, cache-rendering-hint |  |
| [`gradients.slint`](../examples/shapes/gradients.slint) | Gradients: @linear-gradient, @radial-gradient (circle / ellipse), @conic-gradient |  |
| [`position-and-stacking.slint`](../examples/shapes/position-and-stacking.slint) | Position and stacking: x, y, width, height, z (dynamic since 1.18), absolute-position |  |
| [`rectangle.slint`](../examples/shapes/rectangle.slint) | Rectangle: background, border-width, border-color, border-radius (per corner) |  |
| [`shadows.slint`](../examples/shapes/shadows.slint) | Shadows: drop-shadow-* (offset, blur, spread, color), inner-shadow-* |  |
| [`transforms.slint`](../examples/shapes/transforms.slint) | Transforms: transform-rotation, transform-scale(-x/-y), transform-origin |  |

## Text

| File | Shows | C++ side |
|---|---|---|
| [`fonts.slint`](../examples/text/fonts.slint) | Fonts |  |
| [`styledtext.slint`](../examples/text/styledtext.slint) | StyledText |  |
| [`text.slint`](../examples/text/text.slint) | Text: font-size, font-weight, font-italic, letter-spacing, color, stroke |  |
| [`textinput.slint`](../examples/text/textinput.slint) | TextInput: selection, input-type, read-only, wrap, edited / accepted |  |
| [`wrapping-eliding-and-alignment.slint`](../examples/text/wrapping-eliding-and-alignment.slint) | Wrapping, eliding and alignment: wrap, overflow, max-lines, line-height-factor, horizontal-alignment |  |

## Images and paths

| File | Shows | C++ side |
|---|---|---|
| [`image-fit.slint`](../examples/images/image-fit.slint) | Image fit: @image-url(), image-fit, horizontal-/vertical-alignment |  |
| [`path.slint`](../examples/images/path.slint) | Path: commands (SVG path data), MoveTo / LineTo / ArcTo / CubicTo / QuadraticTo / Close |  |
| [`source-clip-tiling-and-rendering.slint`](../examples/images/source-clip-tiling-and-rendering.slint) | Source clip, tiling and rendering: source-clip-*, horizontal-/vertical-tiling, image-rendering |  |
| [`strokes-dashes-and-motion-along-a-path.slint`](../examples/images/strokes-dashes-and-motion-along-a-path.slint) | Strokes, dashes and motion along a path: stroke-line-cap / -join, stroke-dash-array, stroke-dash-offset, point-at(), angle-at() |  |
| [`svg-colorize-nine-slice-and-animated-images.slint`](../examples/images/svg-colorize-nine-slice-and-animated-images.slint) | SVG, colorize, nine-slice and animated images: SVG sources, colorize, nine-slice(), animated GIF / APNG / WebP |  |

## Layouts

| File | Shows | C++ side |
|---|---|---|
| [`flexboxlayout.slint`](../examples/layouts/flexboxlayout.slint) | FlexboxLayout: flex-direction, flex-wrap, alignment, cross-axis-line-alignment, layout-order |  |
| [`gridlayout.slint`](../examples/layouts/gridlayout.slint) | GridLayout: Row, row / col, rowspan / colspan, spacing-horizontal / -vertical |  |
| [`horizontallayout-verticallayout.slint`](../examples/layouts/horizontallayout-verticallayout.slint) | HorizontalLayout / VerticalLayout: alignment, spacing, padding, cross-axis-alignment |  |
| [`repeaters-and-conditions-in-layouts.slint`](../examples/layouts/repeaters-and-conditions-in-layouts.slint) | Repeaters and conditions in layouts: for / if inside layouts take part in the layout |  |
| [`stretch-factors-and-size-constraints.slint`](../examples/layouts/stretch-factors-and-size-constraints.slint) | Stretch factors and size constraints: horizontal-stretch, min- / max- / preferred-width, percentages |  |
| [`widget-layouts.slint`](../examples/layouts/widget-layouts.slint) | Widget layouts: HorizontalBox, VerticalBox, GridBox, GroupBox - layouts with the style's spacing and padding |  |

## Widgets

| File | Shows | C++ side |
|---|---|---|
| [`aboutslint.slint`](../examples/widgets/aboutslint.slint) | AboutSlint: the "Made with Slint" attribution badge |  |
| [`buttons.slint`](../examples/widgets/buttons.slint) | Buttons: Button (primary, checkable, icon), StandardButton, Tooltip |  |
| [`date-and-time-pickers.slint`](../examples/widgets/date-and-time-pickers.slint) | Date and time pickers: DatePickerPopup, TimePickerPopup |  |
| [`palette-and-stylemetrics.slint`](../examples/widgets/palette-and-stylemetrics.slint) | Palette and StyleMetrics: Palette.*, Palette.color-scheme, StyleMetrics.layout-spacing / -padding |  |
| [`text-entry.slint`](../examples/widgets/text-entry.slint) | Text entry: LineEdit (placeholder, input-type, read-only), TextEdit |  |
| [`toggles-and-choices.slint`](../examples/widgets/toggles-and-choices.slint) | Toggles and choices: CheckBox, Switch, RadioGroup / RadioButton, ComboBox |  |
| [`values-and-progress.slint`](../examples/widgets/values-and-progress.slint) | Values and progress: Slider (both orientations), SpinBox, ProgressIndicator, Spinner |  |

## Views

| File | Shows | C++ side |
|---|---|---|
| [`groupbox.slint`](../examples/views/groupbox.slint) | GroupBox: title, enabled |  |
| [`listview.slint`](../examples/views/listview.slint) | ListView: ListView with for - only the visible rows are instantiated; ensure-row-visible() |  |
| [`scrollview-and-flickable.slint`](../examples/views/scrollview-and-flickable.slint) | ScrollView and Flickable: content-width / -height, content-x / -y, scroll-to(), ensure-visible() |  |
| [`standardlistview.slint`](../examples/views/standardlistview.slint) | StandardListView: current-item, set-current-item(), current-item-changed |  |
| [`standardtableview.slint`](../examples/views/standardtableview.slint) | StandardTableView: columns, rows, current-row, row-pointer-event (sorting in C++: examples/models/table-and-custom-model.slint) |  |
| [`tabwidget.slint`](../examples/views/tabwidget.slint) | TabWidget: Tab, current-index, orientation |  |

## Input

| File | Shows | C++ side |
|---|---|---|
| [`drag-and-drop.slint`](../examples/input/drag-and-drop.slint) | Drag and drop | `controllers/input_controller.cpp` |
| [`focusscope-and-key-events.slint`](../examples/input/focusscope-and-key-events.slint) | FocusScope and key events: has-focus, key-pressed / key-released, KeyEvent, Key namespace, focus() |  |
| [`gestures.slint`](../examples/input/gestures.slint) | Gestures: SwipeGestureHandler, ScaleRotateGestureHandler (touch screen or touch pad pinch) |  |
| [`keybinding.slint`](../examples/input/keybinding.slint) | KeyBinding: @keys(Control + S), keys.to-string() |  |
| [`mouse-cursors.slint`](../examples/input/mouse-cursors.slint) | Mouse cursors: TouchArea.mouse-cursor |  |
| [`toucharea.slint`](../examples/input/toucharea.slint) | TouchArea: has-hover, pressed, mouse-x / -y, clicked, double-clicked, pointer-event, scroll-event |  |

## Animations and states

| File | Shows | C++ side |
|---|---|---|
| [`angles.slint`](../examples/animations/angles.slint) | Angles: animate with angle-interpolation: shorter / longer / increasing |  |
| [`animation-tick-and-timer.slint`](../examples/animations/animation-tick-and-timer.slint) | animation-tick() and Timer: animation-tick() -> duration, Timer { interval, running, triggered } |  |
| [`easing-curves.slint`](../examples/animations/easing-curves.slint) | Easing curves: linear, ease-*, cubic-bezier(), ease-out-bounce, ease-out-elastic, spring(bounce) |  |
| [`property-animations.slint`](../examples/animations/property-animations.slint) | Property animations: animate x, background { duration, delay, easing, iteration-count, direction } |  |
| [`states-and-transitions.slint`](../examples/animations/states-and-transitions.slint) | States and transitions: states [ name when cond: { ... in / out / in-out { animate * { ... } } } ] |  |

## Models

| File | Shows | C++ side |
|---|---|---|
| [`table-and-custom-model.slint`](../examples/models/table-and-custom-model.slint) | A table sorted in C++, and a list whose rows C++ computes on demand | `controllers/models_controller.cpp` |
| [`todo-list.slint`](../examples/models/todo-list.slint) | A to-do list backed by C++ models, and two more views of the same data | `controllers/models_controller.cpp` |

## Windows and menus

| File | Shows | C++ side |
|---|---|---|
| [`context-menu.slint`](../examples/windows/context-menu.slint) | Context menu: ContextMenuArea { Menu { MenuItem, MenuSeparator, sub-Menu } } - icon, checkable, enabled (shortcuts: see the menu bar) |  |
| [`more-windows.slint`](../examples/windows/more-windows.slint) | More top-level windows | `controllers/windows_controller.cpp` |
| [`popup-window.slint`](../examples/windows/popup-window.slint) | PopupWindow: PopupWindow { close-policy }, show(), close(), is-open |  |
| [`snapshot.slint`](../examples/windows/snapshot.slint) | A snapshot of the window | `controllers/windows_controller.cpp` |
| [`system-tray.slint`](../examples/windows/system-tray.slint) | A tray icon with a menu | `controllers/windows_controller.cpp` |
| [`window-state.slint`](../examples/windows/window-state.slint) | Window state from Slint and from C++ | `controllers/windows_controller.cpp` |

## C++ integration

| File | Shows | C++ side |
|---|---|---|
| [`build-information.slint`](../examples/cpp/build-information.slint) | A struct with a model field, set from C++ through a global | `controllers/native_controller.cpp` |
| [`load-images.slint`](../examples/cpp/load-images.slint) | Decoding an image at run time from bytes in memory with slint::Image::load_from_data() | `controllers/native_controller.cpp` |
| [`pixel-buffers.slint`](../examples/cpp/pixel-buffers.slint) | An image computed in C++ | `controllers/native_controller.cpp` |
| [`timer.slint`](../examples/cpp/timer.slint) | A slint::Timer owned by C++ updates the UI four times a second | `controllers/native_controller.cpp` |
| [`values-from-cpp.slint`](../examples/cpp/values-from-cpp.slint) | Values computed in C++ and used in bindings | `controllers/native_controller.cpp` |
| [`worker-thread.slint`](../examples/cpp/worker-thread.slint) | A worker thread that reports back to the UI | `controllers/native_controller.cpp` |

## OpenGL underlay

| File | Shows | C++ side |
|---|---|---|
| [`underlay.slint`](../examples/opengl/underlay.slint) | Drawing with OpenGL underneath Slint's scene | `gl/underlay.cpp` |

## Run-time playground

| File | Shows | C++ side |
|---|---|---|
| [`interpreter.slint`](../examples/playground/interpreter.slint) | Compiling .slint source while the application runs, with the interpreter | `controllers/playground_controller.cpp` |

## Translations and accessibility

| File | Shows | C++ side |
|---|---|---|
| [`accessibility.slint`](../examples/i18n/accessibility.slint) | Accessibility: accessible-role, -label, -description, -value(-minimum / -maximum / -step), accessible-action-* |  |
| [`keyboard-focus.slint`](../examples/i18n/keyboard-focus.slint) | Keyboard focus |  |
| [`language-switch.slint`](../examples/i18n/language-switch.slint) | Switching between bundled translations at run time | `controllers/input_controller.cpp` |
| [`translated-strings.slint`](../examples/i18n/translated-strings.slint) | Translated strings: @tr("..."), placeholders, plurals (% n), context (=>) |  |

The code that isn't an example. Paths are relative to `src/showcase/`.
## Application Code

| Feature | Page | File |
|---|---|---|
| Generated components, properties, callbacks, functions, globals | all | `app/application.cpp` |
| Structs, enums and models crossing the language boundary | C++ integration | `controllers/native_controller.cpp` |
| `slint::VectorModel`, `FilterModel`, `SortModel`, `MapModel`, `ReverseModel`, custom `slint::Model` | Models | `controllers/models_controller.cpp` |
| `slint::invoke_from_event_loop()` from a worker thread | C++ integration | `controllers/native_controller.cpp` |
| `slint::Timer` | C++ integration | `controllers/native_controller.cpp` |
| `slint::SharedPixelBuffer`, `slint::Image`, `Image::load_from_data()` | C++ integration | `controllers/native_controller.cpp` |
| `slint::Color`, `slint::StyledText`, `slint::Keys`, `slint::DataTransfer` | C++ integration, Input | `controllers/native_controller.cpp`, `controllers/input_controller.cpp` |
| `slint::Window`: size, position, scale factor, `take_snapshot()`, `on_close_requested()` | Windows and menus | `controllers/windows_controller.cpp` |
| `slint::select_backend()` | start-up | `app/backend.cpp` |
| Rendering notifier, `slint::GraphicsAPI` | OpenGL underlay | `gl/underlay.cpp` |
| Interpreter: `ComponentCompiler`, `ComponentDefinition`, `ComponentInstance`, `Value` | Run-time playground | `controllers/playground_controller.cpp` |
| Custom platform: `slint::platform::Platform`, `WindowAdapter`, `SoftwareRenderer` | `--backend glfw` | `platform/glfw_platform.cpp` |
| Testing: `slint::testing::init()`, `ElementHandle`, event dispatch | tests | `tests/ui` |

## CMake Integration

| Feature | File |
|---|---|
| `FetchContent` with a `find_package` fallback | `cmake/Slint.cmake` |
| `slint_target_sources()` with a project directory, `NAMESPACE`, `COMPILATION_UNITS` | `src/CMakeLists.txt` |
| `SLINT_EMBED_RESOURCES`, `SLINT_BUNDLE_TRANSLATIONS`, `SLINT_TRANSLATION_DOMAIN` | `src/CMakeLists.txt` |
| `SLINT_ENABLED_FEATURES` | `cmake/Slint.cmake` |

## Not Covered

- Experimental language features: `ComponentContainer`, named slots, interfaces, `match`, library modules.
  They need `SLINT_ENABLE_EXPERIMENTAL_FEATURES` and may change between releases.
- The Qt and LinuxKMS backends, and the Skia and Vello renderers.
  Enable them with the `SLINT_FEATURE_*` options; the application code doesn't change.
- Mobile, web and microcontroller targets.
- gettext translations at run time and `slint::Translator`. The showcase bundles its translations instead.
- `Image::create_from_borrowed_gl_2d_rgba_texture()` and the WGPU integration.
- Live preview and the other tooling (`slint-viewer`, the language server).
