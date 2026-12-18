#ifndef ELLINIKA_C_ELLINIKA_WCHAR_H
#define ELLINIKA_C_ELLINIKA_WCHAR_H

/* Generated Ελληνικά-C aliases for <wchar.h>. */
#include <wchar.h>

/* fgetwc — Διαβάζει wide character από wide-oriented stream. */
#define διάβασε_ευρύ_χαρακτήρα_από_ροή fgetwc
#define ευ_διάβρ fgetwc

/* fgetws — Διαβάζει wide string από stream. */
#define διάβασε_ευρύ_κείμενο fgetws
#define ευ_διάβγ fgetws

/* fputwc — Γράφει wide character σε stream. */
#define γράψε_ευρύ_χαρακτήρα_σε_ροή fputwc
#define ευ_γράψρ fputwc

/* fputws — Γράφει wide string σε stream. */
#define γράψε_ευρύ_κείμενο fputws
#define ευ_γράψγ fputws

/* getwchar — Διαβάζει wide character από stdin. */
#define διάβασε_ευρύ_χαρακτήρα getwchar
#define ευ_διάβχ getwchar

/* mbrtowc — Μετατρέπει multibyte sequence σε wide character χρησιμοποιώντας `mbstate_t`. */
#define πολυbyte_σε_ευρύ_με_κατάσταση mbrtowc
#define πβρ_ευ mbrtowc

/* mbsrtowcs — Μετατρέπει multibyte string σε wide string με state. */
#define πολυbyte_κείμενο_σε_ευρύ_με_κατάσταση mbsrtowcs
#define πβρ_ευκ mbsrtowcs

/* mbstate_t — Τύπος που αποθηκεύει conversion state για multibyte ακολουθίες. */
#define κατάσταση_πολυbyte mbstate_t

/* putwchar — Γράφει wide character στο stdout. */
#define εμφάνισε_ευρύ_χαρακτήρα putwchar
#define ευ_εμφχ putwchar

/* wchar_t — Ακέραιος τύπος για την αναπαράσταση ευρέων χαρακτήρων. */
#define ευρύς_χαρακτήρας wchar_t

/* wcrtomb — Μετατρέπει wide character σε multibyte sequence με explicit state. */
#define ευρύ_σε_πολυbyte_με_κατάσταση wcrtomb
#define ευρ_πβ wcrtomb

/* wcscat — Προσαρτά wide string. */
#define πρόσθεσε_ευρύ_κείμενο wcscat
#define ευ_έν_κ wcscat

/* wcschr — Βρίσκει πρώτη εμφάνιση wide character. */
#define βρες_ευρύ_χαρακτήρα wcschr
#define ευ_βρες_χ wcschr

/* wcscmp — Συγκρίνει δύο wide strings λεξικογραφικά. */
#define σύγκρινε_ευρύ_κείμενο wcscmp
#define ευ_συγκ_κ wcscmp

/* wcscpy — Αντιγράφει null-terminated wide string. */
#define αντέγραψε_ευρύ_κείμενο wcscpy
#define ευ_αντ_κ wcscpy

/* wcslen — Μετρά wide characters πριν το terminating null. */
#define μήκος_ευρέος_κειμένου wcslen
#define ευ_μήκ_κ wcslen

/* wcsncmp — Συγκρίνει μέχρι N wide characters. */
#define σύγκρινε_ευρύ_κείμενο_περιορισμένα wcsncmp
#define ευ_συγκ_κν wcsncmp

/* wcsncpy — Αντιγράφει μέχρι N wide characters. */
#define αντέγραψε_ευρύ_κείμενο_περιορισμένα wcsncpy
#define ευ_αντ_κν wcsncpy

/* wcsrchr — Βρίσκει τελευταία εμφάνιση wide character. */
#define βρες_τελευταίο_ευρύ_χαρακτήρα wcsrchr
#define ευ_τελ_χ wcsrchr

/* wcsrtombs — Μετατρέπει wide string σε multibyte string με state. */
#define ευρύ_κείμενο_σε_πολυbyte_με_κατάσταση wcsrtombs
#define ευκρ_πβ wcsrtombs

/* wcsstr — Βρίσκει wide substring. */
#define βρες_ευρύ_κείμενο wcsstr
#define ευ_βρες_κ wcsstr

/* wcstod — Μετατρέπει wide string σε `double`. */
#define ευρύ_κείμενο_σε_double wcstod
#define ευ_κσε_δ wcstod

/* wcstok — Tokenizes wide string με caller-supplied state. */
#define τεμάχισε_ευρύ_κείμενο wcstok
#define ευ_τεμ_κ wcstok

/* wcstol — Μετατρέπει wide string σε `long`. */
#define ευρύ_κείμενο_σε_μακρύ wcstol
#define ευ_κσε_μ wcstol

/* wcstoll — Μετατρέπει wide string σε `long long`. */
#define ευρύ_κείμενο_σε_πολύ_μακρύ wcstoll
#define ευ_κσε_μμ wcstoll

/* WEOF — Ειδική τιμή τέλους αρχείου ή σφάλματος για ευρείς χαρακτήρες. */
#define τέλος_ευρείας_ροής WEOF

/* wint_t — Ακέραιος τύπος ικανός να αναπαραστήσει wide character και `WEOF`. */
#define ευρύς_ακέραιος_χαρακτήρα wint_t

/* fwprintf — Μορφοποιημένη ευρεία έξοδος σε stream. */
#define μορφοποίησε_ευρεία_σε_ροή fwprintf
#define ευ_εμφ_ρ fwprintf

/* fwscanf — Μορφοποιημένη ευρεία είσοδος από stream. */
#define διάβασε_μορφοποιημένη_ευρεία_από_ροή fwscanf
#define ευ_διάβ_ρ fwscanf

/* swprintf — Μορφοποιεί δεδομένα σε wide-character buffer. */
#define μορφοποίησε_σε_ευρύ_buffer swprintf
#define ευ_μορφ_κ swprintf

/* swscanf — Διαβάζει μορφοποιημένα δεδομένα από wide string. */
#define διάβασε_μορφοποιημένη_από_ευρύ_buffer swscanf
#define ευ_διάβ_κ swscanf

/* vfwprintf — Έκδοση `fwprintf` που δέχεται `va_list`. */
#define μορφοποίησε_ευρεία_σε_ροή_va vfwprintf
#define ευ_λ_εμφ_ρ vfwprintf

/* vfwscanf — Έκδοση `fwscanf` που δέχεται `va_list`. */
#define διάβασε_ευρεία_από_ροή_va vfwscanf
#define ευ_λ_διάβ_ρ vfwscanf

/* vswprintf — Έκδοση `swprintf` που δέχεται `va_list`. */
#define μορφοποίησε_σε_ευρύ_buffer_va vswprintf
#define ευ_λ_μορφ_κ vswprintf

/* vswscanf — Έκδοση `swscanf` που δέχεται `va_list`. */
#define διάβασε_από_ευρύ_buffer_va vswscanf
#define ευ_λ_διάβ_κ vswscanf

/* vwprintf — Έκδοση `wprintf` που δέχεται `va_list`. */
#define εμφάνισε_ευρεία_va vwprintf
#define ευ_λ_εμφ vwprintf

/* vwscanf — Έκδοση `wscanf` που δέχεται `va_list`. */
#define διάβασε_ευρεία_va vwscanf
#define ευ_λ_διάβ vwscanf

/* wprintf — Γράφει μορφοποιημένη wide-character έξοδο. */
#define εμφάνισε_ευρεία wprintf
#define ευ_εμφ wprintf

/* wscanf — Διαβάζει μορφοποιημένη wide-character είσοδο. */
#define διάβασε_ευρεία wscanf
#define ευ_διάβ wscanf

/* fwide — Εξετάζει ή ορίζει τον προσανατολισμό byte/wide ενός stream. */
#define προσανατολισμός_ευρείας_ροής fwide
#define ευ_ροή fwide

/* getwc — Διαβάζει έναν wide character από stream. */
#define διάβασε_ευρύ_χαρακτήρα_ροής getwc
#define ευ_πάρεχ getwc

/* putwc — Γράφει έναν wide character σε stream. */
#define γράψε_ευρύ_χαρακτήρα_ροής putwc
#define ευ_βάλεχ putwc

/* ungetwc — Επιστρέφει έναν wide character στην είσοδο stream. */
#define επέστρεψε_ευρύ_χαρακτήρα_στη_ροή ungetwc
#define ευ_επανχ ungetwc

/* wcstof — Μετατρέπει wide string σε `float`. */
#define ευρύ_κείμενο_σε_float wcstof
#define ευ_κσε_α wcstof

/* wcstold — Μετατρέπει wide string σε `long double`. */
#define ευρύ_κείμενο_σε_μακρύ_double wcstold
#define ευ_κσε_ε wcstold

/* wcstoul — Μετατρέπει wide string σε `unsigned long`. */
#define ευρύ_κείμενο_σε_απρόσημο_μακρύ wcstoul
#define ευ_κσε_αμ wcstoul

/* wcstoull — Μετατρέπει wide string σε `unsigned long long`. */
#define ευρύ_κείμενο_σε_απρόσημο_πολύ_μακρύ wcstoull
#define ευ_κσε_αμμ wcstoull

/* wcsncat — Προσθέτει έως n wide characters στο τέλος wide string. */
#define πρόσθεσε_ευρύ_κείμενο_περιορισμένα wcsncat
#define ευ_έν_κν wcsncat

/* wcscoll — Συγκρίνει wide strings σύμφωνα με το ενεργό locale. */
#define σύγκρινε_ευρύ_κατά_locale wcscoll
#define ευ_τοπ_συγκ wcscoll

/* wcsxfrm — Μετασχηματίζει wide string για locale-aware σύγκριση. */
#define μετασχημάτισε_ευρύ_για_locale wcsxfrm
#define ευ_μετ_συγκ wcsxfrm

/* wcsspn — Μετρά αρχικό τμήμα που αποτελείται μόνο από χαρακτήρες ενός συνόλου. */
#define μήκος_αρχικού_συνόλου_ευρέος wcsspn
#define ευ_μήκ_προθ wcsspn

/* wcscspn — Μετρά αρχικό τμήμα χωρίς χαρακτήρες ενός συνόλου. */
#define μήκος_αρχικού_εκτός_συνόλου_ευρέος wcscspn
#define ευ_μήκ_εκτός wcscspn

/* wcspbrk — Βρίσκει τον πρώτο wide character που ανήκει σε δοσμένο σύνολο. */
#define βρες_οποιονδήποτε_ευρύ_χαρακτήρα wcspbrk
#define ευ_βρες_χσ wcspbrk

/* wmemcpy — Αντιγράφει wide-character στοιχεία μεταξύ μη επικαλυπτόμενων περιοχών. */
#define αντέγραψε_ευρεία_μνήμη wmemcpy
#define ευ_αντ_μν wmemcpy

/* wmemmove — Μετακινεί wide-character στοιχεία επιτρέποντας επικάλυψη. */
#define μετακίνησε_ευρεία_μνήμη wmemmove
#define ευ_μετ_μν wmemmove

/* wmemcmp — Συγκρίνει wide-character arrays. */
#define σύγκρινε_ευρεία_μνήμη wmemcmp
#define ευ_συγκ_μν wmemcmp

/* wmemchr — Βρίσκει wide character σε array δεδομένου μήκους. */
#define βρες_σε_ευρεία_μνήμη wmemchr
#define ευ_βρες_μν wmemchr

/* wmemset — Γεμίζει wide-character array με δεδομένη τιμή. */
#define γέμισε_ευρεία_μνήμη wmemset
#define ευ_γέμ_μν wmemset

/* wcsftime — Μορφοποιεί ημερολογιακό χρόνο σε wide string. */
#define μορφοποίησε_χρόνο_σε_ευρύ wcsftime
#define ευ_μορφ_χρ wcsftime

/* btowc — Μετατρέπει single-byte character σε wide character όταν είναι έγκυρο. */
#define byte_σε_ευρύ btowc
#define β_ευ btowc

/* wctob — Μετατρέπει wide character σε single-byte character όταν είναι δυνατό. */
#define ευρύ_σε_byte wctob
#define ευ_β wctob

/* mbsinit — Ελέγχει αν ένα `mbstate_t` είναι στην αρχική κατάσταση. */
#define είναι_αρχική_κατάσταση_πολυbyte mbsinit
#define πβ_αρχ mbsinit

/* mbrlen — Υπολογίζει το μήκος της επόμενης multibyte ακολουθίας με state. */
#define μήκος_επόμενου_πολυbyte mbrlen
#define μήκ_πβρ mbrlen

/* wcsnlen — Μετρά wide string έως καθορισμένο μέγιστο αριθμό χαρακτήρων. */
#define μήκος_ευρέος_κειμένου_περιορισμένο wcsnlen
#define ευ_μήκ_κν wcsnlen

/* MB_UTF8 — Δηλώνει ότι η multibyte κωδικοποίηση έχει ιδιότητες UTF-8 όταν ορίζεται. */
#define πολυbyte_είναι_utf8 MB_UTF8

/* MB_UTF16 — Δηλώνει ιδιότητες UTF-16 για multibyte encoding όταν ορίζεται. */
#define πολυbyte_είναι_utf16 MB_UTF16

/* MB_UTF32 — Δηλώνει ιδιότητες UTF-32 για multibyte encoding όταν ορίζεται. */
#define πολυbyte_είναι_utf32 MB_UTF32

/* WCHAR_UTF8 — Δηλώνει σχετική ιδιότητα UTF-8 για `wchar_t` όταν ορίζεται. */
#define ευρύς_είναι_utf8 WCHAR_UTF8

/* WCHAR_UTF16 — Δηλώνει ότι `wchar_t` αντιστοιχεί στην UTF-16 ιδιότητα όταν ορίζεται. */
#define ευρύς_είναι_utf16 WCHAR_UTF16

/* WCHAR_UTF32 — Δηλώνει ότι `wchar_t` αντιστοιχεί στην UTF-32 ιδιότητα όταν ορίζεται. */
#define ευρύς_είναι_utf32 WCHAR_UTF32

/* __STDC_VERSION_WCHAR_H__ — Feature-test macro για την έκδοση του `<wchar.h>`. */
#define έκδοση_wchar __STDC_VERSION_WCHAR_H__

#endif /* ELLINIKA_C_ELLINIKA_WCHAR_H */
