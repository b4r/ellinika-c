# Ελληνικά-C — one source tree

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

## Start with C++ · Πρώτα βήματα στη C++

Use a C++ compiler and standard library for C++ programs. The CLI itself still builds with a C compiler and Python. Reading the exported manual requires neither compiler.

```cpp
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακέραιος κύρια() {
    τυπ::ροή_εξόδου << "Γεια σου, C++!\n";
    επέστρεψε 0;
}
```

```sh
make -j"$(nproc)"
./build/ellinika-c compile examples/cpp-hello.cpp -o build/hello
./build/hello
./build/ellinika-c cpp τυπ::διάνυσμα
CXX=g++ ./build/ellinika-c compile examples/cpp-vector.cpp --std c++20 -o build/vector
./build/vector
```

| English | Ελληνικά |
|---|---|
| Open `docs/site/en/cpp.html`. Nine introductory examples and 31 library examples pair Greek code with ordinary C++. | Άνοιξε το `docs/site/el/cpp.html`. Εννέα εισαγωγικά παραδείγματα και 31 παραδείγματα της βιβλιοθήκης παρουσιάζουν τον ίδιο κώδικα σε Ελληνικά-C++ και σε C++. |
| Include the standard headers first, then `<ellinika-c/ελληνικά.hpp>` or `<ellinika-c/ellinika.hpp>`. Use the `.h` headers for C. | Βάλε πρώτα τις τυπικές κεφαλίδες και μετά την `<ellinika-c/ελληνικά.hpp>` ή την `<ellinika-c/ellinika.hpp>`. Οι κεφαλίδες `.h` προορίζονται για τη C. |
| `compile` and `preprocess` select C++17 for `.cpp`, `.cc`, `.cxx` and `.C`. Choose `--std c++17`, `c++20` or `c++23` explicitly to override the suffix. | Οι εντολές `compile` και `preprocess` επιλέγουν C++17 για `.cpp`, `.cc`, `.cxx` και `.C`. Με την επιλογή `--std` μπορείς να ορίσεις `c++17`, `c++20` ή `c++23` ανεξάρτητα από την κατάληξη. |
| Set `CXX` to one executable name or path. Pass extra flags to the command. MSVC uses `/std:c++latest` for `c++23`. | Η `CXX` δέχεται όνομα ή διαδρομή εκτελέσιμου. Δώσε επιπλέον επιλογές στην εντολή. Για `c++23` ο MSVC χρησιμοποιεί `/std:c++latest`. |

### Mixing spellings · Συνδυασμός ονομάτων

Choose either form on each side of `::`. All four lines in `examples/cpp-mixed.cpp` write to `std::cout`.
Διάλεξε πλήρες ή σύντομο όνομα σε κάθε πλευρά του `::`. Και οι τέσσερις γραφές αντιστοιχούν στην ίδια ροή εξόδου.

| Namespace · Χώρος ονομάτων | Full · Πλήρες | Short · Σύντομο |
|---|---|---|
| `τυπική_βιβλιοθήκη` | `τυπική_βιβλιοθήκη::ροή_εξόδου` | `τυπική_βιβλιοθήκη::έξ_κ` |
| `τυπ` | `τυπ::ροή_εξόδου` | `τυπ::έξ_κ` |

Use `ellinika-c cpp τυπική_βιβλιοθήκη::έξ_κ` to see all four. Browse `docs/site/en/cpp/cout.html` to change both parts in the example. The two unqualified names also work. Each Greek library macro includes `std::`, so use `std::cout` when writing the English prefix.

Δοκίμασε την εντολή `ellinika-c cpp τυπική_βιβλιοθήκη::έξ_κ` ή άλλαξε τις δύο επιλογές στο `docs/site/el/cpp/cout.html`. Μπορείς επίσης να γράψεις `ροή_εξόδου` ή `έξ_κ` χωρίς πρόθεμα. Η ελληνική μακροεντολή περιλαμβάνει ήδη το `std::`.

Run `ellinika-c cpp` to list 188 C++ mappings with 167 short forms, plus the Greek namespace. The C++ layer covers selected language and library names. The editor packages, teaching diagnostics, `translate`, `explain`, `lint`, `features` and `portability` still target C. The selected C++ compiler supplies C++ diagnostics.

Use `τυπ::` or `τυπική_βιβλιοθήκη::` with Greek library names. For example, `τυπ::διάνυσμα<ακ>`, `τυπ::διάν<ακ>` and `διάνυσμα<ακ>` all refer to `std::vector<int>`. Native `std::vector<int>` still works. Keep `std::` for English names because the existing Greek macros already include it.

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

Open **Releases** for tested binaries. Choose the archive for the operating
system and CPU. Each archive contains one executable and the MIT license.

| Target | AMD64 | ARM64 |
|---|---|---|
| Linux (glibc) | `ellinika-c-linux-amd64.tar.gz` | `ellinika-c-linux-arm64.tar.gz` |
| Linux (musl) | `ellinika-c-linux-musl-amd64.tar.gz` | `ellinika-c-linux-musl-arm64.tar.gz` |
| macOS | `ellinika-c-macos-amd64.tar.gz` (Intel) | `ellinika-c-macos-arm64.tar.gz` (Apple Silicon) |
| Windows | `ellinika-c-windows-amd64.tar.gz` | `ellinika-c-windows-arm64.tar.gz` |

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
compiler. The checksums cover the archives. The binaries are unsigned.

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
| `src/ellinika_c.c`, `src/*.inc` | **Actual native C implementation** (CLI, compiler bridge, translation, diagnostics, lint, etc.) |
| `docs/catalog.json` | **C and C++ vocabulary and reference catalog** (C has 1,593 entries, 1,543 full names, 1,527 short forms and 258 compatibility aliases) |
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

The English and Greek editions each cover 1,593 entries. The reference has 844 declarations or generic and macro synopses, 1,558 paired programs and 31 header guides. A macro synopsis shows how to call the interface. Use the actual header when compiling. Each edition labels input, expected output and host requirements. The 47 examples that require additional library or draft features have been exercised with test-only adapters. Native verification of those features remains open. Some families share notes and historical context.

Η ελληνική και η αγγλική έκδοση περιέχουν από 1.593 λήμματα, 844 δηλώσεις ή συνόψεις κλήσεων, 1.206 ζεύγη προγραμμάτων και 31 οδηγούς κεφαλίδων. Οι συνόψεις δείχνουν τον τρόπο κλήσης. Για τη μεταγλώττιση χρησιμοποίησε την αντίστοιχη κεφαλίδα. Τα 47 ζεύγη που απαιτούν επιπλέον δυνατότητες ελέγχθηκαν με βοηθητικό κώδικα δοκιμών. Εκκρεμεί ο έλεγχός τους με εγγενή υποστήριξη από το σύστημα.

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

See PROGRESS.md for the current counts and TESTING.md for exact commands. GCC 14.2 executed 1,542 native pairs and 47 pairs with explicit test-only support on Debian x86-64. The JSON report records every native probe failure. Clang and signed Git fixture results from earlier versions do not establish coverage for this revision.

## License

See `LICENSE`. Language behavior remains the behavior of ISO C and the target libc/compiler. Ελληνικά-C does not claim to repair dangerous C APIs, signed overflow, undefined behavior, pointer lifetime, or ABI behavior.
