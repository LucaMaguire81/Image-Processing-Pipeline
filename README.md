# Image Processing Pipeline

[![CI](https://github.com/LucaMaguire81/image-processing-pipeline/actions/workflows/ci.yml/badge.svg)](https://github.com/LucaMaguire81/image-processing-pipeline/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)

A scriptable RGB image editor written in C++17. It reads small text scripts
(`.scrim` files) that describe a pipeline of image operations and applies them
to an image, one command after another.

## Demo

Running a three-command script on a photo:

```console
$ ./build/runscrim docs/demo.scrim
==> Running scrim: docs/demo.scrim
Applying command 'Open filename:input/lion.png'
Applying command 'To_gray_scale'
Applying command 'invert'
Applying command 'Save filename:docs/demo.png'
```

The script `docs/demo.scrim` is `open input/lion.png`, then `to_gray_scale`,
then `invert`. The result:

![demo](docs/demo.png)

## Features

- **18 commands**: `blank`, `open`, `save`, `invert`, `to_gray_scale`,
  `replace`, `fill`, `h_mirror`, `v_mirror`, `move`, `slide`, `crop`,
  `resize`, `rotate_left`, `rotate_right`, `scaleup`, `add` and `chain`. See
  the full [command reference](docs/commands.md).
- **Composable pipelines**: `chain` runs other scripts on the current image,
  with cycle protection so scripts can safely include shared fragments.
- **PNG input and output** through the vendored `stb` single-header libraries.
- **Pixel-exact test suite**: 56 scripts are executed and compared, pixel by
  pixel, against reference images.
- **Sanitizer-clean**: the whole suite runs under AddressSanitizer and
  UndefinedBehaviorSanitizer.

## Tech stack

- C++17, built with CMake (>= 3.16).
- `stb_image` and `stb_image_write` (vendored, public domain).
- GitHub Actions for CI, clang-format for style, AddressSanitizer and
  UndefinedBehaviorSanitizer for the test runs.

## How to run

```sh
cmake -S . -B build && cmake --build build
./build/runscrim docs/demo.scrim
```

Run the program from the project root, because the scripts refer to `input/`
and `output/` with relative paths. Any number of scripts can be passed at once.

## How to test

```sh
cmake -S . -B build -DENABLE_SANITIZERS=ON && cmake --build build
ctest --test-dir build --output-on-failure
```

The runner executes every script in `scrims/` and compares the produced image
with the reference in `expected/`. It writes its generated images to `output/`
and a detailed `test_log.txt`, both ignored by git.

## Project structure

```
CMakeLists.txt        build definition (prog_core library, runscrim, tester)
include/              public headers (core classes and Command/)
src/                  implementation (core modules and one file per command)
main/RunScrim.cpp     command-line tool: runs .scrim files
main/Tester.cpp       test runner: runs every scrim and compares the output
scrims/               the .scrim test scripts (56 top-level tests)
input/                sample input images used by the scripts
expected/             reference images, one per test
docs/                 command reference, design notes and the demo
```

## Design decisions and trade-offs

- **A script pipeline instead of an interactive UI.** Text scripts are easy to
  read, diff, test and reuse, which is exactly what this project needs. An
  interactive menu was left out of scope.
- **The command pattern.** Every operation is a `Command` subclass with an
  `apply(Image*)` method. A command may work in place or build a new image and
  hand it back, which keeps geometry commands simple. Adding an operation is a
  matter of one class and one line in the parser.
- **Tests at the image level.** For an image editor, running the real scripts
  and comparing the final PNG pixel by pixel is stronger and simpler than
  unit-testing individual helpers, and it exercises the parser, the commands
  and the PNG round trip together.
- **Vendored `stb`.** Two single-header files mean there are no external
  dependencies and the project builds anywhere a C++17 compiler exists. The
  small cost is third-party code in the tree, whose warnings are silenced
  locally.
- **Sanitizers opt-in.** `-DENABLE_SANITIZERS=ON` turns on AddressSanitizer and
  UndefinedBehaviorSanitizer, and CI always builds with them. Keeping them
  optional keeps a plain build fast.

## Authors and credits

- Lucas Tavares ([@LucaMaguire81](https://github.com/LucaMaguire81))
- Pedro ([@Pedro0605](https://github.com/Pedro0605))

The initial project skeleton (image/PNG plumbing, the parser scaffold and the
test runner) was provided by the teaching staff of the Programming course.

## License

Released under the [MIT License](LICENSE).
