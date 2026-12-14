# Feature Map

Where each Slint feature is shown.
Paths are relative to `src/showcase/`; `.slint` files live in `ui/pages/`.

## Slint Language

| Feature | Page | File |
|---|---|---|
| Components, inheritance, `@children`, `root` / `self` / `parent` | Language | `language.slint` |
| `in`, `out`, `in-out` and private properties; bindings; two-way bindings `<=>` | Language | `language.slint` |
| Expressions, ternary, string templates, units (`px`, `rem`, `%`, `ms`, `deg`) | Language | `language.slint` |
| `Math` functions, type conversions | Language | `language.slint` |
| String members: `is-empty`, `character-count`, `to-uppercase`, `starts-with`, `replace-all`, `to-float` | Language | `language.slint` |
| Color functions: `brighter`, `darker`, `mix`, `with-alpha`, `hsv()`, `oklch()`, `to-hsv()` | Language | `language.slint` |
| Structs with default field values, enums, anonymous structs | Language | `language.slint` |
| Arrays: `length`, index, `push`, `insert`, `remove`; `for … in`, `if` | Language | `language.slint` |
| Functions, `pure`, callbacks with arguments and return values | Language | `language.slint` |
| Globals | Language | `language.slint` |
| `changed` handlers, `init`, `debug()` | Language | `language.slint` |
| `@deprecated("…")` | Language | `language.slint` |
| Project file with `edition` and `include-paths` | all | `ui/slint-project.json` |
| Exports and imports across files | all | `ui/app.slint` |

## Elements and Visual Properties

| Feature | Page | File |
|---|---|---|
| `Rectangle`: background, border, `border-radius`, per-corner radii | Shapes and effects | `shapes.slint` |
| `@linear-gradient`, `@radial-gradient` (circle, ellipse), `@conic-gradient` | Shapes and effects | `shapes.slint` |
| `drop-shadow-*` including spread, `inner-shadow-*` | Shapes and effects | `shapes.slint` |
| `backdrop-blur` | Shapes and effects | `shapes.slint` |
| `clip`, `opacity`, `visible`, `cache-rendering-hint` | Shapes and effects | `shapes.slint` |
| `transform-rotation`, `transform-scale`, `transform-scale-x/-y`, `transform-origin` | Shapes and effects | `shapes.slint` |
| `x`, `y`, dynamic `z`, `absolute-position` | Shapes and effects | `shapes.slint` |
| `Text`: font properties, stroke, wrap, `overflow`, `max-lines`, `line-height-factor`, alignment | Text | `text.slint` |
| `StyledText`, `@markdown()`, links, colors, selection | Text | `text.slint` |
| `import "font.ttf"`, `font-metrics`, `FontWeight` | Text | `text.slint` |
| `TextInput`: selection, `input-type`, `read-only`, clipboard, undo | Text | `text.slint` |
| `Image`: `image-fit`, alignment, `source-clip-*`, tiling, `image-rendering`, `colorize` | Images and paths | `graphics.slint` |
| SVG images, nine-slice images, animated images | Images and paths | `graphics.slint` |
| `Path`: `commands`, `MoveTo` / `LineTo` / `ArcTo` / `CubicTo` / `QuadraticTo` / `Close`, viewbox, `fill-rule` | Images and paths | `graphics.slint` |
| `Path` strokes: caps, joins, `stroke-dash-array`, `stroke-dash-offset`, `point-at()`, `angle-at()` | Images and paths | `graphics.slint` |

## Layouts

| Feature | Page | File |
|---|---|---|
| `HorizontalLayout`, `VerticalLayout`: `alignment`, `spacing`, `padding`, `cross-axis-alignment` | Layouts | `layouts.slint` |
| `cross-axis-self-alignment`, `layout-order` | Layouts | `layouts.slint` |
| Stretch factors, `min-` / `max-` / `preferred-` sizes, percentages | Layouts | `layouts.slint` |
| `GridLayout`, `Row`, `row` / `col`, `rowspan` / `colspan` | Layouts | `layouts.slint` |
| `FlexboxLayout`: `flex-direction`, `flex-wrap` | Layouts, Home | `layouts.slint`, `home.slint` |
| `for` and `if` inside layouts | Layouts | `layouts.slint` |
| `HorizontalBox`, `VerticalBox`, `GridBox`, `GroupBox` | Layouts, Views | `layouts.slint`, `views.slint` |

## Widgets

| Feature | Page | File |
|---|---|---|
| `Button`, `StandardButton`, `CheckBox`, `Switch`, `RadioGroup`, `ComboBox` | Widgets | `widgets.slint` |
| `Slider`, `SpinBox`, `ProgressIndicator`, `Spinner` | Widgets | `widgets.slint` |
| `LineEdit`, `TextEdit` | Widgets | `widgets.slint` |
| `DatePickerPopup`, `TimePickerPopup` | Widgets | `widgets.slint` |
| `Tooltip` | Widgets | `widgets.slint` |
| `Palette`, `Palette.color-scheme`, `StyleMetrics`, `AboutSlint` | Widgets, Home | `widgets.slint`, `home.slint` |
| `TabWidget`, `ScrollView`, `Flickable`, `scroll-to()`, `ensure-visible()` | Views | `views.slint` |
| `ListView` with 100 000 rows, `ensure-row-visible()` | Views | `views.slint` |
| `StandardListView`, `StandardTableView` | Views, Models | `views.slint`, `models.slint` |

## Input

| Feature | Page | File |
|---|---|---|
| `TouchArea`: hover, press, click, double click, `pointer-event`, `scroll-event`, `mouse-cursor` | Input | `input.slint` |
| `FocusScope`, `KeyEvent`, the `Key` namespace, focus reasons | Input | `input.slint` |
| `KeyBinding`, `@keys()`, `keys.to-string()` | Input | `input.slint` |
| `SwipeGestureHandler`, `ScaleRotateGestureHandler` | Input | `input.slint` |
| `DragArea`, `DropArea`, `data-transfer` | Input | `input.slint`, `controllers/input_controller.cpp` |
| `forward-focus`, `focus()`, `clear-focus()`, Tab navigation | Translations and accessibility | `i18n.slint` |

## Animations and States

| Feature | Page | File |
|---|---|---|
| `animate` with duration, delay, easing, `iteration-count`, `direction` | Animations and states | `animations.slint` |
| Easing curves, `cubic-bezier()`, `spring()` | Animations and states | `animations.slint` |
| `states`, `in` / `out` / `in-out` transitions, `animate *` | Animations and states | `animations.slint` |
| `angle-interpolation` | Animations and states | `animations.slint` |
| `animation-tick()`, `Timer` | Animations and states | `animations.slint` |

## Windows and Menus

| Feature | Page | File |
|---|---|---|
| `Window` properties: title, icon, sizes, `always-on-top`, `full-screen`, `maximized`, `minimized` | Windows and menus | `app.slint`, `windows.slint` |
| `MenuBar`, `Menu`, `MenuItem` (shortcut, checkable, role), `MenuSeparator` | every page | `app.slint` |
| `ContextMenuArea` | Windows and menus | `windows.slint` |
| `PopupWindow` and close policies | Windows and menus, Home (About) | `windows.slint`, `app.slint` |
| `Dialog`, `dialog-button-role` | Windows and menus | `windows.slint` |
| Several top-level windows | Windows and menus | `controllers/windows_controller.cpp` |
| `no-frame`, `WindowMoveArea` | Windows and menus | `windows.slint` |
| `SystemTrayIcon` | Windows and menus | `windows.slint` |
| `Platform.os`, `Platform.style-name`, `Platform.open-url()` | Home | `home.slint` |

## Translations and Accessibility

| Feature | Page | File |
|---|---|---|
| `@tr()` with placeholders, plurals and contexts | Translations and accessibility | `i18n.slint` |
| Bundled translations, `slint::select_bundled_translation()` | Translations and accessibility | `data/translations`, `controllers/input_controller.cpp` |
| `accessible-role`, `-label`, `-description`, `-value*`, `accessible-action-*`, live regions | Translations and accessibility, navigation | `i18n.slint`, `app.slint` |

## C++ API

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
