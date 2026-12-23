# LC-3 Emulator

An instruction-level emulator of the LC-3 educational computer, written in C++17.

> 🚧 Work in progress — the repository is being restructured and documented.

## Build & Run (current structure)

From `tests/lc3tests`:

    make demo     # build and run the emulator
    make check    # build and run unit tests
    make clean    # remove build files

When asked for a program, try `../lc3/2048.bin`.

## Architecture

![Class diagram](docs/UML_LC3_Emulator.png)

## Credits

Unit tests use [`mu_test.h`](inc/mu_test.h), a minimal header-only test framework by Muhammad Zahalqa.