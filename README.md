# Ελληνικά-C — one source tree

**Greek on the surface; genuine ISO C underneath.** Ελληνικά-C is a Greek-language vocabulary, learning and reference layer over the ordinary C language and its standard library. It is **not** a new compiler, VM, garbage collector, replacement libc, or new dialect with changed semantics.

The CLI, manuals, editor packages and release builds share one project version in [docs/catalog.json](docs/catalog.json) under `project.version`. Run `make version` to print it. See the [changelog](docs/maintainer/history/CHANGELOG.md) for the published baseline and subsequent changes. K&R, C89 through C23 and draft C2y identify C language profiles.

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
a Greek C17 example in a temporary directory. Each passing job retains its
archive in **Actions** for seven days.

| Event | Automatic publication after all eight builds pass |
|---|---|
| Push or manual run on the default branch | One prerelease per commit, tagged `ci-<short-sha>` |
| Push of the matching `vMAJOR.MINOR.PATCH` tag | Stable release for that version |
| Push of a matching tag with a prerelease suffix such as `-rc.1` | Prerelease for that tag |
| Pull request, other branch or unrelated tag | Actions artifacts only |

### Versioning

Use `MAJOR.MINOR.PATCH` in the catalog. Increment the patch number for
compatible fixes, the minor number for compatible features, and the major
number for breaking changes. Prefix the Git tag with `v` only. If the catalog
includes a prerelease suffix, the tag must include the same suffix.

After editing the catalog, run `make` and `make test`. Commit the regenerated
text files alongside the catalog. Check a proposed tag with
`make check-version TAG=v1.2.0` before tagging the tested commit. Use a new
tag for each release and preserve existing tags.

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
| `docs/catalog.json` | **Only authoritative Greek/C vocabulary and reference catalog** (1,593 entries, 1,543 full names, 1,514 short forms and 258 compatibility aliases) |
| `docs/header-guides.json` | Bilingual purpose, background, history and example source for all 31 C23 standard headers |
| `docs/learning-labs/` | Progressive executable English/Greek paired examples and tests |
| `docs/diagnostics.json` | Compiler diagnostic explanation rules |
| `tools/build.py` | Generate offline HTML docs, man pages and Greek header sources |
| `tools/localized_manual.py`, `tools/manual_lessons.py`, `docs/manual-assets/` | Shared page structure, bilingual lessons, styling and offline navigation |
| `tools/build_vim.py`, `tools/build_editors.py` | Produce syntax/indent/filetype support from the catalog |
| `tools/embed.py` | Create generated C resource section embedded in the native executable |
| `include/ellinika-c/` | **Text C header sources** generated from the catalog; included for reading and direct use |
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

| English | Ελληνικά |
| --- | --- |
| Open `docs/site/en/index.html` after building. | Μετά τη μεταγλώττιση άνοιξε το `docs/site/el/index.html`. |
| Search by C name, full Greek name or short form. Try `dsqrt`, `γενική_ρίζα_σε_διπλή` or `ρίζα_δ`. | Αναζήτησε το όνομα στη C, την πλήρη ελληνική γραφή ή τη σύντομη μορφή. Δοκίμασε `dsqrt`, `γενική_ρίζα_σε_διπλή` ή `ρίζα_δ`. |
| Use the language switch to open the corresponding page. With JavaScript enabled, it keeps the selected section or search term. | Άλλαξε γλώσσα για να ανοίξεις την αντίστοιχη σελίδα. Με ενεργοποιημένη τη JavaScript διατηρείται η επιλεγμένη ενότητα ή ο όρος αναζήτησης. |

The executable can export both editions into a single directory. Open its index to select a language. Older resources are available from `legacy.html`.

Το εκτελέσιμο εξάγει και τις δύο εκδόσεις στον ίδιο κατάλογο. Άνοιξε την αρχική σελίδα για να επιλέξεις γλώσσα. Το παλαιότερο υλικό παραμένει διαθέσιμο στο `legacy.html`.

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
