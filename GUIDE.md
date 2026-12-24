# Ελληνικά-C guide

[Quick start](README.md) · [Γρήγορη εκκίνηση](README.el.md) · [Downloads](#verify-downloads) · [macOS](#macos-first-run) · [GCC One](#gcc-one) · [C++](#your-first-c-program) · [Assembly](#assembly) · [Build](#build-from-source) · [Releases](#versioning)

## Verify downloads

Choose a matching operating system and CPU in the [download table](README.md#1-download-ελληνικά-c).
Linux `uname -m` reports `x86_64` for x64 and `aarch64` for ARM64. On a Mac, check **About This Mac** for Intel or an Apple chip. On Windows check **Settings → System → About → System type**.

Get `SHA256SUMS` from the same release as each file, either [Ελληνικά-C](https://github.com/b4r/ellinika-c/releases/latest) or [GCC One](https://github.com/b4r/gcc-one/releases/latest). The two projects have different checksum lists. Compare the SHA-256 digest for the exact filename before extracting or renaming it. If the digest differs, stop. The examples below assume one Ελληνικά-C archive in the current folder.

**Linux**

```sh
sha256sum ellinika-c-*.tar.gz
tar -xzf ellinika-c-*.tar.gz
```

**macOS**

```sh
shasum -a 256 ellinika-c-*.tar.gz
tar -xzf ellinika-c-*.tar.gz
```

**Windows PowerShell**

```powershell
$archive = Get-Item .\ellinika-c-windows-*.zip
Get-FileHash $archive.FullName -Algorithm SHA256
Expand-Archive -LiteralPath $archive.FullName -DestinationPath .\ellinika-c
Set-Location .\ellinika-c
```

For the optional compiler, hash the downloaded executable itself. For instance, on an Intel Mac run `shasum -a 256 gcc-macos-x86_64` and compare it with GCC One’s digest. A matching checksum checks file integrity. Get the files from a source you trust.

## macOS first run

These steps apply to Intel and Apple silicon. The tools for compilation come with Xcode or the smaller [Command Line Tools package](https://developer.apple.com/documentation/xcode/installing-the-command-line-tools). If `xcrun --sdk macosx --show-sdk-path` already prints an SDK path, skip installation. Otherwise run the following and finish the installer.

```sh
xcode-select --install
```

After installation, run `xcrun --sdk macosx --show-sdk-path` again. Apple Clang can now compile the example. [GCC One](#gcc-one) also uses the Apple SDK on macOS.

- **Permission denied** — The release archive records execute permission for `ellinika-c`. If extraction lost it, run `chmod u+x ./ellinika-c`. For a separately downloaded GCC One launcher renamed to `gcc`, run `chmod u+x ./gcc`.
- **Unverified developer** — After verifying the file and its source, try `./ellinika-c --version`. If macOS blocks it, review **System Settings → Privacy & Security → Open Anyway** for that file. Repeat for `./gcc --version` only if using GCC One. [Apple’s guidance](https://support.apple.com/en-us/102445) explains these warnings.
- **Damaged file, malware warning or mismatched digest** — Stop and check the download. Leave the security protections in place.

`xattr -p com.apple.quarantine ./ellinika-c` displays the quarantine attribute if present. Removing it with `xattr -d` skips a macOS protection. The standard setup above leaves it in place.

## GCC One

An installed GCC works directly. You can also use [b4r/gcc-one](https://github.com/b4r/gcc-one) without installing GCC system-wide. Pick the matching [compiler download](https://github.com/b4r/gcc-one/releases/latest). Its first run unpacks the compiler into a private cache, so it needs a writable user directory. GCC One currently lists macOS 15 or newer for both Mac builds.

For system-wide access, place the verified launcher in a trusted directory on your `PATH` as `gcc` (`gcc.exe` on Windows). Set `CC=gcc` on a single compile command or use `export CC=gcc` for the session. In PowerShell, use `$env:CC = "gcc.exe"`. Check the selected path with `ellinika-c doctor`. An installed compiler already on `PATH` works too.

For a portable pair, rename the verified launcher to `gcc` (`gcc.exe` on Windows) and put it next to `ellinika-c` in its own trusted folder. This works from other working directories too. Run `doctor` to check both resolved compiler paths.

**Linux and macOS**

```sh
chmod u+x ./gcc
./ellinika-c doctor
```

**Windows PowerShell**

```powershell
.\ellinika-c.exe doctor
```

The CLI checks these in order.

1. An explicit `CC` for C or `CXX` for C++. If the selected executable is missing, the command reports the problem and stops.
2. `gcc` for C or `g++` for C++ beside the running Ελληνικά-C binary, with the `.exe` suffix on Windows.
3. An installed compiler on `PATH`. On macOS this can be Apple Clang.

To choose a particular compiler for this session, set `export CC="$PWD/gcc"` or `$env:CC = (Resolve-Path .\gcc.exe).Path`. To resume automatic selection, use `unset CC CXX` or `Remove-Item Env:CC, Env:CXX -ErrorAction SilentlyContinue` in PowerShell.

### Using GCC One for C++

The launcher selects C++ when called as `g++`. Create that second name once beside the launcher. Skip this step if you have an installed C++ compiler. Keep existing compiler files untouched.

**Linux and macOS**

```sh
ln -s ./gcc ./g++
./ellinika-c doctor
```

**Windows PowerShell** on NTFS

```powershell
New-Item -ItemType HardLink -Path .\g++.exe -Target (Resolve-Path .\gcc.exe).Path
.\ellinika-c.exe doctor
```

To select a launcher in a separate directory, set `export CXX="$PWD/g++"` or `$env:CXX = (Resolve-Path .\g++.exe).Path` in that directory.

Use just an executable path for `CXX`. A value like `gcc --c++` would be interpreted as a single filename.

## Assembly

Use the [quick start](README.md) to create `main.c`. With GCC selected, the following commands write a text file named `main.s`. Open it in your editor. The `--` passes the remaining flags to GCC. `-S` stops after producing assembly, `-O0` disables optimization, and `-fverbose-asm` requests extra comments.

**Linux and macOS**

```sh
./ellinika-c compile main.c -o main.s -- -S -O0 -fverbose-asm
```

**Windows PowerShell**

```powershell
.\ellinika-c.exe compile main.c -o main.s -- -S -O0 -fverbose-asm
```

For C++ with G++, use `main.cpp` and a different output such as `main-cpp.s`. With Apple Clang, use `-- -S -O0`. The processor and compiler affect the assembly.

## Project overview

Ελληνικά-C lets you write C with Greek names and compile it with a native C compiler. It also offers a starter vocabulary for C++17 and later. Both use the standard preprocessor. The offline manual includes Greek and English editions.

The CLI, manuals, editor packages and release builds share one project version in [docs/catalog.json](docs/catalog.json) under `project.version`. Run `make help` to see commands, `make version` to print the version or `make bump` to preview [release options](#versioning). See the [changelog](docs/maintainer/history/CHANGELOG.md) for the published baseline and subsequent changes. K&R, C89 through C23 and draft C2y identify C language profiles.

```c
#include <ellinika-c/ελληνικά.h>

ακέραιος κύρια(κενό)
{
    ακέραιος σύνολο = 0;
    για (ακέραιος n = 0; n < 1000; n++)
        αν (n % 3 == 0 ή n % 5 == 0)
            σύνολο += n;
    εμφάνισε("%d\n", σύνολο);
    επέστρεψε 0;
}
```

Output: `233168`. The actual compiler is the host's GCC, Clang or another supported C toolchain; Ελληνικά-C provides the vocabulary, reference, diagnostics, translation bridge and compiler driver.

## Your first C++ program

Use an installed C++17 compiler and standard library or [set up GCC One for C++](#using-gcc-one-for-c). Save the following as `main.cpp` in UTF-8 next to the downloaded Ελληνικά-C executable.

```cpp
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακέραιος κύρια() {
    τυπ::ροή_εξόδου << "Γεια σου, C++!\n";
    επέστρεψε 0;
}
```

**Linux and macOS**

```sh
./ellinika-c compile main.cpp -o hello
./hello
```

**Windows PowerShell**

```powershell
.\ellinika-c.exe compile main.cpp -o hello.exe
.\hello.exe
```

Both print `Γεια σου, C++!`. The command `ellinika-c cpp τυπική_βιβλιοθήκη::έξ_κ` lists all four qualified names for `std::cout`.

### From the source directory

```sh
make
./build/ellinika-c compile examples/cpp-hello.cpp -o build/hello
./build/hello
./build/ellinika-c cpp τυπ::διάνυσμα
CXX=g++ ./build/ellinika-c compile examples/cpp-vector.cpp --std c++20 -o build/vector
./build/vector
```

| English | Ελληνικά |
|---|---|
| Open `docs/site/en/cpp.html`. Nine introductory examples and 1,044 reference and header examples pair Greek code with ordinary C++. | Άνοιξε το `docs/site/el/cpp.html`. Εννέα εισαγωγικά παραδείγματα και 1.044 παραδείγματα αναφοράς και κεφαλίδων παρουσιάζουν τον ίδιο κώδικα σε Ελληνικά-C++ και σε C++. |
| Include the standard headers first, then `<ellinika-c/ελληνικά.hpp>` or `<ellinika-c/ellinika.hpp>`. Use the `.h` headers for C. | Βάλε πρώτα τις τυπικές κεφαλίδες και μετά την `<ellinika-c/ελληνικά.hpp>` ή την `<ellinika-c/ellinika.hpp>`. Οι κεφαλίδες `.h` προορίζονται για τη C. |
| `compile` and `preprocess` select C++17 for `.cpp`, `.cc`, `.cxx` and `.C`. Choose `--std c++17`, `c++20` or `c++23` explicitly to override the suffix. | Οι εντολές `compile` και `preprocess` επιλέγουν C++17 για `.cpp`, `.cc`, `.cxx` και `.C`. Με την επιλογή `--std` μπορείς να ορίσεις `c++17`, `c++20` ή `c++23` ανεξάρτητα από την κατάληξη. |
| Set `CXX` to one executable name or path. Pass extra flags to the command. MSVC uses `/std:c++latest` for `c++23`. | Η `CXX` δέχεται όνομα ή διαδρομή εκτελέσιμου. Δώσε επιπλέον επιλογές στην εντολή. Για `c++23` ο MSVC χρησιμοποιεί `/std:c++latest`. |

### Browse by header · Αναζήτηση ανά κεφαλίδα

```sh
./build/ellinika-c cpp --header
./build/ellinika-c cpp --header algorithm --std c++20
./build/ellinika-c συνσυν --κεφαλίδα numeric --πρότυπο c++23
./build/ellinika-c cpp std::ranges::remove --example=en
./build/ellinika-c features --std c++23
```

The header list defaults to the C++23 vocabulary. Compilation still defaults to C++17. The last command checks the local toolchain. In the manual, open **C++ → Header guides → <code>&lt;algorithm&gt;</code>** to compare iterator and range calls. Look at the result section before switching forms. For example, `std::remove` returns the new logical end while `std::ranges::remove` returns the tail to discard. Neither shrinks a vector.

Ο κατάλογος κεφαλίδων χρησιμοποιεί από προεπιλογή το λεξιλόγιο της C++23. Η μεταγλώττιση ξεκινά ακόμη με C++17. Η τελευταία εντολή ελέγχει τα τοπικά εργαλεία. Στο εγχειρίδιο άνοιξε **C++ → Οδηγοί κεφαλίδων → <code>&lt;algorithm&gt;</code>** και σύγκρινε τις κλήσεις. Η `std::remove` επιστρέφει το νέο λογικό τέλος, ενώ η `std::ranges::remove` επιστρέφει το τμήμα προς απόρριψη. Καμία δεν μικραίνει από μόνη της το διάνυσμα.

### Mixing spellings · Συνδυασμός ονομάτων

Choose either form on each side of `::`. All four lines in `examples/cpp-mixed.cpp` write to `std::cout`.
Διάλεξε πλήρες ή σύντομο όνομα σε κάθε πλευρά του `::`. Και οι τέσσερις γραφές αντιστοιχούν στην ίδια ροή εξόδου.

| Namespace · Χώρος ονομάτων | Full · Πλήρες | Short · Σύντομο |
|---|---|---|
| `τυπική_βιβλιοθήκη` | `τυπική_βιβλιοθήκη::ροή_εξόδου` | `τυπική_βιβλιοθήκη::έξ_κ` |
| `τυπ` | `τυπ::ροή_εξόδου` | `τυπ::έξ_κ` |

Use `ellinika-c cpp τυπική_βιβλιοθήκη::έξ_κ` to see all four. Browse `docs/site/en/cpp/cout.html` to change both parts in the example. The two unqualified names also work. Each Greek library macro includes `std::`, so use `std::cout` when writing the English prefix.

Δοκίμασε την εντολή `ellinika-c cpp τυπική_βιβλιοθήκη::έξ_κ` ή άλλαξε τις δύο επιλογές στο `docs/site/el/cpp/cout.html`. Μπορείς επίσης να γράψεις `ροή_εξόδου` ή `έξ_κ` χωρίς πρόθεμα. Η ελληνική μακροεντολή περιλαμβάνει ήδη το `std::`.

Run `ellinika-c cpp` to list 1,966 C++ mappings with 1,945 short forms, plus the Greek namespace. The mode beside each name is the earliest mode supported here. The C++ compiler supplies diagnostics. The `features` command checks both languages. The editor packages target C.

Με την `ellinika-c cpp` βλέπεις 1.966 αντιστοιχίσεις, 1.945 σύντομες γραφές και τον ελληνικό χώρο ονομάτων. Δίπλα σε κάθε όνομα φαίνεται η πρώτη έκδοση της C++ που το υποστηρίζει στο Ελληνικά-C. Τα διαγνωστικά προέρχονται από τον μεταγλωττιστή C++. Η `features` ελέγχει και τις δύο γλώσσες. Τα πρόσθετα για επεξεργαστές κώδικα αφορούν τη C.

Use `τυπ::` or `τυπική_βιβλιοθήκη::` with Greek library names. For example, `τυπ::διάνυσμα<ακ>`, `τυπ::διάν<ακ>` and `διάνυσμα<ακ>` all refer to `std::vector<int>`. Native `std::vector<int>` still works. Keep `std::` for English names because the existing Greek macros already include it.

### Examples from the binary · Παραδείγματα από το εκτελέσιμο

Use `show` for C and `cpp` for C++. The first example on the matching page is written to standard output. Without a language suffix the source uses Greek names. The example may still require a newer compiler, an optional header, linker flags or standard input. See the page for its requirements.

Χρησιμοποίησε `show` για C και `cpp` για C++. Το πρώτο παράδειγμα της αντίστοιχης σελίδας γράφεται στην τυπική έξοδο. Χωρίς επιλογή γλώσσας ο κώδικας χρησιμοποιεί ελληνικά ονόματα. Έλεγξε στη σελίδα αν χρειάζονται νεότερος μεταγλωττιστής, προαιρετική κεφαλίδα, επιλογές σύνδεσης ή δεδομένα εισόδου.

```sh
./build/ellinika-c show printf --example
./build/ellinika-c δείξε εμφάνισε --παράδειγμα=en
./build/ellinika-c cpp std::span --example=en
./build/ellinika-c συνσυν τυπ::όψη_περ --παράδειγμα
./build/ellinika-c standards c++20
./build/ellinika-c features --std c++20 --json
```

`standards` lists the vocabulary for that mode without running a compiler. `features` asks the selected `CXX` driver to compile small tests. Look under `headers` for include results, `api_probes` for individual declarations and `language_features` for selected syntax. Each successful name check establishes visibility in that header. Test overloads and linking by building the complete program.

Η `standards` εμφανίζει το λεξιλόγιο της έκδοσης χωρίς μεταγλωττιστή. Η `features` χρησιμοποιεί τον μεταγλωττιστή `CXX` για μικρές δοκιμές. Δες το `headers` για τις κεφαλίδες, το `api_probes` για τις επιμέρους δηλώσεις και το `language_features` για επιλεγμένες συντακτικές δυνατότητες. Έλεγξε την υπερφόρτωση και τη σύνδεση με κατασκευή ολόκληρου του προγράμματος.

For C++20 modules keep `module`, `export module` and `import` lines in their native form. Greek `εξ_ον` is available for ordinary exported declarations. The translator recognizes `.cppm` and `.ixx` and uses the ASCII header filename for module interfaces. Module compiler flags and build order depend on the toolchain.

Στις μονάδες C++20 διατήρησε τις γραμμές `module`, `export module` και `import` στη συμβατική μορφή. Για συνηθισμένες εξαγόμενες δηλώσεις υπάρχει το `εξ_ον`. Ο μεταφραστής αναγνωρίζει `.cppm` και `.ixx` και χρησιμοποιεί το όνομα κεφαλίδας με χαρακτήρες ASCII για διεπαφές μονάδων. Οι επιλογές μεταγλώττισης και η σειρά κατασκευής εξαρτώνται από τα εργαλεία.

<a id="cpp-c-headers"></a>
### From C to C++ · Από τη C στη C++

For the new short forms, `β_` stands for βιβλιοθήκη. Start with the C function and follow **C++ spelling** in either manual. The C++ page links back to the C entry. Existing spellings still work.

Στις νέες σύντομες γραφές το `β_` σημαίνει βιβλιοθήκη. Άνοιξε τη συνάρτηση στη C και ακολούθησε τον σύνδεσμο **Γραφή στη C++**. Στη σελίδα της C++ υπάρχει σύνδεσμος επιστροφής στη C. Οι παλιές γραφές εξακολουθούν να ισχύουν.

| C | Ελληνικά-C | C++ | Ελληνικά-C++ |
|---|---|---|---|
| `truncl(x)` | `αποκ_ε(x)` | `std::truncl(x)` | `τυπ::β_αποκ_ε(x)` |
| `fopen(path, "r")` | `άν_αρχ(path, "r")` | `std::fopen(path, "r")` | `τυπ::β_άν_αρχ(path, "r")` |
| `fclose(file)` | `κλ_αρχ(file)` | `std::fclose(file)` | `τυπ::β_κλ_αρχ(file)` |

```sh
./build/ellinika-c show truncl --example
./build/ellinika-c cpp std::truncl --example
./build/ellinika-c συνσυν τυπ::β_αποκ_ε --παράδειγμα=en
./build/ellinika-c cpp --header cmath --std c++17
```

Include `<cmath>` before the Greek C++ header. The example checks that truncating −2.75 toward zero gives −2 for both `float` and `long double`. The output is `1` when both tests pass. A name can belong to several headers. In `<cstdio>`, `std::remove(path)` removes a file. The three-argument version in `<algorithm>` moves the retained elements toward the front of a range.

Βάλε την `<cmath>` πριν από την ελληνική κεφαλίδα της C++. Το παράδειγμα ελέγχει ότι η αποκοπή του −2,75 προς το μηδέν δίνει −2 για `float` και `long double`. Τυπώνει `1` όταν πετυχαίνουν και οι δύο έλεγχοι. Ένα όνομα μπορεί να υπάρχει σε πολλές κεφαλίδες. Στην `<cstdio>` η `std::remove(path)` διαγράφει αρχείο. Η εκδοχή τριών ορισμάτων της `<algorithm>` μετακινεί τα στοιχεία που διατηρούνται προς την αρχή του εύρους.

<a id="cpp-methods"></a>
### Greek method calls · Ελληνικά ονόματα μεθόδων

Use these commands with an ordinary C++ file that declares a vector named `v`. The two styles give `v.πρόσθεσε(42)` and `v.πρόσθ(42)` for `v.push_back(42)`.

Δοκίμασε τις εντολές σε αρχείο C++ με διάνυσμα `v`. Η κλήση `v.push_back(42)` γίνεται `v.πρόσθεσε(42)` ή `v.πρόσθ(42)`.

```sh
./build/ellinika-c translate input.cpp --members=v --full -o full.cpp
./build/ellinika-c μετάφρασε input.cpp --μέλη=v --σύντομα -o short.cpp
./build/ellinika-c translate short.cpp --to english
./build/ellinika-c cpp .push_back
./build/ellinika-c cpp .release --example
./build/ellinika-c συνσυν .παρ_ιδ --παράδειγμα=en
./build/ellinika-c compile examples/cpp-members.cpp -o build/members
```

- **English** — `--members=v,p` selects calls on the named objects and pointers, such as `v.size()` and `p->empty()`. The translator checks spelling. Variables with the same name in separate scopes share the selection. For handwritten code include `<ellinika-c/ellinika_members.hpp>` last. Its 201 pairs of macros apply to the rest of the file. The default C++ header leaves those spellings free.
- **Ελληνικά** — Η `--μέλη=v,p` επιλέγει κλήσεις στα ονομασμένα αντικείμενα και στους δείκτες, όπως `v.size()` και `p->empty()`. Η επιλογή ισχύει και για ομώνυμες μεταβλητές σε άλλες εμβέλειες. Σε δικό σου κώδικα βάλε τελευταία την `<ellinika-c/ellinika_members.hpp>`. Τα 201 ζεύγη μακροεντολών ισχύουν για το υπόλοιπο αρχείο. Η βασική κεφαλίδα αφήνει τα ονόματα ελεύθερα.

#### Atomic counters, paths and dates / Ατομικοί μετρητές, διαδρομές και ημερομηνίες

Try a counter in both languages. The first three numbers are the values **before** each change. The last number is the value read back by `n.αν_ατ()` or `n.διάβασε_ατομικά()`. Both expand to `n.load()`.

Δοκίμασε τον μετρητή και στις δύο γλώσσες. Οι τρεις πρώτοι αριθμοί είναι οι τιμές **πριν** από κάθε αλλαγή. Ο τελευταίος είναι η τιμή που διαβάζει η `n.αν_ατ()` ή η `n.διάβασε_ατομικά()`. Και οι δύο γραφές αντιστοιχούν στην `n.load()`.

```sh
./build/ellinika-c cpp .load
./build/ellinika-c cpp .load --example
./build/ellinika-c cpp .load --example=en
./build/ellinika-c explain examples/cpp-method-calls-load.cpp
./build/ellinika-c compile examples/cpp-method-calls-load.cpp -o build/counter
./build/counter
# 10 40 45 42
```

| Command after `ellinika-c` | English | Ελληνικά |
|---|---|---|
| `cpp .extension --example` | Split `demo.tar.gz` into `demo.tar` and `.gz` without opening a file. | Χώρισε το `demo.tar.gz` σε `demo.tar` και `.gz` χωρίς να ανοίξεις αρχείο. |
| `cpp .ok --example` | Check February 29 in 2000 and 1900 with C++20. | Έλεγξε την 29η Φεβρουαρίου του 2000 και του 1900 με C++20. |
| `cpp .request_stop --example` | See why a second stop request returns false in C++20. | Δες γιατί το δεύτερο αίτημα διακοπής επιστρέφει ψευδές στη C++20. |

After the optional header, `explain` recognizes Greek method calls through `.` and `->`. The C++ version shown belongs to the example. The scanner cannot determine an object's type or resolve overloads.

Μετά την προαιρετική κεφαλίδα η `εξήγησε` αναγνωρίζει κλήσεις μεθόδων με ελληνικά ονόματα μέσω `.` και `->`. Η έκδοση C++ αφορά το παράδειγμα. Η ανάλυση δεν μπορεί να προσδιορίσει τον τύπο του αντικειμένου ή να επιλέξει υπερφόρτωση.

#### Parsing input and handling errors / Ανάγνωση και χειρισμός σφαλμάτων

```sh
./build/ellinika-c cpp τυπ::κείμ_δπ --example
./build/ellinika-c cpp std::stod --example=en
./build/ellinika-c compile examples/cpp-lib-use-stod.cpp -o build/parse
./build/parse
```

| English | Ελληνικά |
|---|---|
| `τυπ::κείμ_δπ` and `τυπική_βιβλιοθήκη::κείμενο_σε_διπλής_ακρίβειας` both call `std::stod`. The program prints `42`, `suffix` and `invalid` on separate lines. | Η `τυπ::κείμ_δπ` και η `τυπική_βιβλιοθήκη::κείμενο_σε_διπλής_ακρίβειας` καλούν τη `std::stod`. Το πρόγραμμα εμφανίζει `42`, `suffix` και `invalid` σε ξεχωριστές γραμμές. |
| `4.2e1` is 42. For `3kg` the number ends before the `k`. Checking the position catches that suffix. Empty input throws `std::invalid_argument`. | Το `4.2e1` ισούται με 42. Στο `3kg` ο αριθμός τελειώνει πριν από το `k`. Ο έλεγχος θέσης εντοπίζει την κατάληξη. Η κενή είσοδος προκαλεί `std::invalid_argument`. |
| Run `ellinika-c cpp .rdstate --example` for recovery after a failed stream read. Clear the flags, discard the invalid character, then try again. | Δοκίμασε `ellinika-c cpp .rdstate --example` για ανάκαμψη μετά από αποτυχημένη ανάγνωση. Επανάφερε τις σημαίες, παράλειψε τον άκυρο χαρακτήρα και δοκίμασε ξανά. |

The dot selects a method. For example, `.release` shows how to transfer a pointer from one `unique_ptr` to another. In the type traits guide, compare `std::is_integral<T>::value` with `std::is_integral_v<T>`. Both test whether `T` is an integer type. The short Greek form of the second expression is `τυπ::έλ_ακ<T>`.

Η τελεία δηλώνει μέθοδο. Για παράδειγμα, η `.release` δείχνει πώς μεταβιβάζεται ένας δείκτης από ένα `unique_ptr` σε άλλο. Στον οδηγό της `<type_traits>` σύγκρινε το `std::is_integral<T>::value` με το `std::is_integral_v<T>`. Και οι δύο εκφράσεις ελέγχουν αν ο `T` είναι ακέραιος τύπος. Η δεύτερη γράφεται σύντομα ως `τυπ::έλ_ακ<T>`.

Open `cpp-headers.html` in either manual for 107 C++23 header guides. Use `cpp-members.html` for the method list. Library names may include another namespace. For example, `τυπ::διαδρ_αρχ` means `std::filesystem::path`.

Άνοιξε τη σελίδα `cpp-headers.html` για τους 107 οδηγούς κεφαλίδων της C++23 ή τη `cpp-members.html` για τις μεθόδους. Στα ένθετα ονόματα, για παράδειγμα, η `τυπ::διαδρ_αρχ` αντιστοιχεί στη `std::filesystem::path`.

### Check C++ source · Έλεγχος κώδικα C++

```sh
./build/ellinika-c explain examples/cpp-lib-span.cpp
./build/ellinika-c lint examples/cpp-lib-span.cpp
./build/ellinika-c portability examples/cpp-lib-span.cpp --std c++20 --json
```

| English | Ελληνικά |
|---|---|
| `explain` groups Greek and English spellings, showing each name’s header, first line and number of uses. | Η `explain` ομαδοποιεί τις ελληνικές και τις αγγλικές γραφές και δείχνει την κεφαλίδα, την πρώτη γραμμή και το πλήθος εμφανίσεων κάθε ονόματος. |
| `lint` checks Unicode and mixed alphabets. It skips text in raw strings when checking identifiers. | Η `lint` ελέγχει το Unicode και την ανάμειξη αλφαβήτων. Κατά τον έλεγχο των αναγνωριστικών αγνοεί το κείμενο σε ακατέργαστες συμβολοσειρές. |
| Remove `--std c++20` to see why `std::span` needs a newer mode than the C++17 default. An `ELP001` warning gives the first line and the required mode. | Αν αφαιρέσεις το `--std c++20`, θα δεις γιατί η `std::span` χρειάζεται νεότερη έκδοση από την προεπιλεγμένη C++17. Η προειδοποίηση `ELP001` δείχνει την πρώτη γραμμή και την απαιτούμενη έκδοση. |
| These checks work without a compiler on C++ sources and `.hpp`, `.hh`, `.hxx` or `.H` headers. They recognize catalog names, including qualified `std::` names. They do not resolve scopes or evaluate conditional branches. Compile to check syntax, types and the installed library. | Οι έλεγχοι λειτουργούν χωρίς μεταγλωττιστή σε αρχεία C++ και κεφαλίδες `.hpp`, `.hh`, `.hxx` ή `.H`. Αναγνωρίζουν ονόματα του καταλόγου, μεταξύ τους και όσα έχουν πρόθεμα `std::`. Δεν εξετάζουν την εμβέλεια ούτε αξιολογούν συνθήκες του προεπεξεργαστή. Για έλεγχο σύνταξης, τύπων και της εγκατεστημένης βιβλιοθήκης χρειάζεται μεταγλώττιση. |

## Numeric literals · Αριθμητικές σταθερές

| Standard | Full form | Short form | Availability |
|---|---|---|---|
| `0x0ab3` | `δεκαεξαδικό(0ab3)` | `β16(0ab3)` | C and C++ |
| `052` | `οκταδικό(52)` | `β8(52)` | C and C++ |
| `0b101010` | `δυαδικό(101010)` | `β2(101010)` | C23 and C++14 onward |
| `1.0DF` | `δεκαδική_σταθερά32(1.0)` | `δ32(1.0)` | C with decimal support |
| `1.0DD` | `δεκαδική_σταθερά64(1.0)` | `δ64(1.0)` | C with decimal support |
| `1.0DL` | `δεκαδική_σταθερά128(1.0)` | `δ128(1.0)` | C with decimal support |

Supply a single literal token. Leave the base prefix or floating suffix to the helper. Write a minus sign outside the parentheses. `δ64(1.00)` produces `1.00DD` with the trailing zeros intact. A compiler can support the literal even if its C library lacks `quantum`. See `docs/site/en/numbers.html` for examples.

Δώσε μία σταθερά χωρίς πρόθεμα βάσης ή κατάληξη τύπου και βάλε το αρνητικό πρόσημο έξω από τις παρενθέσεις. Το `δ64(1.00)` παράγει `1.00DD` και διατηρεί τα τελικά μηδενικά. Ο μεταγλωττιστής μπορεί να δέχεται τη σταθερά ακόμη και αν η βιβλιοθήκη C δεν παρέχει τη `quantum`. Δες τα παραδείγματα στο `docs/site/el/numbers.html`.

```sh
./build/ellinika-c literals
./build/ellinika-c compile examples/numbers.c --std c23 -o build/numbers
./build/numbers
make test-literals
```

## Binary downloads and GitHub Actions

Open [Releases](https://github.com/b4r/ellinika-c/releases) for binaries. Choose the archive for the operating
system and CPU. Each archive contains one executable and the MIT license.

| Target | AMD64 | ARM64 |
|---|---|---|
| Linux (glibc) | `ellinika-c-linux-amd64.tar.gz` | `ellinika-c-linux-arm64.tar.gz` |
| Linux (musl) | `ellinika-c-linux-musl-amd64.tar.gz` | `ellinika-c-linux-musl-arm64.tar.gz` |
| macOS | `ellinika-c-macos-amd64.tar.gz` (Intel) | `ellinika-c-macos-arm64.tar.gz` (Apple Silicon) |
| Windows | `ellinika-c-windows-amd64.zip` | `ellinika-c-windows-arm64.zip` |

For Alpine Linux or another musl distribution, choose **Linux (musl)**.
The musl executable is linked statically and the archive includes
`musl-COPYRIGHT`. The choice of executable does not determine the libc of
programs you compile. That depends on the local C toolchain.

For example, download the Linux glibc AMD64 archive and `SHA256SUMS` to an empty
directory. Check the digest before extracting the executable.

```sh
sha256sum --check --ignore-missing SHA256SUMS
tar -xzf ellinika-c-linux-amd64.tar.gz
./ellinika-c --version
```

On Windows, run `.\ellinika-c.exe --version` after extraction. The executable
embeds both manuals and the headers. Compiling C programs requires a host C
compiler. The checksums cover the archives. See [macOS first run](#macos-first-run) if macOS asks for approval.

The **Build Ελληνικά-C** workflow in `.github/workflows/build.yml` builds
eight targets. A numbered tag must match the catalog before any build starts.
Each job checks the executable format, architecture and version,
looks up a Greek abbreviation, exports both manuals, then compiles and runs
Greek C17 and C++17 examples in a temporary directory using the runner’s host compilers. Linux glibc jobs also run `make test-cpp test-literals`. Each passing job retains its
archive in **Actions** for seven days.

| Event | Automatic publication after all eight builds pass |
|---|---|
| Push or manual run on the default branch | One prerelease per commit, tagged `ci-<short-sha>` |
| Push of the matching `vMAJOR.MINOR.PATCH` tag | Stable release for that version |
| Push of a matching tag with a prerelease suffix such as `-rc.1` | Prerelease for that tag |
| Pull request, other branch or unrelated tag | Actions artifacts only |

### Versioning

Run `make help` for a list of commands. Plain `make` still builds the project and prints a short guide. If your shell already provides Make completion, type `make bump-` and press Tab twice.

| Command | Effect |
|---|---|
| `make version` | Print the current catalog version. |
| `make bump` | Show the next patch, minor and major numbers without editing anything. `make version bump` and `make version-bump` also show this preview. |
| `make bump-patch` | Increment the last number for compatible fixes. |
| `make bump-minor` | Increment the middle number for a new feature and reset the patch to zero. |
| `make bump-major` | Increment the first number for an incompatible change and reset the others to zero. |
| `make bump VERSION=2.0.0-rc.1` | Set an explicit higher version, including a prerelease if needed. Omit the leading `v`. |
| `make tag-preview` | Compare the catalog with committed HEAD and check that the tag is available locally. |
| `make tag` | Create an annotated local tag for that commit. |

**Once per clone**, run `make install-hooks` if you want reminders. An ordinary commit shows the staged version, including any difference from your working copy. A numbered tag that disagrees with its target commit prints a warning. These reminders allow Git to finish. They never stage, bump, commit, tag or push anything. Tag warnings use Git’s reference transaction hook and may also appear when fetching tags. Run `make uninstall-hooks` to remove the reminders. Both commands preserve unrelated hooks and respect a custom `core.hooksPath`. For an existing hook setup, the standalone scripts live in `tools/hooks/`.

**For a release**, choose one bump command before the release commit. Skip the bump if the catalog already has the desired version. The bump updates `docs/catalog.json` and regenerates resources. For example, to prepare a compatible feature release, run

```sh
make bump-minor
make test
git status --short
git diff --stat
```

Review and stage the intended source and generated changes, then commit. After committing, run

```sh
make tag-preview
make tag
```

The tag helper requires a clean tracked tree and reads the committed version. It never replaces an existing tag. A catalog value of `1.6.0` gives `v1.6.0`. To check a proposed spelling against the working catalog alone, use `make check-version TAG=v1.6.0` with the appropriate number. Pushing is a separate step. For a remote named `origin` you can push the branch with `git push origin HEAD` and the specific tag with `git push origin "refs/tags/v$(make -s version)"`.

Each publication includes the eight archives and `SHA256SUMS`.
The release job alone requests `contents: write`. It uses the automatic
GitHub Actions token. Repository and organization rules must permit release
and tag creation. Published assets are preserved on reruns.

### Λήψεις και αυτόματες εκδόσεις

Στην ενότητα **Releases** διατίθενται τα εκτελέσιμα για Linux, macOS και
Windows σε AMD64 και ARM64. Κάθε αρχείο περιλαμβάνει το εκτελέσιμο και την
άδεια χρήσης. Το εγχειρίδιο και οι κεφαλίδες είναι ενσωματωμένα. Η μεταγλώττιση
προγραμμάτων C απαιτεί τοπικό μεταγλωττιστή.

Για Alpine Linux ή άλλη διανομή που χρησιμοποιεί τη musl, επίλεξε το αρχείο
**Linux (musl)** για τον επεξεργαστή σου. Η musl συνδέεται στατικά με το
εκτελέσιμο. Η βιβλιοθήκη C των δικών σου προγραμμάτων εξαρτάται από τον
τοπικό μεταγλωττιστή και τις ρυθμίσεις του.

Μετά την επιτυχία και των οκτώ ελέγχων, κάθε νέα υποβολή στον προεπιλεγμένο
κλάδο δημιουργεί δοκιμαστική έκδοση. Το ίδιο ισχύει για τη χειροκίνητη εκτέλεση
στον ίδιο κλάδο. Η εντολή `make version` εμφανίζει την έκδοση του καταλόγου.
Για αριθμημένη έκδοση πρόσθεσε το πρόθεμα `v` μόνο στην ετικέτα Git.
Η ετικέτα πρέπει να ταιριάζει ακριβώς με την έκδοση του καταλόγου, μαζί με
τυχόν κατάληξη δοκιμαστικής έκδοσης όπως `-rc.1`. Τα αρχεία συνοδεύονται από
το `SHA256SUMS`. Τα pull requests παράγουν αρχεία μόνο στην ενότητα **Actions**.

### Αλλαγή έκδοσης

Η εντολή `make help` εμφανίζει τις διαθέσιμες εντολές. Η `make bump` δείχνει τις επόμενες εκδόσεις χωρίς να αλλάζει αρχεία. Για διορθώσεις δώσε `make bump-patch`, για νέες δυνατότητες `make bump-minor` και για ασύμβατες αλλαγές `make bump-major`. Διάλεξε μία από αυτές πριν από την καταχώριση της έκδοσης. Αν ο κατάλογος έχει ήδη τη σωστή έκδοση, παράλειψε αυτό το βήμα.

Εκτέλεσε `make test`, έλεγξε τις αλλαγές και καταχώρισέ τες στο Git. Στη συνέχεια η `make tag-preview` ελέγχει την τελευταία καταχώριση και η `make tag` δημιουργεί την αντίστοιχη τοπική ετικέτα. Η αποστολή στο αποθετήριο γίνεται χωριστά.

Για προαιρετικές υπενθυμίσεις κατά την καταχώριση ή τη δημιουργία ετικέτας, εκτέλεσε μία φορά `make install-hooks` σε κάθε τοπικό αντίγραφο. Οι προειδοποιήσεις δεν εμποδίζουν το Git. Αφαιρούνται με `make uninstall-hooks`.

## Build from source

On Debian, the build needs the C toolchain, Make and Python 3.

```sh
sudo apt-get install build-essential python3
make
./build/ellinika-c --help
```

Στο Debian αρκούν τα πακέτα `build-essential` και `python3` για τη μεταγλώττιση.
Οι προαιρετικοί έλεγχοι JavaScript περιγράφονται στο `TESTING.md`.

See [TESTING.md](TESTING.md) for optional test tools.

`make` generates the headers, documentation and editor support from the canonical catalog; embeds these resources into `src/generated.inc`; then compiles `src/ellinika_c.c` into `build/ellinika-c`. The Linux build attempts static linking by default (`HOST_LDFLAGS=-static`). If the required static system libraries aren't installed, use `make HOST_LDFLAGS=` to build dynamically instead. On macOS the makefile uses a native dynamically linked executable; Windows cross-build support is described in the historical engineering notes, **not verified by this archive**.

```sh
make test                           # Native regression suite and documentation integrity audit
python3 docs/learning-labs/test.py   # Paired Ελληνικά-C / conventional C documentation tests
make docs                           # Export docs into build/generated-html/
python3 tools/build.py              # Generate docs/site/, include/, man/ and editor sources
make editor-support                 # Regenerate Vim/Neovim + additional editor grammars
make source-archive                 # Produce one clean ellinika-c-source.zip
```

`make clean` **removes generated outputs**, including `include/`, `editor/`, `docs/site/`, and `src/generated.inc`; they are regenerated by `make` or the commands above. The archive deliberately includes generated **text source** for `include/` and `editor/` so you can read the Greek mappings and use editor highlighting immediately, without running the build.

### Short names / Σύντομες γραφές

Use the original and shorter spellings together. No additional header is needed.
They are ordinary object-like macros. Avoid using either form for your own variable
names in files that include the corresponding header. Source identifiers are exact,
including accents. Search and manual lookup accept unaccented queries.

Οι δύο γραφές μπορούν να συνυπάρχουν στο ίδιο αρχείο. Είναι μακροεντολές, οπότε
απόφυγε τα ίδια ονόματα για δικές σου μεταβλητές. Στον κώδικα οι τόνοι έχουν σημασία.

| C | Πλήρης γραφή | Σύντομη γραφή |
|---|---|---|
| `int` | `ακέραιος` | `ακ` |
| `uint32_t` | `απρόσημος32` | `αακ32` |
| `wint_t` | `ευρύς_ακέραιος_χαρακτήρα` | `εακ` |
| `WINT_MAX` | `μέγιστο_ευρέος_ακεραίου` | `εακ_μεγ` |
| `WINT_MIN` | `ελάχιστο_ευρέος_ακεραίου` | `εακ_ελ` |
| `WINT_WIDTH` | `πλάτος_ευρέος_ακεραίου` | `εακ_πλ` |
| `dsqrt` | `γενική_ρίζα_σε_διπλή` | `ρίζα_δ` |
| `truncl` | `αποκοπή_προς_μηδέν_εκτεταμένης_ακρίβειας` | `αποκ_ε` |
| `sin` | `ημίτονο` | `ημ` |
| `SCNxFAST32` | `μορφή_ανάγνωσης_δεκαεξαδικού_γρήγορου_32` | `διάβ_16_γ32` |
| `PRIxFAST32` | `μορφή_εκτύπωσης_δεκαεξαδικού_γρήγορου_32` | `εμφ_16_γ32` |
| `printf` | `εμφάνισε` | `εμφ` |
| `strlen` | `μήκος_κειμένου` | `μήκ_κ` |
| `&` | `κατά_μπιτ_και` | `δυφ_και` |
| `\|` | `κατά_μπιτ_ή` | `δυφ_ή` |
| `^` | `κατά_μπιτ_αποκλειστικό_ή` | `δυφ_αή` |
| `~` | `συμπλήρωμα_μπιτ` | `δυφ_όχι` |
| `&=` | `κατά_μπιτ_και_ανάθεση` | `δυφ_και_α` |
| `\|=` | `κατά_μπιτ_ή_ανάθεση` | `δυφ_ή_α` |
| `^=` | `κατά_μπιτ_αποκλειστικό_ή_ανάθεση` | `δυφ_αή_α` |

The type comes first. Add `_μεγ` for a maximum, `_ελ` for a minimum or `_πλ` for a C23 width in bits. See the [C17 example](examples/type-names.c) and the types and limits section of either learning chapter. In the reference, expand the short form below a program to see just the featured name abbreviated.

Πρώτα γράψε τον τύπο. Πρόσθεσε `_μεγ` για το μέγιστο, `_ελ` για το ελάχιστο ή `_πλ` για το πλάτος σε bit στη C23. Στα μαθήματα θα βρεις την ενότητα «Τύποι και όρια». Στο λήμμα άνοιξε τη σύντομη γραφή κάτω από το παράδειγμα για να δεις πώς συντομεύεται το συγκεκριμένο όνομα.


### Bitwise operators / Τελεστές κατά μπιτ

The prefix `δυφ` means binary digit, `αή` means exclusive OR and the final
`_α` means assignment. For example, `x δυφ_αή_α 3u;` expands to `x ^= 3u;`.
With `x` initially 6, this toggles the two lowest bits and stores 5.
Older mixed-script spellings remain available in the same headers and in search.

Το `δυφ` σημαίνει δυαδικό ψηφίο, το `αή` αποκλειστικό Ή και η κατάληξη
`_α` ανάθεση. Αν η `x` έχει αρχική τιμή 6, η `x δυφ_αή_α 3u;` αντιστρέφει τα
δύο τελευταία μπιτ και αποθηκεύει την τιμή 5. Οι παλαιότερες γραφές που
συνδυάζουν ελληνικά και λατινικά γράμματα παραμένουν διαθέσιμες στις
ίδιες κεφαλίδες και στην αναζήτηση.

### Math names / Μαθηματικές συναρτήσεις

The letters α and ε in the truncation family distinguish απλή and εκτεταμένη ακρίβεια.
The δ in ρίζα_δ denotes the double result of the narrowing macro. Use ρίζα for sqrt.

```sh
./build/ellinika-c show εακ_μεγ
./build/ellinika-c compile examples/type-names.c --std c17 -o build/type-names
./build/type-names
./build/ellinika-c show ρίζα_δ
./build/ellinika-c compile examples/shorthand.c --std c23 -o build/shorthand
./build/shorthand
make gcc-examples
```

The C17 sample prints `3 1`. The C23 sample prints `3 3 -2 -2` on a host with C23 dsqrt support.
The GCC example target reports native and test-only runs separately.
Use `make gcc-native` for strict validation against the host alone.

## Translation

The same command works with C and C++. Without options, `translate` recognizes Ελληνικά-C headers or Greek vocabulary and produces conventional source. Otherwise it produces full Greek names. For mixed input, give the direction explicitly. Use `-o` for a separate output file or omit it to print the result. Translation works without a compiler.

From a source build, try this round trip. Both programs print `12`.

```sh
./build/ellinika-c translate examples/cpp-vector.cpp --to english -o build/plain.cpp
g++ -std=c++20 build/plain.cpp -o build/plain
./build/plain
./build/ellinika-c translate build/plain.cpp --to greek --short -o build/greek.cpp
CXX=g++ ./build/ellinika-c compile build/greek.cpp --std c++20 -o build/greek
./build/greek
```

| Option | Greek equivalent | Effect |
|---|---|---|
| `--to english` or `--to en` | `--προς αγγλικά` | Expand Greek vocabulary and remove Ελληνικά-C includes |
| `--to greek` or `--to el` | `--προς ελληνικά` | Translate conventional names using the catalog |
| `--full` | `--πλήρη` | Use full names such as `τυπική_βιβλιοθήκη::ροή_εξόδου` |
| `--short` | `--σύντομα` | Use short names such as `τυπ::έξ_κ` where available |
| `-o FILE` or `--output FILE` | `--έξοδος FILE` | Write to a different file |

Both spelling options imply Greek output. They also convert existing Greek names, including mixed namespace spellings. For example, `τυπική_βιβλιοθήκη::έξ_κ` becomes `τυπ::έξ_κ` with `--short`. With `--full` it becomes `τυπική_βιβλιοθήκη::ροή_εξόδου`.

```sh
./build/ellinika-c translate examples/cpp-mixed.cpp --short -o build/compact.cpp
./build/ellinika-c translate build/compact.cpp --full -o build/expanded.cpp
```

A C++ suffix (`.cpp`, `.cc`, `.cxx`, `.C`, `.hpp`, `.hh`, `.hxx` or `.H`) selects the C++ vocabulary. In C++ the translator recognizes supported `std::` names and leaves unqualified library names alone. For C, the generated `ellinika_translate.h` supplies names while keeping the original library includes. Compile translated Greek files with Ελληνικά-C or export the headers and use your compiler’s `-I` option.

This is a token-based conversion. It preserves comments, strings, character literals, numeric spellings and unknown names when translating to Greek. It cannot resolve scopes, expand conditional code or distinguish every user-defined name from a library name. Macro stringification and token pasting can change meaning. Review and test the result, especially with macros or mixed vocabulary. Use `preprocess` to inspect actual macro expansion.

### Compile and translate

```sh
./build/ellinika-c compile examples/euler1.c -o euler1
./euler1
./build/ellinika-c translate examples/euler1.c -o ordinary-c.c
./build/ellinika-c search μνήμη
./build/ellinika-c show εμφάνισε
./build/ellinika-c history
./build/ellinika-c coverage
./build/ellinika-c standards c23
./build/ellinika-c features --std c23
```

C17 remains the default portability target. A requested historical or newer C profile is validated against the host toolchain rather than fabricated or silently downgraded. A C2y profile is explicitly draft/WIP, not part of a completed C2y compatibility claim.

## Source map

| Path | Purpose |
|---|---|
| `README.md`, `README.el.md`, `GUIDE.md` | English and Greek quick starts and this detailed guide |
| `src/ellinika_c.c`, `src/*.inc` | **Actual native C implementation** (CLI, compiler bridge, translation, diagnostics, lint, etc.) |
| `docs/catalog.json` | **C and C++ vocabulary and reference catalog** (C has 1,604 entries, 1,554 full names, 1,538 short forms and 258 compatibility aliases) |
| `docs/header-guides.json` | Bilingual purpose, background, history and example source for all 31 C23 standard headers |
| `docs/learning-labs/` | Progressive executable English/Greek paired examples and tests |
| `docs/diagnostics.json` | Compiler diagnostic explanation rules |
| `tools/build.py` | Generate offline HTML docs, man pages and Greek header sources |
| `tools/localized_manual.py`, `tools/manual_lessons.py`, `docs/manual-assets/` | Shared page structure, bilingual lessons, styling and offline navigation |
| `tools/cpp_vocabulary.py`, `tools/cpp_manual.py`, `tools/cpp_reference.py` | Generate the C++ headers and guide from `cpp` in the catalog and `examples/cpp-*.cpp` |
| `tools/build_vim.py`, `tools/build_editors.py` | Produce syntax/indent/filetype support from the catalog |
| `tools/embed.py` | Create generated C resource section embedded in the native executable |
| `include/ellinika-c/` | **C and C++ header sources** generated from the catalog; included for reading and direct use |
| `editor/vim/` | **Vim/Neovim highlighting**, filetype detection, indentation, help, and plugin source |
| `editor/kate/`, `editor/vscode/`, `editor/sublime/`, `editor/textmate/` | Other editor package sources (not compiled binaries) |
| `tests/`, `platform-kit/` | Build, behavior, portability and native validation procedures |

`docs/site/`, `man/`, `src/generated.inc` and `build/` are **generated**, and therefore intentionally excluded from the distribution. After `make`, `docs/site/index.html` is available for offline browsing; `make docs` also creates an exported site under `build/generated-html/`.

### Vim/Neovim

The source grammar is `editor/vim/syntax/ellinika-c.vim` and its companion `editor/vim/{ftdetect,ftplugin,indent,plugin,doc}/`. These are usable **without building the compiler**. You can copy the **contents** of `editor/vim/` into `~/.vim/` (Vim), or `~/.config/nvim/` (Neovim), preserving their subdirectories. Alternatively, after building:

```sh
./build/ellinika-c editor vim ~/.vim
./build/ellinika-c editor nvim ~/.config/nvim
```

Editor grammars are generated from the vocabulary catalog; do not maintain a separate list of Greek words inside the Vim source. Actual runtime validation of non-Vim graphical editor integrations remains incomplete and should not be implied by the presence of files.

## Bilingual documentation policy

A good reference entry must teach **both** Ελληνικά-C and conventional C. Show the complete Greek program first and the equivalent C program alongside it; explain why it works, not just what line to copy. For nontrivial interfaces include multiple progressive examples, parameters, returns, errors/UB warnings, standard-of-introduction, later changes, portability and related interfaces. Avoid presenting the existence of a Greek alias as a full tutorial.

The English and Greek editions each cover 1,604 entries. The reference has 855 declarations or generic and macro synopses, 1,619 paired programs and 31 header guides. A macro synopsis shows how to call the interface. Use the actual header when compiling. Each edition labels input, expected output and host requirements. For the 11 optional Annex K string and memory functions, define `__STDC_WANT_LIB_EXT1__` to 1 before the first include. Check the host with `features --std c17 --json`. The 47 examples that require additional library or draft features have been exercised with test-only adapters. Native verification of those features remains open. Some families share notes and historical context.

Η ελληνική και η αγγλική έκδοση περιέχουν από 1.604 λήμματα, 855 δηλώσεις ή συνόψεις κλήσεων, 1.619 ζεύγη προγραμμάτων και 31 οδηγούς κεφαλίδων. Οι συνόψεις δείχνουν τον τρόπο κλήσης. Για τη μεταγλώττιση χρησιμοποίησε την αντίστοιχη κεφαλίδα. Για τις 11 προαιρετικές συναρτήσεις του παραρτήματος K όρισε την `__STDC_WANT_LIB_EXT1__` σε 1 πριν από την πρώτη κεφαλίδα. Έλεγξε το σύστημα με `features --std c17 --json`. Τα 47 ζεύγη που απαιτούν επιπλέον δυνατότητες ελέγχθηκαν με βοηθητικό κώδικα δοκιμών. Εκκρεμεί ο έλεγχός τους με εγγενή υποστήριξη από το σύστημα.

### Offline manual / Εγχειρίδιο εκτός σύνδεσης

When upgrading, export to a fresh directory. The exporter leaves unrelated files in place, including obsolete pages from older exports. The current editions live under `en/` and `el/`. The root `index.html` selects a language and `sources.html` opens the source register.

| English | Ελληνικά |
| --- | --- |
| Open `docs/site/en/index.html` after building. | Μετά τη μεταγλώττιση άνοιξε το `docs/site/el/index.html`. |
| Search by C name, full Greek name or short form. Try `dsqrt`, `γενική_ρίζα_σε_διπλή` or `ρίζα_δ`. | Αναζήτησε το όνομα στη C, την πλήρη ελληνική γραφή ή τη σύντομη μορφή. Δοκίμασε `dsqrt`, `γενική_ρίζα_σε_διπλή` ή `ρίζα_δ`. |
| Use the language switch to open the corresponding page. With JavaScript enabled, it keeps the selected section or search term. | Άλλαξε γλώσσα για να ανοίξεις την αντίστοιχη σελίδα. Με ενεργοποιημένη τη JavaScript διατηρείται η επιλεγμένη ενότητα ή ο όρος αναζήτησης. |

The executable can export both editions into a single directory. Open its index to select a language.

Το εκτελέσιμο εξάγει και τις δύο εκδόσεις στον ίδιο κατάλογο. Άνοιξε την αρχική σελίδα για να επιλέξεις γλώσσα.

```sh
./build/ellinika-c docs ./manual
xdg-open ./manual/index.html
./build/ellinika-c show printf
./build/ellinika-c man ./manual-man
```

## Maintainer continuity

Linux remains the primary target for full qualification. Automated binary publication requires a successful smoke test on each of the eight targets. The documentation audit measures field coverage. Independent technical and linguistic review remains open.

Start with **`START-HERE.txt`**. The maintenance guide in **`LLM-CONTINUITY.md`** covers architecture, documentation and tests. See **`PHILOSOPHY.md`** for design principles and **`TODO.md`** for open work. Engineering records are in `docs/maintainer/reference/` and `docs/maintainer/history/`.

See PROGRESS.md for the current counts and TESTING.md for exact commands. GCC 14.2 executed 1,592 native pairs, 11 Annex K fallback pairs and 47 pairs with explicit test-only support on Debian x86-64. The JSON report records every native probe failure. Clang and signed Git fixture results from earlier versions do not establish coverage for this revision.

## License

See `LICENSE`. Language behavior remains the behavior of ISO C and the target libc/compiler. Ελληνικά-C does not claim to repair dangerous C APIs, signed overflow, undefined behavior, pointer lifetime, or ABI behavior.
