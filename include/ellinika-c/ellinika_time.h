#ifndef ELLINIKA_C_ELLINIKA_TIME_H
#define ELLINIKA_C_ELLINIKA_TIME_H

/* Generated Ελληνικά-C aliases for <time.h>. */
#include <time.h>

/* asctime — Μετατρέπει τα πεδία ημερομηνίας και ώρας σε κείμενο αποθηκευμένο σε κοινόχρηστο χώρο. */
#define ημερομηνία_σε_στατικό_κείμενο asctime
#define ημ_κ asctime

/* clock — Επιστρέφει χρόνο επεξεργαστή που χρησιμοποιήθηκε από το πρόγραμμα. */
#define ρολόι_επεξεργαστή clock
#define ρολ_επ clock

/* clock_t — Τύπος τιμής που επιστρέφει `clock`. */
#define τύπος_ρολογιού clock_t
#define τυπ_ρολ clock_t

/* CLOCKS_PER_SEC — Συντελεστής μετατροπής τιμών `clock_t` σε δευτερόλεπτα. */
#define χτύποι_ανά_δευτερόλεπτο CLOCKS_PER_SEC
#define χτύπ_δευτ CLOCKS_PER_SEC

/* ctime — Μετατρέπει ημερολογιακό χρόνο σε κείμενο τοπικής ημερομηνίας και ώρας σε κοινόχρηστο χώρο. */
#define χρόνος_σε_στατικό_κείμενο ctime
#define χρ_κ ctime

/* difftime — Υπολογίζει σε δευτερόλεπτα τη διαφορά δύο χρονικών στιγμών. */
#define διαφορά_χρόνου difftime
#define διαφ_χρ difftime

/* gmtime — Μετατρέπει ημερολογιακό χρόνο σε πεδία ημερομηνίας/ώρας UTC. */
#define παγκόσμιος_χρόνος gmtime
#define παγ_χρ gmtime

/* localtime — Μετατρέπει ημερολογιακό χρόνο σε πεδία ημερομηνίας και ώρας της τοπικής ζώνης. */
#define τοπικός_χρόνος localtime
#define τοπ_χρ localtime

/* mktime — Μετατρέπει τα πεδία τοπικής ημερομηνίας και ώρας σε ημερολογιακό χρόνο. */
#define τοπική_ημερομηνία_σε_χρόνο mktime
#define κάνε_χρ mktime

/* strftime — Μορφοποιεί δομή ημερομηνίας/ώρας σε πίνακα χαρακτήρων. */
#define μορφοποίησε_χρόνο strftime
#define μορφ_χρ strftime

/* time — Λαμβάνει τον τρέχοντα ημερολογιακό χρόνο. */
#define χρόνος time
#define χρν time

/* time_t — Αριθμητικός/υλοποίηση-καθορισμένος τύπος ημερολογιακού χρόνου. */
#define τύπος_χρόνου time_t
#define τυπ_χρ time_t

/* TIME_UTC — Time base identifier για `timespec_get`. */
#define βάση_παγκόσμιου_συντονισμένου_χρόνου TIME_UTC
#define χρ_πσκ TIME_UTC
#define βάση_χρόνου_utc TIME_UTC

/* timespec — Δομή που αποθηκεύει δευτερόλεπτα και νανοδευτερόλεπτα. */
#define δομή_χρόνου_υψηλής_ανάλυσης timespec
#define χρ_νανο timespec

/* timespec_get — Συμπληρώνει δομή χρόνου με βάση το επιλεγμένο χρονικό σύστημα. */
#define πάρε_χρόνο_υψηλής_ανάλυσης timespec_get
#define πάρε_χρ timespec_get

/* timespec_getres — Λαμβάνει resolution μιας υποστηριζόμενης time base. */
#define ανάλυση_χρόνου timespec_getres
#define ανάλ_χρ timespec_getres

/* tm — Δομή με χωριστά πεδία για την ημερομηνία και την ώρα. */
#define ημερολογιακή_δομή tm
#define ημερ_δομ tm

/* gmtime_r — Μετατρέπει χρόνο epoch σε UTC γράφοντας το αποτέλεσμα σε buffer του καλούντος. */
#define παγκόσμιος_χρόνος_ασφαλής_επανεισόδου gmtime_r
#define παγ_χρρ gmtime_r

/* localtime_r — Μετατρέπει χρόνο epoch σε τοπική ημερολογιακή ώρα γράφοντας σε buffer του καλούντος. */
#define τοπικός_χρόνος_ασφαλής_επανεισόδου localtime_r
#define τοπ_χρρ localtime_r

/* timegm — Μετατρέπει `struct tm` που ερμηνεύεται ως UTC σε `time_t`. */
#define ημερομηνία_παγκόσμιου_συντονισμένου_χρόνου_σε_χρόνο timegm
#define παγ_ημχρ timegm
#define utc_ημερομηνία_σε_χρόνο timegm

/* TIME_MONOTONIC — Προαιρετική μονότονη βάση χρόνου όταν υποστηρίζεται από την υλοποίηση. */
#define βάση_χρόνου_μονότονη TIME_MONOTONIC
#define χρ_μον TIME_MONOTONIC

/* TIME_ACTIVE — Προαιρετική βάση ενεργού χρόνου όταν υποστηρίζεται από την υλοποίηση. */
#define βάση_χρόνου_ενεργή TIME_ACTIVE
#define χρ_εν TIME_ACTIVE

/* TIME_THREAD_ACTIVE — Προαιρετική βάση ενεργού χρόνου νήματος όταν υποστηρίζεται. */
#define βάση_χρόνου_ενεργού_νήματος TIME_THREAD_ACTIVE
#define χρ_εν_νημ TIME_THREAD_ACTIVE

/* __STDC_VERSION_TIME_H__ — Δηλώνει την έκδοση της κεφαλίδας `<time.h>` που παρέχει η υλοποίηση. */
#define έκδοση_κεφαλίδας_χρόνου __STDC_VERSION_TIME_H__
#define έκδ_χρ __STDC_VERSION_TIME_H__
#define έκδοση_time __STDC_VERSION_TIME_H__

#endif /* ELLINIKA_C_ELLINIKA_TIME_H */
