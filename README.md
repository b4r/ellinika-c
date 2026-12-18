# Ελληνικά-C — one source tree

**Greek on the surface; genuine ISO C underneath.** Ελληνικά-C is a Greek-language vocabulary, learning and reference layer over the ordinary C language and its standard library. It is **not** a new compiler, VM, garbage collector, replacement libc, or new dialect with changed semantics.

This is the **consolidated source tree**, not a release collection. The single project version is stored in `docs/catalog.json` (`project.version`, currently `0.25.0`). It identifies the recovered compiler baseline; the bilingual documentation improvements in this tree have **not** been promoted to a new numbered compiler release. ISO C edition profiles (K&R compatibility, C89/C90/C95/C99/C11/C17/C23, and draft C2y) are **language targets**, not versions of Ελληνικά-C.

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
| Linux | `ellinika-c-linux-amd64.tar.gz` | `ellinika-c-linux-arm64.tar.gz` |
| macOS | `ellinika-c-macos-amd64.tar.gz` (Intel) | `ellinika-c-macos-arm64.tar.gz` (Apple Silicon) |
| Windows | `ellinika-c-windows-amd64.tar.gz` | `ellinika-c-windows-arm64.tar.gz` |

For example, download the Linux AMD64 archive and `SHA256SUMS` to an empty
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
six targets. Each job checks the executable format, architecture and version,
looks up a Greek abbreviation, exports both manuals, then compiles and runs
a Greek C17 example in a temporary directory. Each passing job retains its
archive in **Actions** for seven days.

| Event | Automatic publication after all six jobs pass |
|---|---|
| Push or manual run on the default branch | One prerelease per commit, tagged `ci-<short-sha>` |
| Push of a tag such as `v0.25.0` | Stable release for that version |
| Push of a tag such as `v0.25.0-rc.1` | Prerelease for that tag |
| Pull request, other branch or unrelated tag | Actions artifacts only |

Use a version tag matching `project.version` in `docs/catalog.json` for a
numbered release. Each publication includes the six archives and `SHA256SUMS`.
The release job alone requests `contents: write`. It uses the automatic
GitHub Actions token. Repository and organization rules must permit release
and tag creation. Published assets are preserved on reruns.

### Λήψεις και αυτόματες εκδόσεις

Στην ενότητα **Releases** διατίθενται τα εκτελέσιμα για Linux, macOS και
Windows σε AMD64 και ARM64. Κάθε αρχείο περιλαμβάνει το εκτελέσιμο και την
άδεια χρήσης. Το εγχειρίδιο και οι κεφαλίδες είναι ενσωματωμένα. Η μεταγλώττιση
προγραμμάτων C απαιτεί τοπικό μεταγλωττιστή.

Μετά την επιτυχία και των έξι ελέγχων, κάθε νέα υποβολή στον προεπιλεγμένο
κλάδο δημιουργεί δοκιμαστική έκδοση. Το ίδιο ισχύει για τη χειροκίνητη εκτέλεση
στον ίδιο κλάδο. Μια ετικέτα όπως `v0.25.0` δημοσιεύει σταθερή έκδοση, ενώ
η `v0.25.0-rc.1` δημοσιεύει δοκιμαστική έκδοση. Τα αρχεία συνοδεύονται από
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
| `dsqrt` | `γενική_ρίζα_σε_διπλή` | `ρίζα_δ` |
| `truncl` | `αποκοπή_προς_μηδέν_εκτεταμένης_ακρίβειας` | `αποκ_ε` |
| `sin` | `ημίτονο` | `ημ` |
| `printf` | `εμφάνισε` | `εμφ` |
| `strlen` | `μήκος_κειμένου` | `μήκ_κ` |

See the first section of the learning chapter in either edition for a worked program.
The letters α and ε in the truncation family distinguish απλή and εκτεταμένη ακρίβεια.
The δ in ρίζα_δ denotes the double result of the narrowing macro. Use ρίζα for sqrt.

```sh
./build/ellinika-c show ρίζα_δ
./build/ellinika-c compile examples/shorthand.c --std c23 -o build/shorthand
./build/shorthand
make gcc-examples
```

The sample prints `3 3 -2 -2` on a host with C23 dsqrt support.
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
| `docs/catalog.json` | **Only authoritative Greek/C vocabulary and reference catalog** (1,593 entries, 1,543 original spellings plus 854 short spellings) |
| `docs/header-guides.json` | Bilingual purpose, background, history and example source for all 31 C23 standard headers |
| `docs/learning-labs/` | Progressive executable English/Greek paired examples and tests |
| `docs/diagnostics.json` | Compiler diagnostic explanation rules |
| `tools/build.py` | Generate offline HTML docs, man pages and Greek header sources |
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

The English and Greek editions each cover 1,593 entries. The reference has 844 declarations or generic and macro synopses, 862 paired programs and 31 header guides. A macro synopsis shows how to call the interface. Use the actual header when compiling. Each edition labels input, expected output and host requirements. The 47 examples that require additional library or draft features have been exercised with test-only adapters. Native verification of those features remains open. Some families share notes and historical context.

Η ελληνική και η αγγλική έκδοση περιέχουν από 1.593 λήμματα, 844 δηλώσεις ή συνόψεις κλήσεων, 862 ζεύγη προγραμμάτων και 31 οδηγούς κεφαλίδων. Οι συνόψεις δείχνουν τον τρόπο κλήσης. Για τη μεταγλώττιση χρησιμοποίησε την αντίστοιχη κεφαλίδα. Τα 47 ζεύγη που απαιτούν επιπλέον δυνατότητες ελέγχθηκαν με βοηθητικό κώδικα δοκιμών. Εκκρεμεί ο έλεγχός τους με εγγενή υποστήριξη από το σύστημα.

### Offline reference / Τεκμηρίωση χωρίς σύνδεση

```sh
make docs
firefox docs/site/index.html
./build/ellinika-c show printf
./build/ellinika-c man ./manual
```

EN: HTML pages preserve the bilingual PHP-manual-style reading order. Individual manual entries include Greek and conventional C examples where authored, expected stdout and stderr conditions, and related material. Missing deeper explanations are not treated as finished.

EL: Οι σελίδες HTML ακολουθούν τη δίγλωσση διάταξη του εγχειριδίου PHP. Τα λήμματα περιλαμβάνουν, όπου έχουν συνταχθεί, παραδείγματα σε Ελληνικά-C και συμβατική C, αναμενόμενη έξοδο, προϋποθέσεις και συναφές υλικό. Οι ελλείψεις αναλυτικών επεξηγήσεων παραμένουν ανοικτές.

## Maintainer continuity

Start with **`START-HERE.txt`**. The maintenance guide in **`LLM-CONTINUITY.md`** covers architecture, documentation and tests. See **`PHILOSOPHY.md`** for design principles and **`TODO.md`** for open work. Engineering records are in `docs/maintainer/reference/` and `docs/maintainer/history/`.

See PROGRESS.md for the current counts and TESTING.md for exact commands. GCC 14.2 executed 846 native pairs and 47 pairs with explicit test-only support on Debian x86-64. The JSON report records every native probe failure. Clang and signed Git fixture results from earlier versions do not establish coverage for this revision.

## License

See `LICENSE`. Language behavior remains the behavior of ISO C and the target libc/compiler. Ελληνικά-C does not claim to repair dangerous C APIs, signed overflow, undefined behavior, pointer lifetime, or ABI behavior.

## Localized offline manual / Εγχειρίδιο εκτός σύνδεσης

The new PHP-manual-inspired English and Greek editions are generated from the same catalog and embedded in the executable. Open `docs/site/en/index.html` or `docs/site/el/index.html` after building, or export the site using `ellinika-c docs ./manual` and open `manual/en/index.html` or `manual/el/index.html`. Language switching preserves the current page; both editions have the same Greek/C source examples. The legacy site is retained for existing bookmarks and maintainer resources. No issue-reporting panel is generated.

Οι νέες αγγλικές και ελληνικές εκδόσεις του εγχειριδίου παράγονται από τον ίδιο κατάλογο και ενσωματώνονται στο εκτελέσιμο. Ανοίξτε `docs/site/el/index.html` ή `docs/site/en/index.html` μετά τη μεταγλώττιση, ή εξαγάγετε το εγχειρίδιο με `ellinika-c docs ./manual`. Η αλλαγή γλώσσας διατηρεί την τρέχουσα σελίδα· τα παραδείγματα Ελληνικά-C και C παραμένουν ίδια. Οι παλαιότεροι πόροι διατηρούνται για συμβατότητα. Δεν παράγεται πλαίσιο αναφοράς προβλημάτων.

Linux remains the primary target for full qualification. Automated binary publication requires a successful smoke test on each of the six targets. Full technical and linguistic review of the reference is still required: the generated `manual-coverage.json` records conservative field-presence gaps. The catalog version remains 0.25.0 until the manual is genuinely complete and the release tests pass.
