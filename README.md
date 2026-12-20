# Slint Showcase

[![Build](https://github.com/Sulfuric-Cat/slint_showcase/actions/workflows/build.yml/badge.svg)](https://github.com/Sulfuric-Cat/slint_showcase/actions/workflows/build.yml)

> [!NOTE]
> This is a personal self-study project, made to learn Slint, modern C++ and CMake.
> It isn't actively developed or maintained, and it isn't meant as a product or a reference implementation.
> Issues and pull requests may go unanswered.

A desktop application that tours the [Slint](https://slint.dev) UI toolkit, written in C++20
against **Slint 1.19.1**.
Each of its sixteen pages demonstrates one area of the toolkit, and every demo names the API it uses.

![The home page](docs/screenshots/00-home.png)

Every demo is a standalone file in [`examples/`](examples), written to be copied into other projects.
[docs/examples.md](docs/examples.md) lists them by topic, and lists what is left out.

## Using the Examples

Each file in `examples/` imports nothing but `std-widgets.slint` and exports one component, such as `ShadowsExample`.
To use one, copy the file into your project and place the component in a window:

```slint
import { ShadowsExample } from "shadows.slint";

export component MainWindow inherits Window {
    ShadowsExample { }
}
```

A few files need more, and their header comment says what:

- A `Needs` line lists images or fonts from `data/`, by their path relative to the example.
  Copy them along, or change the paths.
- A `global` in the file means C++ implements it.
  The header names the C++ file, where a section headed by the example's path holds the matching code.

The `examples` tests compile every file on its own, outside this project's include paths, so a snippet that compiles here also compiles when copied:

```bash
ctest --preset linux-clang -L examples
```

## Requirements

| | Linux | Windows |
|---|---|---|
| Compiler | A C++20 compiler such as Clang 18 or GCC 13 | Visual Studio 2026 with the *Desktop development with C++* workload and the *C++ Clang tools for Windows* component (clang-cl) |
| CMake | 3.25+ | 4.2+ for the *Visual Studio 18 2026* generator (the one shipped with Visual Studio works) |
| Rust | 1.95+ from [rustup](https://rustup.rs) | 1.95+ from rustup, `stable-x86_64-pc-windows-msvc` toolchain |
| Python | 3 with `jinja2` | 3 with `jinja2` |
| Other | Ninja, `git`, and the packages below | `git` |

Rust builds the Slint runtime, and Python generates the glad OpenGL loader.
Neither is needed at run time.

The project is developed and tested on Ubuntu 24.04 with Clang 18, and its sources also compile with GCC 13.
The [build workflow](.github/workflows/build.yml) builds and tests it on Ubuntu 24.04 with Clang and on Windows with Visual Studio 2026 and clang-cl.

On Debian and Ubuntu, install the libraries that the Slint and GLFW source builds need with:

```bash
sudo apt install build-essential clang cmake ninja-build git python3-jinja2 libfontconfig-dev libxkbcommon-dev libgl-dev libegl-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libwayland-dev wayland-protocols
```

On Windows, install the Python package with:

```bash
py -m pip install jinja2
```

The first configure downloads Slint, GLFW, glad and Catch2 with CMake's `FetchContent`.
The first build compiles the Slint runtime, which takes several minutes.

## Build and Run

### Linux

```bash
cmake --preset release
```

```bash
cmake --build --preset release
```

```bash
./build/release/bin/showcase
```

Use the `linux-clang` preset instead of `release` to build with Clang when GCC is the default compiler.

### Windows with Visual Studio 2026 and clang-cl

From any terminal, generate a solution that uses the ClangCL toolset and build it:

```bash
cmake --preset windows-clang-cl
```

```bash
cmake --build --preset windows-clang-cl
```

```bash
build\windows-clang-cl\bin\Release\showcase.exe
```

You can also open the folder in Visual Studio and pick the *Windows, Visual Studio 2026, ClangCL toolset* preset.
For a Ninja build, open the *x64 Native Tools Command Prompt for VS 2026* and use the `windows-clang-cl-ninja` preset.

The build copies `slint_cpp.dll` next to the executables.

### Command Line

```
showcase [--backend auto|default|opengl|software|glfw] [--page <index>] [--language en|de|fr]
```

| `--backend` | What runs |
|---|---|
| `auto` (default) | Slint's backend with an OpenGL 3.3 renderer when the machine has desktop OpenGL, otherwise Slint's default. `SLINT_BACKEND` wins when it's set. |
| `default` | Whatever Slint selects. |
| `opengl` | Requires an OpenGL 3.3 renderer. The program stops with a message when there is none. |
| `software` | Slint's software renderer. |
| `glfw` | The custom platform in `src/showcase/platform`: GLFW windows, Slint's software renderer, and a glad-loaded OpenGL blit. |

### Tests

```bash
ctest --preset release
```

The suite has unit tests for the UI-independent code, UI tests that run the whole application
on Slint's headless testing backend, so it needs no display, and a check of every example.

## Project Layout

The tree follows the [Pitchfork layout](https://github.com/vector-of-bool/pitchfork).

```
CMakeLists.txt          project options, includes cmake/*.cmake, adds src/ and tests/
CMakePresets.json       configure, build and test presets
LICENSE                 MIT No Attribution (MIT-0)
.clang-format           C++ formatting
.editorconfig           indentation, line endings and charset for editors
examples/               one standalone .slint file per demo, by topic (see docs/examples.md)
  slint-project.json      the edition, for editors
cmake/                  one file per build dependency, plus two helpers
  Slint.cmake             Slint::Slint and slint_target_sources()
  Glfw.cmake              glfw
  Glad.cmake              showcase_glad (generated OpenGL 3.3 core loader)
  Threads.cmake           Threads::Threads
  Catch2.cmake            Catch2::Catch2WithMain, only for tests
  CompilerWarnings.cmake  showcase_enable_warnings()
  RuntimeDlls.cmake       showcase_copy_runtime_dlls()
src/showcase/           all sources, included as "showcase/..."
  main.cpp
  core/                   logic without UI dependencies: options, fractal, text helpers
  app/                    Application and backend selection
  controllers/            C++ behind the globals in examples/, one section per example
  gl/                     OpenGL underlay (rendering notifier) and shader helper
  platform/               GLFW-based slint::platform implementation, OpenGL probe
  ui/                     the application's own .slint files
    slint-project.json      edition, main file, @examples library path
    app.slint               window, menu bar, navigation
    common/kit.slint        page frame and the card that holds an example
    pages/*.slint           one file per page, a card per example
tests/                  Catch2 tests: core/ (unit) and ui/ (headless application)
data/                   images, icons, the imported font, translations (.po)
docs/                   index of the examples, screenshots
tools/                  screenshots.sh, check-example.cmake
build/                  build trees, one per preset (not committed)
```

Three targets build the application:
`showcase_core` (plain C++), `showcase_ui` (the C++ generated from the `.slint` files)
and `showcase_app` (application and controllers).
`showcase` is `main.cpp` linked to them, and the tests link the same libraries.

## Dependencies

Each file in `cmake/` handles one dependency.
It first looks for an installed package and otherwise fetches a pinned release.

| File | Dependency | Pinned | Installed package is used when |
|---|---|---|---|
| `Slint.cmake` | Slint | 1.19.1 | `find_package(Slint 1.19.1)` succeeds |
| `Glfw.cmake` | GLFW | 3.5.1 | `find_package(glfw3 3.4)` succeeds |
| `Glad.cmake` | glad 2 | 2.0.8 | never, the loader is always generated |
| `Threads.cmake` | system threads | | always |
| `Catch2.cmake` | Catch2 | 3.16.1 | `find_package(Catch2 3)` succeeds |

Useful cache variables:

| Variable | Default | Effect |
|---|---|---|
| `SHOWCASE_WITH_OPENGL` | `ON` | Build the OpenGL underlay page. `OFF` drops glad, and with it Python. |
| `SHOWCASE_WITH_GLFW` | `ON` | Build the GLFW platform. Needs `SHOWCASE_WITH_OPENGL`. |
| `SHOWCASE_BUILD_TESTS` | `ON` when top-level | Build `tests/`. |
| `SHOWCASE_SLINT_FORCE_FETCH` | `OFF` | Ignore installed Slint packages. |
| `SHOWCASE_SLINT_VERSION`, `SHOWCASE_GLFW_VERSION`, `SHOWCASE_GLAD_VERSION`, `SHOWCASE_CATCH2_VERSION` | see above | Release to fetch. |
| `SLINT_STYLE` | `fluent` | Widget style: `fluent`, `material`, `cupertino`, `cosmic` or `native`. |
| `SLINT_FEATURE_*` | see `Slint.cmake` | Features of the Slint source build. |

To use a Slint binary package instead of building it, point `CMAKE_PREFIX_PATH` at its install directory.
The application needs a Slint with the system tray feature, and the playground page needs the interpreter.
The UI tests also need `SLINT_FEATURE_TESTING` and `SLINT_FEATURE_EXPERIMENTAL`, and are skipped without them.

## Notes

- Images, the font and the translations are compiled into the executable (`SLINT_EMBED_RESOURCES`,
  `SLINT_BUNDLE_TRANSLATIONS`), so it runs from any directory.
- The OpenGL underlay needs a desktop OpenGL 3.3 context.
  With the software renderer or the GLFW platform its page explains why it's unavailable.
- The system tray icon needs a StatusNotifierItem host on Linux, such as KDE Plasma or the
  AppIndicator extension on GNOME.
- On the GLFW platform, mouse cursor shapes, frameless windows, window transparency and the tray icon aren't
  bridged: the platform shows how the pieces fit, it doesn't replace Slint's backends.
- Slint is used under its
  [royalty-free license](https://github.com/slint-ui/slint/blob/master/LICENSES/LicenseRef-Slint-Royalty-free-2.0.md),
  which asks for attribution. The Home page shows it with the `AboutSlint` widget.
- `data/fonts/JetBrainsMono-Regular.ttf` is licensed under the SIL Open Font License 1.1, see `data/fonts/README.md`.

## License

The code and documentation in this repository are licensed under [MIT No Attribution](LICENSE):
copy, change and reuse any part of them, with or without credit.
This doesn't cover the dependencies, which keep their own licenses,
or `data/fonts/JetBrainsMono-Regular.ttf`.
Applications built with Slint follow Slint's license terms.

## Screenshots

`tools/screenshots.sh build/release/bin/showcase` captures every page on a virtual display (Linux, needs Xvfb and ImageMagick).

| | |
|---|---|
| ![Shapes](docs/screenshots/02-shapes.png) | ![Layouts](docs/screenshots/05-layouts.png) |
| ![Models](docs/screenshots/10-models.png) | ![OpenGL underlay](docs/screenshots/13-opengl.png) |
