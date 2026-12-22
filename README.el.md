# Ελληνικά-C

[English](README.md) · [Αναλυτικός οδηγός](GUIDE.md) · [Μεταγλώττιση από τον πηγαίο κώδικα](GUIDE.md#build-from-source)

Γράψε C ή C++ με ελληνικά ονόματα. Το εκτελέσιμο περιλαμβάνει τις κεφαλίδες και το εγχειρίδιο στα ελληνικά και στα αγγλικά. Μπορείς να διαβάσεις το εγχειρίδιο και χωρίς μεταγλωττιστή.

## 1. Κατέβασε το Ελληνικά-C

Διάλεξε **ένα** αρχείο από τη μεσαία στήλη. Για τους περισσότερους υπολογιστές με επεξεργαστή Intel ή AMD διάλεξε **x64**. Για Mac με επεξεργαστή της σειράς M διάλεξε **Apple silicon**.

| Σύστημα | Ελληνικά-C | GCC One (προαιρετικά) |
|---|---|---|
| Linux (Debian, Ubuntu, Fedora…) | [x64][ec-linux-amd64] · [ARM64][ec-linux-arm64] | [x64][gcc-linux-glibc-amd64] · [ARM64][gcc-linux-glibc-arm64] |
| Linux (Alpine, musl) | [x64][ec-linux-musl-amd64] · [ARM64][ec-linux-musl-arm64] | [x64][gcc-linux-musl-amd64] · [ARM64][gcc-linux-musl-arm64] |
| Windows | [x64][ec-windows-amd64] · [ARM64][ec-windows-arm64] | [x64][gcc] · [ARM64][gcc-windows-arm64] |
| macOS | [Intel][ec-macos-amd64] · [Apple silicon][ec-macos-arm64] | [Intel][gcc-macos-x86_64] · [Apple silicon][gcc-macos-arm64] |

Στα Windows κάνε δεξί κλικ στο ZIP, επίλεξε **Εξαγωγή όλων** και άνοιξε το PowerShell στον νέο φάκελο. Σε Linux και macOS αποσυμπίεσε το `.tar.gz` και άνοιξε εκεί ένα τερματικό. Αν εμφανιστεί `Permission denied`, εκτέλεσε `chmod u+x ./ellinika-c`.

[Όλες οι εκδόσεις](https://github.com/b4r/ellinika-c/releases) · [Έλεγχος του αρχείου](GUIDE.md#verify-downloads)

## 2. Διάλεξε μεταγλωττιστή

Χρησιμοποίησε τον **GCC που έχεις ήδη εγκαταστήσει** ή το **[GCC One](https://github.com/b4r/gcc-one)**. Αρκεί μία από τις δύο επιλογές. Μπορείς επίσης να χρησιμοποιήσεις τον Clang.

- **Linux** — Αν χρειάζεσαι μεταγλωττιστή, εκτέλεσε `sudo apt install build-essential` σε Debian ή Ubuntu, `sudo dnf install gcc gcc-c++` σε Fedora ή `apk add build-base` ως διαχειριστής σε Alpine.
- **Windows** — Χρησιμοποίησε τον GCC του MinGW-w64 αν βρίσκεται στο `PATH` ή διάλεξε το GCC One από τον πίνακα.
- **macOS** — Αν δεν έχεις τα εργαλεία ανάπτυξης της Apple, εκτέλεσε μία φορά `xcode-select --install` και πάτησε **Εγκατάσταση**. Θα εγκατασταθούν ο Clang και το SDK. Το GCC One για Mac χρειάζεται επίσης το SDK και απαιτεί macOS 15 ή νεότερο.

Αν το macOS εμποδίζει την εκτέλεση αρχείου που εμπιστεύεσαι, δες τις [οδηγίες πρώτης εκτέλεσης](GUIDE.md#macos-first-run).

**Έχεις ήδη μεταγλωττιστή στο `PATH`;** [Πήγαινε στο παράδειγμα](#3-εκτέλεσε-το-πρώτο-σου-πρόγραμμα). Το Ελληνικά-C μπορεί να χρησιμοποιήσει τον GCC του συστήματος (`gcc` για C, `g++` για C++) ή τον Clang. Η μετάφραση του κώδικα και η ανάγνωση του εγχειριδίου λειτουργούν και χωρίς μεταγλωττιστή.

### Χρήση του GCC One

Κατέβασε και [επαλήθευσε](GUIDE.md#verify-downloads) το κατάλληλο αρχείο του GCC One. **Μετονόμασέ το σε `gcc` σε Linux ή macOS ή σε `gcc.exe` σε Windows.** Έπειτα διάλεξε πού θα το τοποθετήσεις.

- **Δίπλα στο `ellinika-c`** — Βάλε και τα δύο αρχεία στον ίδιο φάκελο που εμπιστεύεσαι. Το Ελληνικά-C βρίσκει εκεί τον μεταγλωττιστή ακόμα κι αν το εκτελείς από άλλον κατάλογο.
- **Στο `PATH`** — Βάλε το `gcc` σε έναν φάκελο του `PATH` που εμπιστεύεσαι. Επίλεξέ το ρητά με `export CC=gcc` ή με `$env:CC = "gcc.exe"` στο PowerShell.

Για την πρώτη επιλογή, άνοιξε τερματικό στον φάκελο με τα δύο αρχεία.

**Linux και macOS**

```sh
chmod u+x ./gcc
./ellinika-c doctor
```

**Windows PowerShell**

```powershell
.\ellinika-c.exe doctor
```

**Για C++**, [δώσε στο GCC One και δεύτερο όνομα](GUIDE.md#using-gcc-one-for-c), `g++` ή `g++.exe`. Σε Linux και macOS εκτέλεσε μία φορά την εντολή `ln -s ./gcc ./g++` στον ίδιο φάκελο.

Αν έχεις ορίσει τη μεταβλητή `CC` ή `CXX`, αυτή έχει προτεραιότητα. Αλλιώς το Ελληνικά-C ψάχνει πρώτα στον δικό του φάκελο και μετά στο `PATH`. Έλεγξε τις διαδρομές που εμφανίζει η εντολή `doctor`.

## 3. Εκτέλεσε το πρώτο σου πρόγραμμα

Αποθήκευσε τον παρακάτω κώδικα ως **`main.c`** στον ίδιο φάκελο με κωδικοποίηση UTF-8. Το πρόγραμμα τυπώνει **`42`**.

```c
#include <ellinika-c/ellinika_language.h>
#include <ellinika-c/ellinika_stdio.h>

ακέραιος κύρια(κενό) {
    εμφάνισε("%d\n", 6 * 7);
    επέστρεψε 0;
}
```

**Linux και macOS**

```sh
./ellinika-c compile main.c -o main
./main
```

**Windows PowerShell**

```powershell
.\ellinika-c.exe compile main.c -o main.exe
.\main.exe
```

## Μετάφραση C και C++ και προς τις δύο κατευθύνσεις

Δοκίμασε το παραπάνω πρόγραμμα. Με `--to english` παίρνεις κώδικα σε συμβατική C και με `--to greek` παίρνεις πάλι ελληνικά ονόματα. Οι ίδιες εντολές λειτουργούν και με αρχεία `.cpp`.

```sh
./ellinika-c translate main.c --to english -o plain.c
./ellinika-c translate plain.c --to greek --short -o short.c
```

Στο PowerShell χρησιμοποίησε το `.\ellinika-c.exe`. Με `--short` ή `--full` αλλάζεις και τα υπάρχοντα ελληνικά ονόματα. Παράλειψε το `-o` για προεπισκόπηση. Η μετάφραση αντικαθιστά γνωστά ονόματα. Έλεγξε το αποτέλεσμα πριν το χρησιμοποιήσεις. [Οδηγός μετάφρασης](GUIDE.md#translation)

<details>
<summary>Περισσότερα παραδείγματα · C++20/23, επιλογές μεταγλωττιστή και κώδικας assembly</summary>

Από τον κατάλογο του πηγαίου κώδικα σε Linux ή macOS, με το `g++` στο `PATH`, μεταγλώττισε και εκτέλεσε το παράδειγμα με το διάνυσμα. Τυπώνει `12`. Το επόμενο παράδειγμα χρησιμοποιεί μια όψη πίνακα της C++20. Το τελευταίο χρειάζεται βιβλιοθήκη C++23 που υποστηρίζει το `std::expected`.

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

Αν κατέβασες το εκτελέσιμο και το GCC One, δημιούργησε πρώτα το `g++` όπως περιγράφεται παραπάνω. Αποθήκευσε [το παράδειγμα C++](GUIDE.md#your-first-c-program) ως `main.cpp` δίπλα στο `./ellinika-c`. Ό,τι ακολουθεί το `--` περνά απευθείας στον μεταγλωττιστή. Οι παρακάτω εντολές του GCC παράγουν ένα βελτιστοποιημένο εκτελέσιμο και ξεχωριστά ένα αρχείο assembly για το πρώτο παράδειγμα.

```sh
./ellinika-c compile main.cpp --std c++20 -o main-cpp
./ellinika-c compile main.c --std c17 -o optimized -- -O2 -Wall
./ellinika-c compile main.c -o main.s -- -S -O0 -fverbose-asm
```

</details>

## Δοκίμασε ένα παράδειγμα C++

Το εκτελέσιμο περιέχει τα παραδείγματα αναφοράς. Με διαθέσιμο μεταγλωττιστή C++, δοκίμασε τη `std::span` στον κατάλογο του `ellinika-c`. Τυπώνει `3 42`. Διάλεξε νέο όνομα αρχείου γιατί το `>` αντικαθιστά το αρχείο.

```bash
./ellinika-c cpp std::span --example > span.cpp
./ellinika-c compile span.cpp --std c++20 -o span
./span
```

Η εντολή `./ellinika-c συνσυν --κεφαλίδα algorithm --πρότυπο c++20` εμφανίζει τα ελληνικά ονόματα μιας κεφαλίδας. Παράλειψε το όνομα της κεφαλίδας για να δεις όλες τις κεφαλίδες με το πλήθος ονομάτων τους.

Άλλαξε το `--example` σε `--example=en` για συμβατική C++. Για C δοκίμασε `./ellinika-c show printf --example`. Στο PowerShell χρησιμοποίησε `.\ellinika-c.exe` και αποθήκευσε τον κώδικα ως UTF-8.

[Σύγκρινε τις γραφές της C και της C++](GUIDE.md#cpp-c-headers). Για παράδειγμα, στη C η `truncl(x)` γράφεται `αποκ_ε(x)` και στη C++ η `std::truncl(x)` γράφεται `τυπ::β_αποκ_ε(x)`.

Για ελληνικά ονόματα μεθόδων δοκίμασε `./ellinika-c μετάφρασε input.cpp --μέλη=v --σύντομα`. Η `v.push_back(42)` γίνεται `v.πρόσθ(42)`. [Οδηγός μεθόδων και παραδείγματα κεφαλίδων](GUIDE.md#cpp-methods).

## Επόμενα βήματα

| Ενέργεια | Linux και macOS | Windows PowerShell |
|---|---|---|
| Έλεγχος μεταγλωττιστή | `./ellinika-c doctor` | `.\ellinika-c.exe doctor` |
| Αναζήτηση ονόματος | `./ellinika-c show εμφάνισε` | `.\ellinika-c.exe show εμφάνισε` |
| Εξαγωγή εγχειριδίων | `./ellinika-c docs manual` | `.\ellinika-c.exe docs manual` |

Άνοιξε το `manual/el/index.html` ή το `manual/en/index.html` στον φυλλομετρητή σου.

[Δοκίμασε C++](GUIDE.md#your-first-c-program) · [Παραγωγή κώδικα assembly](GUIDE.md#assembly) · [Εκδόσεις και Git](GUIDE.md#versioning) · [Άδεια MIT](LICENSE)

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
