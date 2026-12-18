# Ελληνικά-C bilingual executable examples / Δίγλωσσα εκτελέσιμα παραδείγματα

These examples were generated using the *existing* catalog's Greek aliases from the recovered v0.25.0 source. Each `*-el.c` program uses Ελληνικά-C and the standard C counterpart is `*-c.c`. The examples are supplied as educational documentation; they do not change C semantics or alias definitions.

**Build conventional C:** `cc -std=c17 -Wall -Wextra -Wpedantic 10-printf-c.c -o /tmp/printf-c`

**Build Ελληνικά-C (after generating headers):** `cc -std=c17 -Wall -Wextra -Wpedantic -I../../include 10-printf-el.c -o /tmp/printf-el`

The include path `../../include` is relative to `docs/learning-labs`, not the build output directory. Actual recipes are in `docs/learning-labs/test.py`.

From the project root, run `python3 docs/learning-labs/test.py --jobs 4`.
Use the requested language mode shown on each reference example. Most examples
use C17, some use C11, C23 or the draft C2y profile. The harness links with
`-lm -pthread`, supplies input, and checks documented outputs. See TESTING.md
for the exact validation scope and the distinction between failures and skips.

Από τον κύριο κατάλογο εκτέλεσε `python3 docs/learning-labs/test.py --jobs 4`.
Η δοκιμή μεταγλωττίζει τα δύο προγράμματα, παρέχει την είσοδο και συγκρίνει
την έξοδο. Αν λείπει δυνατότητα του συστήματος, η αναφορά καταγράφει παράλειψη.


Use `make gcc-examples` from the project root for all GCC lab variants.
The test-only adapters run only when the named host feature is unavailable.
`make gcc-native` fails if any interface needs a substitute. See TESTING.md.

Εκτέλεσε `make gcc-examples` για τις δύο γραφές και τη συμβατική C. Η αναφορά
ξεχωρίζει τις δοκιμές που χρησιμοποίησαν βοηθητικό κώδικα λόγω έλλειψης
υποστήριξης από το σύστημα. Η εντολή `make gcc-native` απαιτεί εγγενή υποστήριξη
για όλες τις λειτουργίες.
