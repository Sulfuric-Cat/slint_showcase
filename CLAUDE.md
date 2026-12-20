# Instructions for Claude

## Git

- Commit and push directly to `main`.
  Don't create feature branches or pull requests unless asked.
- After pushing, check the Build workflow run on `main` and report its result.

## Build and Test

```bash
cmake --preset linux-clang
cmake --build --preset linux-clang
ctest --preset linux-clang
```

`ctest --preset linux-clang -L examples` runs only the example checks.

## Examples

Every demo is a standalone file in `examples/<topic>/`, meant to be copied into other projects:

- Import only `std-widgets.slint` and font files; never other files of this repository.
- Export one component named `<Name>Example`, plus any globals, structs and windows it needs.
- Start the file with a comment that says what it shows.
  Add a `// Needs, relative to this file:` line for images or fonts from `data/`.
  If C++ implements a global in the file, name the C++ file, and head its section there with the example's path.
- Add a card for it to the page in `src/showcase/ui/pages/`, and a row to `docs/examples.md`.

## Style

- Format C++ with the repository's `.clang-format`.
- Keep code and comments ASCII; use Unicode only where the text itself is the point.
