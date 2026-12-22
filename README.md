# Ελληνικά-C

[Ελληνικά](README.el.md) · [Full guide](GUIDE.md) · [Build from source](GUIDE.md#build-from-source)

Write C or C++ with Greek names. The download includes the headers and both offline manuals. You only need a compiler to build programs.

## 1. Download Ελληνικά-C

Choose **one** file from the middle column. For a typical Intel or AMD PC, choose **x64**. On a Mac with an M-series chip, choose **Apple silicon**.

| System | Ελληνικά-C | GCC One (optional) |
|---|---|---|
| Linux (Debian, Ubuntu, Fedora…) | [x64][ec-linux-amd64] · [ARM64][ec-linux-arm64] | [x64][gcc-linux-glibc-amd64] · [ARM64][gcc-linux-glibc-arm64] |
| Linux (Alpine, musl) | [x64][ec-linux-musl-amd64] · [ARM64][ec-linux-musl-arm64] | [x64][gcc-linux-musl-amd64] · [ARM64][gcc-linux-musl-arm64] |
| Windows | [x64][ec-windows-amd64] · [ARM64][ec-windows-arm64] | [x64][gcc] · [ARM64][gcc-windows-arm64] |
| macOS | [Intel][ec-macos-amd64] · [Apple silicon][ec-macos-arm64] | [Intel][gcc-macos-x86_64] · [Apple silicon][gcc-macos-arm64] |

On Windows, right-click the ZIP, choose **Extract All** and open PowerShell in the extracted folder. On Linux and macOS, extract the `.tar.gz` and open a terminal there. If you see `Permission denied`, run `chmod u+x ./ellinika-c`.

[All releases](https://github.com/b4r/ellinika-c/releases) · [Verify a download](GUIDE.md#verify-downloads)

## 2. Choose a compiler

Use **GCC installed on your computer** or **[GCC One](https://github.com/b4r/gcc-one)**. One is enough. Clang also works.

- **Linux** — If you need a compiler, run `sudo apt install build-essential` on Debian or Ubuntu, `sudo dnf install gcc gcc-c++` on Fedora, or `apk add build-base` as root on Alpine.
- **Windows** — Use an installed MinGW-w64 GCC on your `PATH` or choose GCC One above.
- **macOS** — Run `xcode-select --install` once and click **Install** if you lack Apple's developer tools. This gives you Clang and the SDK. GCC One for Mac also needs the SDK and requires macOS 15 or newer.

If macOS blocks a trusted download, see [first-run help](GUIDE.md#macos-first-run).

**Already have a compiler on your `PATH`?** [Skip to the example](#3-run-your-first-program). Ελληνικά-C can use your system GCC (`gcc` for C, `g++` for C++) or Clang. You can translate source and read the manual without a compiler.

### Using GCC One

Download and [verify](GUIDE.md#verify-downloads) the matching GCC One file. **Rename it to `gcc` on Linux or macOS, or `gcc.exe` on Windows.** Then choose where to put it.

- **Beside `ellinika-c`** — Put both files in the same trusted folder. Ελληνικά-C finds the compiler there even when you run it from another directory.
- **On your `PATH`** — Put `gcc` in a trusted folder already on your `PATH`. Use `export CC=gcc` or `$env:CC = "gcc.exe"` in PowerShell to select it explicitly.

For the first option, open a terminal in the folder containing both files.

**Linux and macOS**

```sh
chmod u+x ./gcc
./ellinika-c doctor
```

**Windows PowerShell**

```powershell
.\ellinika-c.exe doctor
```

**For C++**, [give GCC One a second name](GUIDE.md#using-gcc-one-for-c), `g++` or `g++.exe`. On Linux and macOS, run `ln -s ./gcc ./g++` once in the same folder.

An explicit `CC` or `CXX` takes priority. Otherwise Ελληνικά-C checks its own folder, then searches `PATH`. Check the paths printed by `doctor`.

## 3. Run your first program

Save this as **`main.c`** in the same folder using UTF-8. It prints **`42`**.

```c
#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>

ακέραιος κύρια(κενό) {
    εμφάνισε("%d\n", 6 * 7);
    επέστρεψε 0;
}
```

**Linux and macOS**

```sh
./ellinika-c compile main.c -o main
./main
```

**Windows PowerShell**

```powershell
.\ellinika-c.exe compile main.c -o main.exe
.\main.exe
```

## Translate C and C++ in either direction

Try the program above. Use `--to english` to get ordinary C, then `--to greek` to get Greek names. The same commands work with `.cpp` files.

```sh
./ellinika-c translate main.c --to english -o plain.c
./ellinika-c translate plain.c --to greek --short -o short.c
```

In PowerShell use `.\ellinika-c.exe`. Use `--short` or `--full` to change existing Greek names too. Omit `-o` to preview the result. The translator replaces known names, so check the output before using it. [Translation guide](GUIDE.md#translation)

<details>
<summary>More examples · C++20/23, compiler flags and assembly</summary>

From the source directory on Linux or macOS, with `g++` on your `PATH`, build and run the vector example. It prints `12`. The next example uses a C++20 array view. The last one needs a C++23 library with `std::expected`.

```sh
make build
CXX=g++ ./build/ellinika-c compile examples/cpp-vector.cpp --std c++20 -o build/vector
./build/vector
./build/ellinika-c explain examples/cpp-lib-span.cpp
./build/ellinika-c compile examples/cpp-lib-span.cpp --std c++20 -o build/span
./build/span
./build/ellinika-c compile examples/cpp-lib-expected.cpp --std c++23 -o build/expected
./build/expected
```

For the downloaded executable, set up the `g++` name as described above. Save [the C++ example](GUIDE.md#your-first-c-program) as `main.cpp` next to `./ellinika-c`. Everything after `--` goes directly to the compiler. These GCC commands optimize the first example and generate readable assembly separately.

```sh
./ellinika-c compile main.cpp --std c++20 -o main-cpp
./ellinika-c compile main.c --std c17 -o optimized -- -O2 -Wall
./ellinika-c compile main.c -o main.s -- -S -O0 -fverbose-asm
```

</details>

## Try a C++ example

The downloaded binary contains the reference examples. From the directory containing `ellinika-c` and with a C++ compiler available, try `std::span`. It prints `3 42`. Use a new filename because `>` replaces the file.

```bash
./ellinika-c cpp std::span --example > span.cpp
./ellinika-c compile span.cpp --std c++20 -o span
./span
```

Change `--example` to `--example=en` for conventional C++. For C try `./ellinika-c show printf --example`. In PowerShell, use `.\ellinika-c.exe` and save source as UTF-8.

Use `./ellinika-c cpp --header algorithm --std c++20` to find Greek names for a header. Omit the header name for a list of headers and counts.

[Compare C and C++ spellings](GUIDE.md#cpp-c-headers). For example, `truncl(x)` is `αποκ_ε(x)` in C and `std::truncl(x)` is `τυπ::β_αποκ_ε(x)` in C++.

For Greek member calls, use `./ellinika-c translate input.cpp --members=v --short`. This converts `v.push_back(42)` to `v.πρόσθ(42)`. [See the method guide and header examples](GUIDE.md#cpp-methods).

## What next?

| Task | Linux and macOS | Windows PowerShell |
|---|---|---|
| Check the compiler | `./ellinika-c doctor` | `.\ellinika-c.exe doctor` |
| Look up a name | `./ellinika-c show εμφάνισε` | `.\ellinika-c.exe show εμφάνισε` |
| Export both manuals | `./ellinika-c docs manual` | `.\ellinika-c.exe docs manual` |

Open `manual/en/index.html` or `manual/el/index.html` in your browser.

[Try C++](GUIDE.md#your-first-c-program) · [Generate assembly](GUIDE.md#assembly) · [Version and Git commands](GUIDE.md#versioning) · [MIT license](LICENSE)

[ec-linux-amd64]: https://github.com/b4r/ellinika-c/releases/latest/download/ellinika-c-linux-amd64.tar.gz
[ec-linux-arm64]: https://github.com/b4r/ellinika-c/releases/latest/download/ellinika-c-linux-arm64.tar.gz
[gcc-linux-glibc-amd64]: https://github.com/b4r/gcc-one/releases/latest/download/gcc-linux-glibc-amd64
[gcc-linux-glibc-arm64]: https://github.com/b4r/gcc-one/releases/latest/download/gcc-linux-glibc-arm64
[ec-linux-musl-amd64]: https://github.com/b4r/ellinika-c/releases/latest/download/ellinika-c-linux-musl-amd64.tar.gz
[ec-linux-musl-arm64]: https://github.com/b4r/ellinika-c/releases/latest/download/ellinika-c-linux-musl-arm64.tar.gz
[gcc-linux-musl-amd64]: https://github.com/b4r/gcc-one/releases/latest/download/gcc-linux-musl-amd64
[gcc-linux-musl-arm64]: https://github.com/b4r/gcc-one/releases/latest/download/gcc-linux-musl-arm64
[ec-windows-amd64]: https://github.com/b4r/ellinika-c/releases/latest/download/ellinika-c-windows-amd64.zip
[ec-windows-arm64]: https://github.com/b4r/ellinika-c/releases/latest/download/ellinika-c-windows-arm64.zip
[gcc]: https://github.com/b4r/gcc-one/releases/latest/download/gcc.exe
[gcc-windows-arm64]: https://github.com/b4r/gcc-one/releases/latest/download/gcc-windows-arm64.exe
[ec-macos-amd64]: https://github.com/b4r/ellinika-c/releases/latest/download/ellinika-c-macos-amd64.tar.gz
[ec-macos-arm64]: https://github.com/b4r/ellinika-c/releases/latest/download/ellinika-c-macos-arm64.tar.gz
[gcc-macos-x86_64]: https://github.com/b4r/gcc-one/releases/latest/download/gcc-macos-x86_64
[gcc-macos-arm64]: https://github.com/b4r/gcc-one/releases/latest/download/gcc-macos-arm64
