#ifndef ELLINIKA_C_ELLINIKA_FENV_H
#define ELLINIKA_C_ELLINIKA_FENV_H

/* Generated Ελληνικά-C aliases for <fenv.h>. */
#include <fenv.h>

/* FE_ALL_EXCEPT — Bit mask όλων των υποστηριζόμενων floating-point exceptions. */
#define όλες_οι_εξαιρέσεις_κινητής FE_ALL_EXCEPT
#define κδ_εξ_όλες FE_ALL_EXCEPT

/* FE_DFL_ENV — Macro pointer που αναπαριστά το προεπιλεγμένο floating-point environment. */
#define προεπιλεγμένο_περιβάλλον_κινητής FE_DFL_ENV
#define κδ_περ_προ FE_DFL_ENV

/* FE_DIVBYZERO — Μακροεντολή εξαίρεσης διαίρεσης με μηδέν κινητής υποδιαστολής. */
#define εξαίρεση_διαίρεσης_με_μηδέν FE_DIVBYZERO
#define κδ_διαίρ0 FE_DIVBYZERO

/* FE_DOWNWARD — Rounding mode προς αρνητικό άπειρο. */
#define στρογγύλευση_προς_τα_κάτω FE_DOWNWARD
#define κδ_στρ_κάτω FE_DOWNWARD

/* FE_INEXACT — Μακροεντολή εξαίρεσης μη ακριβούς αποτελέσματος κινητής υποδιαστολής. */
#define εξαίρεση_μη_ακριβούς FE_INEXACT
#define κδ_ανακρ FE_INEXACT

/* FE_INVALID — Μακροεντολή εξαίρεσης μη έγκυρης πράξης κινητής υποδιαστολής. */
#define εξαίρεση_μη_έγκυρης_πράξης FE_INVALID
#define κδ_άκυρ FE_INVALID

/* FE_OVERFLOW — Μακροεντολή εξαίρεσης υπερχείλισης κινητής υποδιαστολής. */
#define εξαίρεση_υπερχείλισης_κινητής FE_OVERFLOW
#define κδ_υπερχ FE_OVERFLOW

/* FE_TONEAREST — Rounding mode προς την πλησιέστερη αναπαραστάσιμη τιμή. */
#define στρογγύλευση_στο_πλησιέστερο FE_TONEAREST
#define κδ_στρ_πλησ FE_TONEAREST

/* FE_TOWARDZERO — Rounding mode προς το μηδέν. */
#define στρογγύλευση_προς_μηδέν FE_TOWARDZERO
#define κδ_στρ_μηδ FE_TOWARDZERO

/* FE_UNDERFLOW — Μακροεντολή εξαίρεσης υποχείλισης κινητής υποδιαστολής. */
#define εξαίρεση_υποχείλισης_κινητής FE_UNDERFLOW
#define κδ_υποχ FE_UNDERFLOW

/* FE_UPWARD — Rounding mode προς θετικό άπειρο. */
#define στρογγύλευση_προς_τα_πάνω FE_UPWARD
#define κδ_στρ_άνω FE_UPWARD

/* feclearexcept — Καθαρίζει τις επιλεγμένες ενδείξεις εξαιρέσεων κινητής υποδιαστολής. */
#define καθάρισε_εξαιρέσεις_κινητής feclearexcept
#define κδ_καθεξ feclearexcept

/* fegetenv — Αποθηκεύει ολόκληρο το floating-point environment. */
#define πάρε_περιβάλλον_κινητής fegetenv
#define κδ_περ fegetenv

/* fegetexceptflag — Αποθηκεύει την κατάσταση των επιλεγμένων ενδείξεων εξαιρέσεων κινητής υποδιαστολής. */
#define πάρε_σημαίες_εξαιρέσεων fegetexceptflag
#define κδ_σημ fegetexceptflag

/* fegetround — Επιστρέφει το τρέχον floating-point rounding direction. */
#define πάρε_στρογγυλοποίηση fegetround
#define κδ_στρ fegetround

/* feholdexcept — Αποθηκεύει το περιβάλλον κινητής υποδιαστολής, καθαρίζει τις ενδείξεις και επιχειρεί να απενεργοποιήσει τις παγίδες εξαιρέσεων. */
#define κράτησε_περιβάλλον_κινητής feholdexcept
#define κδ_φύλ feholdexcept

/* fenv_t — Τύπος που μπορεί να αποθηκεύσει floating-point environment. */
#define περιβάλλον_κινητής fenv_t
#define περ_κιν fenv_t

/* feraiseexcept — Προκαλεί τις επιλεγμένες εξαιρέσεις κινητής υποδιαστολής. */
#define σήκωσε_εξαιρέσεις_κινητής feraiseexcept
#define κδ_έγ feraiseexcept

/* fesetenv — Εγκαθιστά αποθηκευμένο floating-point environment. */
#define όρισε_περιβάλλον_κινητής fesetenv
#define κδ_θπερ fesetenv

/* fesetexceptflag — Επαναφέρει τις επιλεγμένες ενδείξεις εξαιρέσεων σε αποθηκευμένη κατάσταση. */
#define όρισε_σημαίες_εξαιρέσεων fesetexceptflag
#define κδ_θσημ fesetexceptflag

/* fesetround — Ορίζει τον τρόπο στρογγυλοποίησης των πράξεων κινητής υποδιαστολής. */
#define όρισε_στρογγυλοποίηση fesetround
#define κδ_θστρ fesetround

/* fetestexcept — Ελέγχει ποιες από τις επιλεγμένες ενδείξεις εξαιρέσεων κινητής υποδιαστολής είναι ενεργές. */
#define έλεγξε_εξαιρέσεις_κινητής fetestexcept
#define κδ_έλεξ fetestexcept

/* feupdateenv — Επαναφέρει αποθηκευμένο περιβάλλον κινητής υποδιαστολής και προκαλεί ξανά τις εκκρεμείς εξαιρέσεις. */
#define ενημέρωσε_περιβάλλον_κινητής feupdateenv
#define κδ_ενπερ feupdateenv

/* fexcept_t — Τύπος που αποθηκεύει την κατάσταση των ενδείξεων εξαιρέσεων κινητής υποδιαστολής. */
#define κατάσταση_εξαίρεσης_κινητής fexcept_t
#define εξ_κιν fexcept_t

/* femode_t — Τύπος αποθήκευσης των ρυθμίσεων κινητής υποδιαστολής χωρίς τις σημαίες εξαιρέσεων. */
#define τύπος_κατάστασης_λειτουργίας_κινητής femode_t
#define ρυθ_κιν femode_t

/* FE_DFL_MODE — Δείκτης στις προεπιλεγμένες ρυθμίσεις κινητής υποδιαστολής για τη fesetmode. */
#define προεπιλεγμένη_κατάσταση_λειτουργίας_κινητής FE_DFL_MODE
#define κδ_λειτ_προ FE_DFL_MODE

/* fegetmode — Αποθηκεύει τις ενεργές ρυθμίσεις κινητής υποδιαστολής σε χώρο που παρέχει ο καλών. */
#define πάρε_κατάσταση_λειτουργίας_κινητής fegetmode
#define κδ_τρ fegetmode

/* fesetmode — Επαναφέρει ρυθμίσεις κινητής υποδιαστολής χωρίς να αντικαθιστά τις σημαίες εξαιρέσεων. */
#define όρισε_κατάσταση_λειτουργίας_κινητής fesetmode
#define κδ_θτρ fesetmode

/* __STDC_VERSION_FENV_H__ — Δηλώνει την έκδοση της κεφαλίδας `<fenv.h>` που παρέχει η υλοποίηση. */
#define έκδοση_κεφαλίδας_περιβάλλοντος_κινητής_υποδιαστολής __STDC_VERSION_FENV_H__
#define έκδ_περ_κδ __STDC_VERSION_FENV_H__
#define έκδοση_προτύπου_fenv __STDC_VERSION_FENV_H__

/* FE_TONEARESTFROMZERO — Στρογγυλοποιεί στον πλησιέστερο αριθμό και, σε περίπτωση ισοπαλίας, μακριά από το μηδέν. */
#define στρογγύλευση_στο_πλησιέστερο_με_ισοπαλία_μακριά_από_το_μηδέν FE_TONEARESTFROMZERO
#define κδ_στρ_πλησ_έξ FE_TONEARESTFROMZERO
#define στρογγύλευση_στο_πλησιέστερο_μακριά_από_μηδέν_fenv FE_TONEARESTFROMZERO

/* fesetexcept — Θέτει συγκεκριμένες floating-point exception flags χωρίς να απαιτείται η ίδια συμπεριφορά με την πρόκληση της εξαίρεσης. */
#define όρισε_εξαιρέσεις_κινητής fesetexcept
#define κδ_θεξ fesetexcept

/* fetestexceptflag — Ελέγχει αποθηκευμένες floating-point exception flags για το ζητούμενο σύνολο εξαιρέσεων. */
#define έλεγξε_σημαίες_εξαιρέσεων fetestexceptflag
#define κδ_ελσημ fetestexceptflag

#endif /* ELLINIKA_C_ELLINIKA_FENV_H */
