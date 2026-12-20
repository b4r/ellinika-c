#ifndef ELLINIKA_C_ELLINIKA_THREADS_H
#define ELLINIKA_C_ELLINIKA_THREADS_H

/* Generated Ελληνικά-C aliases for <threads.h>. */
#include <threads.h>

/* call_once — Εκτελεί initialization function ακριβώς μία φορά για συγκεκριμένη once flag. */
#define κάλεσε_μία_φορά call_once
#define κλ_άπαξ call_once

/* cnd_broadcast — Ξυπνά όλα τα threads που περιμένουν σε condition variable. */
#define σήμανε_όλους_στη_συνθήκη cnd_broadcast
#define σθ_όλα cnd_broadcast

/* cnd_destroy — Καταστρέφει condition variable. */
#define κατάστρεψε_συνθήκη cnd_destroy
#define σθ_τέλ cnd_destroy

/* cnd_init — Αρχικοποιεί condition variable. */
#define αρχικοποίησε_συνθήκη cnd_init
#define σθ_αρχ cnd_init

/* cnd_signal — Ξυπνά ένα thread που περιμένει σε condition variable. */
#define σήμανε_συνθήκη cnd_signal
#define σθ_σήμ cnd_signal

/* cnd_t — Τύπος μεταβλητής συνθήκης για συγχρονισμό νημάτων. */
#define τύπος_συνθήκης_νήματος cnd_t
#define συνθ_νημ cnd_t

/* cnd_timedwait — Αναμονή μεταβλητής συνθήκης με χρονικό όριο. */
#define περίμενε_συνθήκη_μέχρι cnd_timedwait
#define σθ_ανχ cnd_timedwait

/* cnd_wait — Απελευθερώνει mutex και περιμένει condition variable, έπειτα ξανακλειδώνει το mutex. */
#define περίμενε_συνθήκη cnd_wait
#define σθ_αν cnd_wait

/* mtx_destroy — Καταστρέφει ένα αρχικοποιημένο αντικείμενο αμοιβαίου αποκλεισμού. */
#define κατάστρεψε_κλείδωμα mtx_destroy
#define κλδ_τέλ mtx_destroy
#define κατάστρεψε_mutex mtx_destroy

/* mtx_init — Αρχικοποιεί ένα αντικείμενο αμοιβαίου αποκλεισμού. */
#define αρχικοποίησε_κλείδωμα mtx_init
#define κλδ_αρχ mtx_init
#define αρχικοποίησε_mutex mtx_init

/* mtx_lock — Αποκτά το κλείδωμα και περιμένει αν το κατέχει ήδη άλλο νήμα. */
#define κλείδωσε_αμοιβαία mtx_lock
#define κλδ_κλ mtx_lock
#define κλείδωσε_mutex mtx_lock

/* mtx_plain — Επιλέγει απλό κλείδωμα χωρίς αναδρομή ή χρονικό όριο. */
#define απλό_κλείδωμα mtx_plain
#define κλδ_απλ mtx_plain
#define απλό_mutex mtx_plain

/* mtx_recursive — Επιτρέπει στο ίδιο νήμα να αποκτήσει το ίδιο κλείδωμα περισσότερες από μία φορές. */
#define αναδρομικό_κλείδωμα mtx_recursive
#define κλδ_αναδ mtx_recursive
#define αναδρομικό_mutex mtx_recursive

/* mtx_t — Τύπος κλειδώματος αμοιβαίου αποκλεισμού. */
#define τύπος_αμοιβαίου_αποκλεισμού mtx_t
#define κλειδ_νημ mtx_t

/* mtx_timed — Επιτρέπει την αναμονή για κλείδωμα με χρονικό όριο. */
#define κλείδωμα_με_χρονικό_όριο mtx_timed
#define κλδ_όριο mtx_timed
#define χρονομετρημένο_mutex mtx_timed

/* mtx_timedlock — Περιμένει να αποκτήσει το κλείδωμα το αργότερο μέχρι την καθορισμένη χρονική στιγμή. */
#define κλείδωσε_αμοιβαία_μέχρι mtx_timedlock
#define κλδ_χρ mtx_timedlock
#define κλείδωσε_mutex_μέχρι mtx_timedlock

/* mtx_trylock — Προσπαθεί να αποκτήσει το κλείδωμα χωρίς αναμονή. */
#define δοκίμασε_κλείδωμα mtx_trylock
#define κλδ_δοκ mtx_trylock
#define δοκίμασε_mutex mtx_trylock

/* mtx_unlock — Απελευθερώνει κλείδωμα που κατέχει το τρέχον νήμα. */
#define ξεκλείδωσε_αμοιβαία mtx_unlock
#define κλδ_άφ mtx_unlock
#define ξεκλείδωσε_mutex mtx_unlock

/* once_flag — State type για one-time initialization. */
#define σημαία_μίας_φοράς once_flag
#define σημ_μια once_flag

/* ONCE_FLAG_INIT — Initializer για `once_flag`, για εκτέλεση αρχικοποίησης ακριβώς μία φορά. */
#define αρχικοποίηση_σημαίας_άπαξ ONCE_FLAG_INIT
#define άπαξ_αρχ ONCE_FLAG_INIT

/* thrd_busy — Κωδικός που δηλώνει ότι mutex/πόρος δεν ήταν άμεσα διαθέσιμος. */
#define απασχολημένος_πόρος_νήματος thrd_busy
#define νημ_απασ thrd_busy

/* thrd_create — Δημιουργεί νέο thread που εκτελεί συνάρτηση έναρξης. */
#define δημιούργησε_νήμα thrd_create
#define νήμ_νέο thrd_create

/* thrd_current — Επιστρέφει handle του τρέχοντος thread. */
#define τρέχον_νήμα thrd_current
#define νήμ_τρ thrd_current

/* thrd_detach — Αποσυνδέει thread ώστε οι πόροι του να ανακτηθούν χωρίς join. */
#define αποσύνδεσε_νήμα thrd_detach
#define νήμ_απ thrd_detach

/* thrd_equal — Ελέγχει αν δύο thread identifiers αναφέρονται στο ίδιο thread. */
#define ίδια_νήματα thrd_equal
#define νήμ_ίσα thrd_equal

/* thrd_error — Γενικός κωδικός σφάλματος της C thread library. */
#define σφάλμα_νήματος thrd_error
#define νημ_σφ thrd_error

/* thrd_exit — Τερματίζει το τρέχον thread με result code. */
#define έξοδος_νήματος thrd_exit
#define νήμ_έξ thrd_exit

/* thrd_join — Περιμένει thread να τερματίσει και προαιρετικά παραλαμβάνει result code. */
#define περίμενε_νήμα thrd_join
#define νήμ_έν thrd_join

/* thrd_nomem — Κωδικός αποτυχίας όταν μια λειτουργία νημάτων δεν μπορεί να εξασφαλίσει απαιτούμενη μνήμη. */
#define ανεπαρκής_μνήμη_νήματος thrd_nomem
#define νημ_χωρμ thrd_nomem

/* thrd_sleep — Αναστέλλει το τρέχον thread για χρονικό διάστημα. */
#define ύπνος_νήματος thrd_sleep
#define νήμ_ύπ thrd_sleep

/* thrd_success — Κωδικός επιτυχίας για λειτουργίες της C thread library. */
#define επιτυχία_νήματος thrd_success
#define νημ_επιτ thrd_success

/* thrd_t — Handle/type που αναπαριστά C thread. */
#define τύπος_νήματος thrd_t
#define τυπ_νημ thrd_t

/* thrd_timedout — Κωδικός που δηλώνει ότι έληξε ένα χρονικό όριο αναμονής. */
#define λήξη_χρόνου_νήματος thrd_timedout
#define νημ_λήξη thrd_timedout

/* thrd_yield — Υποδεικνύει στον scheduler ότι το thread μπορεί να παραχωρήσει execution. */
#define παραχώρησε_νήμα thrd_yield
#define νήμ_παρ thrd_yield

/* tss_create — Δημιουργεί thread-specific storage key. */
#define δημιούργησε_τοπικό_κλειδί_νήματος tss_create
#define τν_νέο tss_create

/* tss_delete — Διαγράφει thread-specific storage key. */
#define διέγραψε_τοπικό_κλειδί_νήματος tss_delete
#define τν_διαγ tss_delete

/* TSS_DTOR_ITERATIONS — Ελάχιστο όριο επαναλήψεων destructor για thread-specific storage κατά τον τερματισμό νήματος. */
#define επαναλήψεις_καταστροφέα_τοπικού_νήματος TSS_DTOR_ITERATIONS
#define τν_επαναλ TSS_DTOR_ITERATIONS

/* tss_get — Παίρνει την τιμή του key για το τρέχον thread. */
#define πάρε_τοπική_τιμή_νήματος tss_get
#define τν_πάρε tss_get

/* tss_set — Ορίζει την τιμή του key για το τρέχον thread. */
#define όρισε_τοπική_τιμή_νήματος tss_set
#define τν_θέσε tss_set

/* tss_t — Τύπος κλειδιού αποθήκευσης ανά νήμα. */
#define τύπος_τοπικής_αποθήκευσης_νήματος tss_t
#define κλειδι_νημ tss_t

/* thrd_start_t — Τύπος δείκτη στη συνάρτηση από την οποία αρχίζει η εκτέλεση του νήματος. */
#define τύπος_έναρξης_νήματος thrd_start_t
#define αρχ_νημ thrd_start_t

/* tss_dtor_t — Τύπος δείκτη σε συνάρτηση καταστροφής δεδομένων που ανήκουν σε συγκεκριμένο νήμα. */
#define τύπος_καταστροφέα_τοπικού_νήματος tss_dtor_t
#define τελ_νημ tss_dtor_t

#endif /* ELLINIKA_C_ELLINIKA_THREADS_H */
