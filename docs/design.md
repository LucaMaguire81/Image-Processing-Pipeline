# Design

## Overview

The editor is built around a small pipeline model. A **scrim** is a script that
describes a sequence of operations; running it composes those operations into
an **image transformation**. The same building blocks are reused by every part
of the program, so both the command line tool and the test runner share one
implementation.

```
.scrim file ──▶ ScrimParser ──▶ Scrim (list of Command*) ──▶ Command::apply() ──▶ Image
                    │                                             ▲
                    └── creates Command objects                   │
                                                        one object per operation
```

## Modules

| Module | Responsibility |
| --- | --- |
| `Color` | An RGB triplet. Read from and written to a stream for the scripts. |
| `Image` | A `width` x `height` grid of `Color`. Stores its own dimensions and clamps invalid sizes to `0 x 0`. |
| `PNG` | Load, save and compare PNG files (thin wrapper over the vendored `stb` single-header libraries). |
| `Command` | Abstract base class: one operation, applied to an `Image*`, returning the resulting `Image*`. |
| `Command/*` | One concrete command per operation (blank, open, save, invert, ...). |
| `Scrim` | Owns an ordered list of commands and runs them, logging each step. |
| `ScrimParser` | Turns text into `Command` objects and a `Scrim`. |
| `Logger` | A tiny singleton that routes logs to `std::cout`, `std::cerr` or a file. |
| `Utils` | Filesystem helpers (`mkdir`, `delete_files`). |

## The `Command` contract

Every command derives from `Command` and implements:

```cpp
Image* apply(Image* img);
```

The contract is documented in `include/Command.hpp`:

- `apply` receives the current image and returns the image to use next.
- It may modify the image in place and return the same pointer.
- Or it may allocate a new `Image` and return that, in which case it is
  responsible for deleting the previous one.

This keeps the ownership rule in one place (`Scrim::run`) and lets simple
commands (invert, fill, mirrors, ...) work in place while geometry commands
(crop, resize, rotate, ...) build a fresh image.

## Running a scrim

`Scrim::run` walks the command list in order, logging each command, and passes
the image pointer from one command to the next. `Scrim::run()` is a shorthand
that starts from an empty image (useful when the script begins with `blank` or
`open`).

## `chain` and cycle protection

`chain` composes scripts: it parses another `.scrim` and runs its commands on
the current image. While parsing, `blank`, `open` and `save` are dropped so the
chain does not restart from another image or write intermediate files. A static
`ScrimParser::call_stack` records the files currently being processed; a file
that is already on the stack is skipped, which turns direct and indirect
recursion into a no-op instead of an infinite loop.

## Testing strategy

For an image editor the meaningful test is end to end: run a script and check
the produced image. `main/Tester.cpp` does exactly that. It runs every
`.scrim` in `scrims/`, compares the produced PNG with the reference in
`expected/` pixel by pixel, and exits non-zero if any comparison fails. The
tests are registered with CTest, so `ctest` drives the whole suite. This also
exercises the parser, every command and the PNG round trip at once.

## Build and tooling

- **CMake** builds a `prog_core` static library plus two executables, so the
  editor logic is compiled once and shared.
- **AddressSanitizer / UndefinedBehaviorSanitizer** are opt-in through
  `ENABLE_SANITIZERS` and are enabled in CI.
- **clang-format** with the committed `.clang-format` keeps the style uniform.
- **GitHub Actions** configures, builds and runs `ctest` on every push.

## Trade-offs

- **Pipeline scripts instead of an interactive UI.** Scripts are easy to test,
  to diff and to compose, which is what this project is about. An interactive
  menu was left out of scope.
- **Vendored `stb`.** Two single-header files remove any external dependency
  and build anywhere a C++17 compiler exists, at the cost of a bit of
  third-party code in the tree (its warnings are silenced locally).
- **Relative paths in scripts.** Keeping `input/...` and `output/...` relative
  makes the scripts readable and portable, but means the program must run from
  the project root. Absolute paths always work.
- **No bounds checking in `Image::at`.** Kept as a fast primitive; the
  commands clamp their own regions to the image bounds instead.
