#ifndef ELLINIKA_C_ELLINIKA_MATH_H
#define ELLINIKA_C_ELLINIKA_MATH_H

/* Generated Ελληνικά-C aliases for <math.h>. */
#include <math.h>

/* acos — Υπολογίζει arccos σε ακτίνια. */
#define αντίστροφο_συνημίτονο acos
#define τοξσυν acos

/* acosh — Υπολογίζει inverse hyperbolic cosine. */
#define αντίστροφο_υπερβολικό_συνημίτονο acosh
#define ανυπσυν acosh

/* asin — Υπολογίζει arcsin σε ακτίνια. */
#define αντίστροφο_ημίτονο asin
#define τοξημ asin

/* asinh — Υπολογίζει inverse hyperbolic sine. */
#define αντίστροφο_υπερβολικό_ημίτονο asinh
#define ανυπημ asinh

/* atan — Υπολογίζει arctan σε ακτίνια. */
#define αντίστροφη_εφαπτομένη atan
#define τοξεφ atan

/* atan2 — Υπολογίζει γωνία από y και x, λαμβάνοντας υπόψη το τεταρτημόριο. */
#define γωνία_δύο_συντεταγμένων atan2
#define τοξεφ2 atan2

/* atanh — Υπολογίζει inverse hyperbolic tangent. */
#define αντίστροφη_υπερβολική_εφαπτομένη atanh
#define ανυπεφ atanh

/* cbrt — Υπολογίζει κυβική ρίζα. */
#define κυβική_ρίζα cbrt
#define κυβρίζα cbrt

/* ceil — Στρογγυλοποιεί προς θετικό άπειρο ως `double`. */
#define ακέραιο_πάνω ceil
#define άνω_ακ ceil

/* copysign — Συνθέτει μέτρο της πρώτης τιμής με πρόσημο της δεύτερης. */
#define αντέγραψε_πρόσημο copysign
#define αντ_πρ copysign

/* cos — Υπολογίζει συνημίτονο γωνίας σε ακτίνια. */
#define συνημίτονο cos
#define συν cos

/* cosh — Υπολογίζει υπερβολικό συνημίτονο. */
#define υπερβολικό_συνημίτονο cosh
#define υπσυν cosh

/* double_t — Τύπος υπολογισμού του `<math.h>` τουλάχιστον τόσο ευρύς όσο `double`. */
#define αποδοτικός_διπλός double_t

/* erf — Υπολογίζει την error function. */
#define συνάρτηση_σφάλματος erf
#define σφ erf

/* erfc — Υπολογίζει τη συμπληρωματική error function. */
#define συμπληρωματική_συνάρτηση_σφάλματος erfc
#define σφ_συμπ erfc

/* exp — Υπολογίζει την εκθετική συνάρτηση βάσης e. */
#define εκθετική exp
#define εκθ exp

/* exp2 — Υπολογίζει 2 υψωμένο στην δοθείσα δύναμη. */
#define εκθετική_βάσης_2 exp2
#define εκθ2 exp2

/* expm1 — Υπολογίζει exp(x)-1 με καλή ακρίβεια κοντά στο μηδέν. */
#define εκθετική_μείον_ένα expm1
#define εκθ_μ1 expm1

/* fabs — Επιστρέφει την απόλυτη τιμή `double`. */
#define απόλυτο_πραγματικού fabs
#define απολ_π fabs

/* fdim — Επιστρέφει max(x-y, 0) με floating semantics. */
#define θετική_διαφορά fdim
#define θετ_διαφ fdim

/* float_t — Τύπος υπολογισμού του `<math.h>` τουλάχιστον τόσο ευρύς όσο `float`. */
#define αποδοτικός_πραγματικός float_t

/* floor — Στρογγυλοποιεί προς αρνητικό άπειρο ως `double`. */
#define ακέραιο_κάτω floor
#define κάτω_ακ floor

/* fma — Υπολογίζει x*y+z με μία τελική στρογγυλοποίηση όπου υποστηρίζεται. */
#define πολλαπλασίασε_και_πρόσθεσε fma
#define πολπρ fma

/* fmax — Επιστρέφει το μεγαλύτερο από δύο floating values με καθορισμένη συμπεριφορά για NaN. */
#define μέγιστο_πραγματικών fmax
#define μεγ_π fmax

/* fmin — Επιστρέφει το μικρότερο από δύο floating values με καθορισμένη συμπεριφορά για NaN. */
#define ελάχιστο_πραγματικών fmin
#define ελαχ_π fmin

/* fmod — Υπολογίζει floating-point remainder με quotient truncated toward zero. */
#define υπόλοιπο_πραγματικών fmod
#define υπολ_π fmod

/* FP_INFINITE — Κωδικός κατάταξης infinity. */
#define κατηγορία_απείρου FP_INFINITE

/* FP_NAN — Κωδικός κατάταξης NaN. */
#define κατηγορία_nan FP_NAN

/* FP_NORMAL — Κωδικός κατάταξης normal floating value. */
#define κατηγορία_κανονικού FP_NORMAL

/* FP_SUBNORMAL — Κωδικός κατάταξης subnormal floating value. */
#define κατηγορία_υποκανονικού FP_SUBNORMAL

/* FP_ZERO — Κωδικός κατάταξης floating zero. */
#define κατηγορία_μηδενός FP_ZERO

/* fpclassify — Κατατάσσει floating τιμή σε normal, subnormal, zero, infinite ή NaN. */
#define κατάταξε_κινητής fpclassify
#define τάξη_π fpclassify

/* frexp — Διασπά floating value σε normalized fraction και ακέραιο exponent. */
#define διάσπασε_δυαδικό_εκθέτη frexp
#define διάσπ_εκθ frexp

/* HUGE_VAL — Macro τιμή overflow για `double` math αποτελέσματα. */
#define τεράστια_τιμή_διπλού HUGE_VAL

/* HUGE_VALF — Macro τιμή overflow για `float` math αποτελέσματα. */
#define τεράστια_τιμή_πραγματικού HUGE_VALF

/* HUGE_VALL — Macro τιμή overflow για `long double` math αποτελέσματα. */
#define τεράστια_τιμή_μακρού_διπλού HUGE_VALL

/* hypot — Υπολογίζει sqrt(x²+y²) με καλύτερη αριθμητική συμπεριφορά. */
#define υποτείνουσα hypot
#define υποτ hypot

/* ilogb — Εξάγει τον εκθέτη μιας floating τιμής ως ακέραιο. */
#define ακέραιος_εκθέτης ilogb
#define ακ_εκθ ilogb

/* INFINITY — Floating macro για θετικό άπειρο όταν υποστηρίζεται. */
#define θετικό_άπειρο INFINITY

/* isfinite — Ελέγχει αν floating value είναι πεπερασμένη. */
#define είναι_πεπερασμένος isfinite
#define πεπερ isfinite

/* isgreater — Συγκρίνει δύο floating τιμές χωρίς να εγείρει invalid για NaN όπως μπορεί να κάνει απλή σύγκριση. */
#define είναι_μεγαλύτερος_κινητής isgreater
#define είν_μεγ isgreater

/* isgreaterequal — Ελέγχει floating greater-or-equal με unordered-aware semantics. */
#define είναι_μεγαλύτερος_ή_ίσος_κινητής isgreaterequal
#define είν_μεγίσ isgreaterequal

/* isinf — Ελέγχει αν floating value είναι άπειρη. */
#define είναι_άπειρος isinf
#define είν_απ isinf

/* isless — Ελέγχει floating less-than με unordered-aware semantics. */
#define είναι_μικρότερος_κινητής isless
#define είν_μικρ isless

/* islessequal — Ελέγχει floating less-or-equal με unordered-aware semantics. */
#define είναι_μικρότερος_ή_ίσος_κινητής islessequal
#define είν_μικρίσ islessequal

/* islessgreater — Ελέγχει αν οι δύο floating τιμές είναι διατεταγμένες και άνισες. */
#define είναι_άνισος_διατεταγμένος_κινητής islessgreater
#define είν_άνισ islessgreater

/* isnan — Ελέγχει αν floating value είναι NaN. */
#define δεν_είναι_αριθμός isnan
#define είν_μηαρ isnan

/* isnormal — Ελέγχει αν floating τιμή ανήκει στην κανονική (normal) κατηγορία. */
#define είναι_κανονικός_κινητής isnormal
#define είν_καν isnormal

/* isunordered — Ελέγχει αν τουλάχιστον μία από δύο floating τιμές είναι NaN. */
#define είναι_μη_διατεταγμένα_κινητής isunordered
#define αδιάτ isunordered

/* ldexp — Πολλαπλασιάζει τιμή με δύναμη του 2. */
#define σύνθεσε_με_δυαδικό_εκθέτη ldexp
#define σύνθ_εκθ ldexp

/* lgamma — Υπολογίζει φυσικό λογάριθμο της απόλυτης τιμής της Γάμμα. */
#define λογάριθμος_γάμμα lgamma
#define λογγ lgamma

/* log — Υπολογίζει φυσικό λογάριθμο. */
#define λογάριθμος log
#define λογ log

/* log10 — Υπολογίζει λογάριθμο βάσης 10. */
#define δεκαδικός_λογάριθμος log10
#define λογ10 log10

/* log1p — Υπολογίζει log(1+x) με καλή ακρίβεια κοντά στο μηδέν. */
#define λογάριθμος_ένα_συν log1p
#define λογ1σ log1p

/* log2 — Υπολογίζει λογάριθμο βάσης 2. */
#define δυαδικός_λογάριθμος log2
#define λογ2 log2

/* logb — Εξάγει τον εκθέτη μιας floating τιμής ως floating value. */
#define εκθέτης_κινητής logb
#define λογβ logb

/* modf — Διασπά floating value σε ακέραιο και κλασματικό μέρος. */
#define διάσπασε_κλασματικό_μέρος modf
#define διάσπ_π modf

/* nan — Δημιουργεί quiet NaN από implementation-defined payload string. */
#define δημιούργησε_nan nan
#define μηαρ nan

/* NAN — Quiet NaN macro τύπου `float` όταν υποστηρίζεται. */
#define μη_αριθμός NAN

/* nearbyint — Στρογγυλοποιεί σύμφωνα με το τρέχον rounding mode χωρίς να εγείρει inexact όπως `rint`. */
#define κοντινός_ακέραιος nearbyint
#define κοντ_ακ nearbyint

/* nextafter — Επιστρέφει την επόμενη αναπαραστάσιμη floating τιμή προς έναν στόχο. */
#define επόμενος_αναπαραστάσιμος nextafter
#define επ_μετά nextafter

/* nextdown — Επιστρέφει την αμέσως μικρότερη αναπαραστάσιμη floating τιμή. */
#define επόμενο_κάτω nextdown
#define επ_κάτω nextdown

/* nexttoward — Επιστρέφει την επόμενη αναπαραστάσιμη τιμή προς long-double προορισμό. */
#define επόμενο_προς_εκτεταμένο nexttoward
#define επ_προς nexttoward

/* nextup — Επιστρέφει την αμέσως μεγαλύτερη αναπαραστάσιμη floating τιμή. */
#define επόμενο_πάνω nextup
#define επ_άνω nextup

/* pow — Υπολογίζει ύψωση `double` σε δύναμη. */
#define δύναμη pow
#define δύν pow

/* remainder — Υπολογίζει IEC 60559-style remainder. */
#define συμμετρικό_υπόλοιπο remainder
#define συμ_υπολ remainder

/* remquo — Υπολογίζει signed remainder και επιστρέφει χαμηλά bits του πηλίκου μέσω δείκτη. */
#define υπόλοιπο_και_πηλίκο remquo
#define υπολ_πηλ remquo

/* rint — Στρογγυλοποιεί σύμφωνα με το τρέχον floating-point rounding mode. */
#define στρογγύλεψε_κατά_περιβάλλον rint
#define στρ_περ rint

/* round — Στρογγυλοποιεί στον κοντινότερο ακέραιο με τα μισά μακριά από το μηδέν. */
#define στρογγύλεψε round
#define στρογ round

/* scalbn — Πολλαπλασιάζει με δύναμη του `FLT_RADIX`. */
#define κλίμακα_κατά_βάση scalbn
#define κλίμ_ν scalbn

/* signbit — Ελέγχει το sign bit floating value, ακόμη και για -0 και NaN. */
#define έχει_αρνητικό_πρόσημο signbit
#define δυφ_πρ signbit

/* sin — Υπολογίζει ημίτονο γωνίας σε ακτίνια. */
#define ημίτονο sin
#define ημ sin

/* sinh — Υπολογίζει υπερβολικό ημίτονο. */
#define υπερβολικό_ημίτονο sinh
#define υπημ sinh

/* sqrt — Υπολογίζει τετραγωνική ρίζα `double`. */
#define ρίζα sqrt

/* tan — Υπολογίζει εφαπτομένη γωνίας σε ακτίνια. */
#define εφαπτομένη tan
#define εφ tan

/* tanh — Υπολογίζει υπερβολική εφαπτομένη. */
#define υπερβολική_εφαπτομένη tanh
#define υπεφ tanh

/* tgamma — Υπολογίζει τη συνάρτηση Γάμμα. */
#define συνάρτηση_γάμμα tgamma
#define γάμμα tgamma

/* trunc — Στρογγυλοποιεί προς το μηδέν ως floating value. */
#define αποκοπή_προς_μηδέν trunc
#define αποκ trunc

/* math_errhandling — Δηλώνει πώς αναφέρονται σφάλματα από μαθηματικές συναρτήσεις. */
#define τρόπος_σφαλμάτων_μαθηματικών math_errhandling

/* MATH_ERRNO — Flag ότι μαθηματικά σφάλματα μπορούν να αναφέρονται μέσω `errno`. */
#define σφάλματα_μαθηματικών_μέσω_errno MATH_ERRNO

/* MATH_ERREXCEPT — Flag ότι μαθηματικά σφάλματα μπορούν να αναφέρονται μέσω floating-point exceptions. */
#define σφάλματα_μαθηματικών_μέσω_εξαιρέσεων MATH_ERREXCEPT

/* __STDC_VERSION_MATH_H__ — Feature-test macro για την έκδοση του `<math.h>`. */
#define έκδοση_math __STDC_VERSION_MATH_H__

/* lround — Στρογγυλεύει στον πλησιέστερο `long`, μακριά από το μηδέν στα μισά. */
#define στρογγύλεψε_σε_μακρύ lround
#define μ_στρογ lround

/* llround — Στρογγυλεύει στον πλησιέστερο `long long`, μακριά από το μηδέν στα μισά. */
#define στρογγύλεψε_σε_πολύ_μακρύ llround
#define μμ_στρογ llround

/* lrint — Στρογγυλεύει σε `long` σύμφωνα με το τρέχον rounding mode. */
#define στρογγύλεψε_κατά_περιβάλλον_σε_μακρύ lrint
#define μ_στρ_περ lrint

/* llrint — Στρογγυλεύει σε `long long` σύμφωνα με το τρέχον rounding mode. */
#define στρογγύλεψε_κατά_περιβάλλον_σε_πολύ_μακρύ llrint
#define μμ_στρ_περ llrint

/* scalbln — Πολλαπλασιάζει αποτελεσματικά με δύναμη της `FLT_RADIX`, με long exponent. */
#define κλίμακα_κατά_βάση_με_μακρύ_εκθέτη scalbln
#define κλίμ_μν scalbln

/* acosf — Παραλλαγή της `acos` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφο_συνημίτονο_απλής_ακρίβειας acosf
#define τοξσυν_α acosf

/* acosl — Παραλλαγή της `acos` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφο_συνημίτονο_εκτεταμένης_ακρίβειας acosl
#define τοξσυν_ε acosl

/* acoshf — Παραλλαγή της `acosh` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφο_υπερβολικό_συνημίτονο_απλής_ακρίβειας acoshf
#define ανυπσυν_α acoshf

/* acoshl — Παραλλαγή της `acosh` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφο_υπερβολικό_συνημίτονο_εκτεταμένης_ακρίβειας acoshl
#define ανυπσυν_ε acoshl

/* asinf — Παραλλαγή της `asin` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφο_ημίτονο_απλής_ακρίβειας asinf
#define τοξημ_α asinf

/* asinl — Παραλλαγή της `asin` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφο_ημίτονο_εκτεταμένης_ακρίβειας asinl
#define τοξημ_ε asinl

/* asinhf — Παραλλαγή της `asinh` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφο_υπερβολικό_ημίτονο_απλής_ακρίβειας asinhf
#define ανυπημ_α asinhf

/* asinhl — Παραλλαγή της `asinh` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφο_υπερβολικό_ημίτονο_εκτεταμένης_ακρίβειας asinhl
#define ανυπημ_ε asinhl

/* atanf — Παραλλαγή της `atan` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφη_εφαπτομένη_απλής_ακρίβειας atanf
#define τοξεφ_α atanf

/* atanl — Παραλλαγή της `atan` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφη_εφαπτομένη_εκτεταμένης_ακρίβειας atanl
#define τοξεφ_ε atanl

/* atan2f — Παραλλαγή της `atan2` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define γωνία_δύο_συντεταγμένων_απλής_ακρίβειας atan2f
#define τοξεφ2_α atan2f

/* atan2l — Παραλλαγή της `atan2` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define γωνία_δύο_συντεταγμένων_εκτεταμένης_ακρίβειας atan2l
#define τοξεφ2_ε atan2l

/* atanhf — Παραλλαγή της `atanh` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφη_υπερβολική_εφαπτομένη_απλής_ακρίβειας atanhf
#define ανυπεφ_α atanhf

/* atanhl — Παραλλαγή της `atanh` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντίστροφη_υπερβολική_εφαπτομένη_εκτεταμένης_ακρίβειας atanhl
#define ανυπεφ_ε atanhl

/* cbrtf — Παραλλαγή της `cbrt` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define κυβική_ρίζα_απλής_ακρίβειας cbrtf
#define κυβρίζα_α cbrtf

/* cbrtl — Παραλλαγή της `cbrt` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define κυβική_ρίζα_εκτεταμένης_ακρίβειας cbrtl
#define κυβρίζα_ε cbrtl

/* ceilf — Παραλλαγή της `ceil` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ακέραιο_πάνω_απλής_ακρίβειας ceilf
#define άνω_ακ_α ceilf

/* ceill — Παραλλαγή της `ceil` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ακέραιο_πάνω_εκτεταμένης_ακρίβειας ceill
#define άνω_ακ_ε ceill

/* copysignf — Παραλλαγή της `copysign` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντέγραψε_πρόσημο_απλής_ακρίβειας copysignf
#define αντ_πρ_α copysignf

/* copysignl — Παραλλαγή της `copysign` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αντέγραψε_πρόσημο_εκτεταμένης_ακρίβειας copysignl
#define αντ_πρ_ε copysignl

/* cosf — Παραλλαγή της `cos` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συνημίτονο_απλής_ακρίβειας cosf
#define συν_α cosf

/* cosl — Παραλλαγή της `cos` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συνημίτονο_εκτεταμένης_ακρίβειας cosl
#define συν_ε cosl

/* coshf — Παραλλαγή της `cosh` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπερβολικό_συνημίτονο_απλής_ακρίβειας coshf
#define υπσυν_α coshf

/* coshl — Παραλλαγή της `cosh` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπερβολικό_συνημίτονο_εκτεταμένης_ακρίβειας coshl
#define υπσυν_ε coshl

/* erff — Παραλλαγή της `erf` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συνάρτηση_σφάλματος_απλής_ακρίβειας erff
#define σφ_α erff

/* erfl — Παραλλαγή της `erf` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συνάρτηση_σφάλματος_εκτεταμένης_ακρίβειας erfl
#define σφ_ε erfl

/* erfcf — Παραλλαγή της `erfc` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συμπληρωματική_συνάρτηση_σφάλματος_απλής_ακρίβειας erfcf
#define σφ_συμπ_α erfcf

/* erfcl — Παραλλαγή της `erfc` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συμπληρωματική_συνάρτηση_σφάλματος_εκτεταμένης_ακρίβειας erfcl
#define σφ_συμπ_ε erfcl

/* expf — Παραλλαγή της `exp` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εκθετική_απλής_ακρίβειας expf
#define εκθ_α expf

/* expl — Παραλλαγή της `exp` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εκθετική_εκτεταμένης_ακρίβειας expl
#define εκθ_ε expl

/* exp2f — Παραλλαγή της `exp2` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εκθετική_βάσης_2_απλής_ακρίβειας exp2f
#define εκθ2_α exp2f

/* exp2l — Παραλλαγή της `exp2` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εκθετική_βάσης_2_εκτεταμένης_ακρίβειας exp2l
#define εκθ2_ε exp2l

/* expm1f — Παραλλαγή της `expm1` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εκθετική_μείον_ένα_απλής_ακρίβειας expm1f
#define εκθ_μ1_α expm1f

/* expm1l — Παραλλαγή της `expm1` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εκθετική_μείον_ένα_εκτεταμένης_ακρίβειας expm1l
#define εκθ_μ1_ε expm1l

/* fabsf — Παραλλαγή της `fabs` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define απόλυτο_πραγματικού_απλής_ακρίβειας fabsf
#define απολ_π_α fabsf

/* fabsl — Παραλλαγή της `fabs` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define απόλυτο_πραγματικού_εκτεταμένης_ακρίβειας fabsl
#define απολ_π_ε fabsl

/* fdimf — Παραλλαγή της `fdim` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define θετική_διαφορά_απλής_ακρίβειας fdimf
#define θετ_διαφ_α fdimf

/* fdiml — Παραλλαγή της `fdim` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define θετική_διαφορά_εκτεταμένης_ακρίβειας fdiml
#define θετ_διαφ_ε fdiml

/* floorf — Παραλλαγή της `floor` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ακέραιο_κάτω_απλής_ακρίβειας floorf
#define κάτω_ακ_α floorf

/* floorl — Παραλλαγή της `floor` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ακέραιο_κάτω_εκτεταμένης_ακρίβειας floorl
#define κάτω_ακ_ε floorl

/* fmaf — Παραλλαγή της `fma` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define πολλαπλασίασε_και_πρόσθεσε_απλής_ακρίβειας fmaf
#define πολπρ_α fmaf

/* fmal — Παραλλαγή της `fma` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define πολλαπλασίασε_και_πρόσθεσε_εκτεταμένης_ακρίβειας fmal
#define πολπρ_ε fmal

/* fmaxf — Παραλλαγή της `fmax` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define μέγιστο_πραγματικών_απλής_ακρίβειας fmaxf
#define μεγ_π_α fmaxf

/* fmaxl — Παραλλαγή της `fmax` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define μέγιστο_πραγματικών_εκτεταμένης_ακρίβειας fmaxl
#define μεγ_π_ε fmaxl

/* fminf — Παραλλαγή της `fmin` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ελάχιστο_πραγματικών_απλής_ακρίβειας fminf
#define ελαχ_π_α fminf

/* fminl — Παραλλαγή της `fmin` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ελάχιστο_πραγματικών_εκτεταμένης_ακρίβειας fminl
#define ελαχ_π_ε fminl

/* fmodf — Παραλλαγή της `fmod` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπόλοιπο_πραγματικών_απλής_ακρίβειας fmodf
#define υπολ_π_α fmodf

/* fmodl — Παραλλαγή της `fmod` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπόλοιπο_πραγματικών_εκτεταμένης_ακρίβειας fmodl
#define υπολ_π_ε fmodl

/* frexpf — Παραλλαγή της `frexp` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define διάσπασε_δυαδικό_εκθέτη_απλής_ακρίβειας frexpf
#define διάσπ_εκθ_α frexpf

/* frexpl — Παραλλαγή της `frexp` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define διάσπασε_δυαδικό_εκθέτη_εκτεταμένης_ακρίβειας frexpl
#define διάσπ_εκθ_ε frexpl

/* hypotf — Παραλλαγή της `hypot` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υποτείνουσα_απλής_ακρίβειας hypotf
#define υποτ_α hypotf

/* hypotl — Παραλλαγή της `hypot` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υποτείνουσα_εκτεταμένης_ακρίβειας hypotl
#define υποτ_ε hypotl

/* ilogbf — Παραλλαγή της `ilogb` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ακέραιος_εκθέτης_απλής_ακρίβειας ilogbf
#define ακ_εκθ_α ilogbf

/* ilogbl — Παραλλαγή της `ilogb` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ακέραιος_εκθέτης_εκτεταμένης_ακρίβειας ilogbl
#define ακ_εκθ_ε ilogbl

/* ldexpf — Παραλλαγή της `ldexp` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define σύνθεσε_με_δυαδικό_εκθέτη_απλής_ακρίβειας ldexpf
#define σύνθ_εκθ_α ldexpf

/* ldexpl — Παραλλαγή της `ldexp` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define σύνθεσε_με_δυαδικό_εκθέτη_εκτεταμένης_ακρίβειας ldexpl
#define σύνθ_εκθ_ε ldexpl

/* lgammaf — Παραλλαγή της `lgamma` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define λογάριθμος_γάμμα_απλής_ακρίβειας lgammaf
#define λογγ_α lgammaf

/* lgammal — Παραλλαγή της `lgamma` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define λογάριθμος_γάμμα_εκτεταμένης_ακρίβειας lgammal
#define λογγ_ε lgammal

/* logf — Παραλλαγή της `log` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define λογάριθμος_απλής_ακρίβειας logf
#define λογ_α logf

/* logl — Παραλλαγή της `log` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define λογάριθμος_εκτεταμένης_ακρίβειας logl
#define λογ_ε logl

/* log10f — Παραλλαγή της `log10` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define δεκαδικός_λογάριθμος_απλής_ακρίβειας log10f
#define λογ10_α log10f

/* log10l — Παραλλαγή της `log10` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define δεκαδικός_λογάριθμος_εκτεταμένης_ακρίβειας log10l
#define λογ10_ε log10l

/* log1pf — Παραλλαγή της `log1p` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define λογάριθμος_ένα_συν_απλής_ακρίβειας log1pf
#define λογ1σ_α log1pf

/* log1pl — Παραλλαγή της `log1p` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define λογάριθμος_ένα_συν_εκτεταμένης_ακρίβειας log1pl
#define λογ1σ_ε log1pl

/* log2f — Παραλλαγή της `log2` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define δυαδικός_λογάριθμος_απλής_ακρίβειας log2f
#define λογ2_α log2f

/* log2l — Παραλλαγή της `log2` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define δυαδικός_λογάριθμος_εκτεταμένης_ακρίβειας log2l
#define λογ2_ε log2l

/* logbf — Παραλλαγή της `logb` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εκθέτης_κινητής_απλής_ακρίβειας logbf
#define λογβ_α logbf

/* logbl — Παραλλαγή της `logb` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εκθέτης_κινητής_εκτεταμένης_ακρίβειας logbl
#define λογβ_ε logbl

/* modff — Παραλλαγή της `modf` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define διάσπασε_κλασματικό_μέρος_απλής_ακρίβειας modff
#define διάσπ_π_α modff

/* modfl — Παραλλαγή της `modf` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define διάσπασε_κλασματικό_μέρος_εκτεταμένης_ακρίβειας modfl
#define διάσπ_π_ε modfl

/* nanf — Παραλλαγή της `nan` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define δημιούργησε_nan_απλής_ακρίβειας nanf
#define μηαρ_α nanf

/* nanl — Παραλλαγή της `nan` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define δημιούργησε_nan_εκτεταμένης_ακρίβειας nanl
#define μηαρ_ε nanl

/* nearbyintf — Παραλλαγή της `nearbyint` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define κοντινός_ακέραιος_απλής_ακρίβειας nearbyintf
#define κοντ_ακ_α nearbyintf

/* nearbyintl — Παραλλαγή της `nearbyint` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define κοντινός_ακέραιος_εκτεταμένης_ακρίβειας nearbyintl
#define κοντ_ακ_ε nearbyintl

/* nextafterf — Παραλλαγή της `nextafter` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define επόμενος_αναπαραστάσιμος_απλής_ακρίβειας nextafterf
#define επ_μετά_α nextafterf

/* nextafterl — Παραλλαγή της `nextafter` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define επόμενος_αναπαραστάσιμος_εκτεταμένης_ακρίβειας nextafterl
#define επ_μετά_ε nextafterl

/* nexttowardf — Παραλλαγή της `nexttoward` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define επόμενο_προς_εκτεταμένο_απλής_ακρίβειας nexttowardf
#define επ_προς_α nexttowardf

/* nexttowardl — Παραλλαγή της `nexttoward` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define επόμενο_προς_εκτεταμένο_εκτεταμένης_ακρίβειας nexttowardl
#define επ_προς_ε nexttowardl

/* nextupf — Παραλλαγή της `nextup` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define επόμενο_πάνω_απλής_ακρίβειας nextupf
#define επ_άνω_α nextupf

/* nextupl — Παραλλαγή της `nextup` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define επόμενο_πάνω_εκτεταμένης_ακρίβειας nextupl
#define επ_άνω_ε nextupl

/* nextdownf — Παραλλαγή της `nextdown` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define επόμενο_κάτω_απλής_ακρίβειας nextdownf
#define επ_κάτω_α nextdownf

/* nextdownl — Παραλλαγή της `nextdown` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define επόμενο_κάτω_εκτεταμένης_ακρίβειας nextdownl
#define επ_κάτω_ε nextdownl

/* powf — Παραλλαγή της `pow` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define δύναμη_απλής_ακρίβειας powf
#define δύν_α powf

/* powl — Παραλλαγή της `pow` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define δύναμη_εκτεταμένης_ακρίβειας powl
#define δύν_ε powl

/* remainderf — Παραλλαγή της `remainder` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συμμετρικό_υπόλοιπο_απλής_ακρίβειας remainderf
#define συμ_υπολ_α remainderf

/* remainderl — Παραλλαγή της `remainder` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συμμετρικό_υπόλοιπο_εκτεταμένης_ακρίβειας remainderl
#define συμ_υπολ_ε remainderl

/* remquof — Παραλλαγή της `remquo` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπόλοιπο_και_πηλίκο_απλής_ακρίβειας remquof
#define υπολ_πηλ_α remquof

/* remquol — Παραλλαγή της `remquo` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπόλοιπο_και_πηλίκο_εκτεταμένης_ακρίβειας remquol
#define υπολ_πηλ_ε remquol

/* rintf — Παραλλαγή της `rint` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_κατά_περιβάλλον_απλής_ακρίβειας rintf
#define στρ_περ_α rintf

/* rintl — Παραλλαγή της `rint` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_κατά_περιβάλλον_εκτεταμένης_ακρίβειας rintl
#define στρ_περ_ε rintl

/* roundf — Παραλλαγή της `round` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_απλής_ακρίβειας roundf
#define στρογ_α roundf

/* roundl — Παραλλαγή της `round` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_εκτεταμένης_ακρίβειας roundl
#define στρογ_ε roundl

/* scalbnf — Παραλλαγή της `scalbn` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define κλίμακα_κατά_βάση_απλής_ακρίβειας scalbnf
#define κλίμ_ν_α scalbnf

/* scalbnl — Παραλλαγή της `scalbn` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define κλίμακα_κατά_βάση_εκτεταμένης_ακρίβειας scalbnl
#define κλίμ_ν_ε scalbnl

/* scalblnf — Παραλλαγή της `scalbln` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define κλίμακα_κατά_βάση_με_μακρύ_εκθέτη_απλής_ακρίβειας scalblnf
#define κλίμ_μν_α scalblnf

/* scalblnl — Παραλλαγή της `scalbln` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define κλίμακα_κατά_βάση_με_μακρύ_εκθέτη_εκτεταμένης_ακρίβειας scalblnl
#define κλίμ_μν_ε scalblnl

/* sinf — Παραλλαγή της `sin` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ημίτονο_απλής_ακρίβειας sinf
#define ημ_α sinf

/* sinl — Παραλλαγή της `sin` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ημίτονο_εκτεταμένης_ακρίβειας sinl
#define ημ_ε sinl

/* sinhf — Παραλλαγή της `sinh` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπερβολικό_ημίτονο_απλής_ακρίβειας sinhf
#define υπημ_α sinhf

/* sinhl — Παραλλαγή της `sinh` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπερβολικό_ημίτονο_εκτεταμένης_ακρίβειας sinhl
#define υπημ_ε sinhl

/* sqrtf — Παραλλαγή της `sqrt` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ρίζα_απλής_ακρίβειας sqrtf
#define ρίζα_α sqrtf

/* sqrtl — Παραλλαγή της `sqrt` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define ρίζα_εκτεταμένης_ακρίβειας sqrtl
#define ρίζα_ε sqrtl

/* tanf — Παραλλαγή της `tan` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εφαπτομένη_απλής_ακρίβειας tanf
#define εφ_α tanf

/* tanl — Παραλλαγή της `tan` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define εφαπτομένη_εκτεταμένης_ακρίβειας tanl
#define εφ_ε tanl

/* tanhf — Παραλλαγή της `tanh` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπερβολική_εφαπτομένη_απλής_ακρίβειας tanhf
#define υπεφ_α tanhf

/* tanhl — Παραλλαγή της `tanh` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define υπερβολική_εφαπτομένη_εκτεταμένης_ακρίβειας tanhl
#define υπεφ_ε tanhl

/* tgammaf — Παραλλαγή της `tgamma` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συνάρτηση_γάμμα_απλής_ακρίβειας tgammaf
#define γάμμα_α tgammaf

/* tgammal — Παραλλαγή της `tgamma` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define συνάρτηση_γάμμα_εκτεταμένης_ακρίβειας tgammal
#define γάμμα_ε tgammal

/* truncf — Παραλλαγή της `trunc` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αποκοπή_προς_μηδέν_απλής_ακρίβειας truncf
#define αποκ_α truncf

/* truncl — Παραλλαγή της `trunc` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define αποκοπή_προς_μηδέν_εκτεταμένης_ακρίβειας truncl
#define αποκ_ε truncl

/* lroundf — Παραλλαγή της `lround` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_σε_μακρύ_απλής_ακρίβειας lroundf
#define μ_στρογ_α lroundf

/* lroundl — Παραλλαγή της `lround` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_σε_μακρύ_εκτεταμένης_ακρίβειας lroundl
#define μ_στρογ_ε lroundl

/* llroundf — Παραλλαγή της `llround` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_σε_πολύ_μακρύ_απλής_ακρίβειας llroundf
#define μμ_στρογ_α llroundf

/* llroundl — Παραλλαγή της `llround` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_σε_πολύ_μακρύ_εκτεταμένης_ακρίβειας llroundl
#define μμ_στρογ_ε llroundl

/* lrintf — Παραλλαγή της `lrint` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_κατά_περιβάλλον_σε_μακρύ_απλής_ακρίβειας lrintf
#define μ_στρ_περ_α lrintf

/* lrintl — Παραλλαγή της `lrint` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_κατά_περιβάλλον_σε_μακρύ_εκτεταμένης_ακρίβειας lrintl
#define μ_στρ_περ_ε lrintl

/* llrintf — Παραλλαγή της `llrint` για `float`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_κατά_περιβάλλον_σε_πολύ_μακρύ_απλής_ακρίβειας llrintf
#define μμ_στρ_περ_α llrintf

/* llrintl — Παραλλαγή της `llrint` για `long double`. Διατηρεί ρητά την ακρίβεια του τύπου αντί να προωθεί τη λειτουργία σε `double`. */
#define στρογγύλεψε_κατά_περιβάλλον_σε_πολύ_μακρύ_εκτεταμένης_ακρίβειας llrintl
#define μμ_στρ_περ_ε llrintl

/* exp10 — Υπολογίζει την παράσταση 10^x με ακρίβεια τύπου double. */
#define εκθετική_βάσης_10 exp10
#define εκθ10 exp10

/* exp10f — Υπολογίζει την παράσταση 10^x με ακρίβεια τύπου float. */
#define εκθετική_βάσης_10_απλής_ακρίβειας exp10f
#define εκθ10_α exp10f

/* exp10l — Υπολογίζει την παράσταση 10^x με ακρίβεια τύπου long double. */
#define εκθετική_βάσης_10_εκτεταμένης_ακρίβειας exp10l
#define εκθ10_ε exp10l

/* exp10m1 — Υπολογίζει την παράσταση 10^x−1 με ακρίβεια τύπου double. */
#define εκθετική_βάσης_10_μείον_1 exp10m1
#define εκθ10_μ1 exp10m1

/* exp10m1f — Υπολογίζει την παράσταση 10^x−1 με ακρίβεια τύπου float. */
#define εκθετική_βάσης_10_μείον_1_απλής_ακρίβειας exp10m1f
#define εκθ10_μ1_α exp10m1f

/* exp10m1l — Υπολογίζει την παράσταση 10^x−1 με ακρίβεια τύπου long double. */
#define εκθετική_βάσης_10_μείον_1_εκτεταμένης_ακρίβειας exp10m1l
#define εκθ10_μ1_ε exp10m1l

/* exp2m1 — Υπολογίζει την παράσταση 2^x−1 με ακρίβεια τύπου double. */
#define εκθετική_βάσης_2_μείον_1 exp2m1
#define εκθ2_μ1 exp2m1

/* exp2m1f — Υπολογίζει την παράσταση 2^x−1 με ακρίβεια τύπου float. */
#define εκθετική_βάσης_2_μείον_1_απλής_ακρίβειας exp2m1f
#define εκθ2_μ1_α exp2m1f

/* exp2m1l — Υπολογίζει την παράσταση 2^x−1 με ακρίβεια τύπου long double. */
#define εκθετική_βάσης_2_μείον_1_εκτεταμένης_ακρίβειας exp2m1l
#define εκθ2_μ1_ε exp2m1l

/* log10p1 — Υπολογίζει την παράσταση log10(1+x) με ακρίβεια τύπου double. */
#define δεκαδικός_λογάριθμος_ένα_συν log10p1
#define λογ10_σ1 log10p1

/* log10p1f — Υπολογίζει την παράσταση log10(1+x) με ακρίβεια τύπου float. */
#define δεκαδικός_λογάριθμος_ένα_συν_απλής_ακρίβειας log10p1f
#define λογ10_σ1_α log10p1f

/* log10p1l — Υπολογίζει την παράσταση log10(1+x) με ακρίβεια τύπου long double. */
#define δεκαδικός_λογάριθμος_ένα_συν_εκτεταμένης_ακρίβειας log10p1l
#define λογ10_σ1_ε log10p1l

/* log2p1 — Υπολογίζει την παράσταση log2(1+x) με ακρίβεια τύπου double. */
#define δυαδικός_λογάριθμος_ένα_συν log2p1
#define λογ2_σ1 log2p1

/* log2p1f — Υπολογίζει την παράσταση log2(1+x) με ακρίβεια τύπου float. */
#define δυαδικός_λογάριθμος_ένα_συν_απλής_ακρίβειας log2p1f
#define λογ2_σ1_α log2p1f

/* log2p1l — Υπολογίζει την παράσταση log2(1+x) με ακρίβεια τύπου long double. */
#define δυαδικός_λογάριθμος_ένα_συν_εκτεταμένης_ακρίβειας log2p1l
#define λογ2_σ1_ε log2p1l

/* rootn — Υπολογίζει την παράσταση x^(1/n) με ακρίβεια τύπου double. */
#define ρίζα_τάξης rootn
#define ρίζα_ν rootn

/* rootnf — Υπολογίζει την παράσταση x^(1/n) με ακρίβεια τύπου float. */
#define ρίζα_τάξης_απλής_ακρίβειας rootnf
#define ρίζα_ν_α rootnf

/* rootnl — Υπολογίζει την παράσταση x^(1/n) με ακρίβεια τύπου long double. */
#define ρίζα_τάξης_εκτεταμένης_ακρίβειας rootnl
#define ρίζα_ν_ε rootnl

/* fmaximum — Υπολογίζει την παράσταση max(x,y) με ακρίβεια τύπου double. */
#define μέγιστο_κινητής fmaximum
#define μέγ_κ fmaximum

/* fmaximumf — Υπολογίζει την παράσταση max(x,y) με ακρίβεια τύπου float. */
#define μέγιστο_κινητής_απλής_ακρίβειας fmaximumf
#define μέγ_κ_α fmaximumf

/* fmaximuml — Υπολογίζει την παράσταση max(x,y) με ακρίβεια τύπου long double. */
#define μέγιστο_κινητής_εκτεταμένης_ακρίβειας fmaximuml
#define μέγ_κ_ε fmaximuml

/* fminimum — Υπολογίζει την παράσταση min(x,y) με ακρίβεια τύπου double. */
#define ελάχιστο_κινητής fminimum
#define ελάχ_κ fminimum

/* fminimumf — Υπολογίζει την παράσταση min(x,y) με ακρίβεια τύπου float. */
#define ελάχιστο_κινητής_απλής_ακρίβειας fminimumf
#define ελάχ_κ_α fminimumf

/* fminimuml — Υπολογίζει την παράσταση min(x,y) με ακρίβεια τύπου long double. */
#define ελάχιστο_κινητής_εκτεταμένης_ακρίβειας fminimuml
#define ελάχ_κ_ε fminimuml

/* fmaximum_mag — Υπολογίζει την παράσταση maxMagnitude(x,y) με ακρίβεια τύπου double. */
#define μέγιστο_κατά_μέτρο fmaximum_mag
#define μέγ_κ_μ fmaximum_mag

/* fmaximum_magf — Υπολογίζει την παράσταση maxMagnitude(x,y) με ακρίβεια τύπου float. */
#define μέγιστο_κατά_μέτρο_απλής_ακρίβειας fmaximum_magf
#define μέγ_κ_μ_α fmaximum_magf

/* fmaximum_magl — Υπολογίζει την παράσταση maxMagnitude(x,y) με ακρίβεια τύπου long double. */
#define μέγιστο_κατά_μέτρο_εκτεταμένης_ακρίβειας fmaximum_magl
#define μέγ_κ_μ_ε fmaximum_magl

/* fminimum_mag — Υπολογίζει την παράσταση minMagnitude(x,y) με ακρίβεια τύπου double. */
#define ελάχιστο_κατά_μέτρο fminimum_mag
#define ελάχ_κ_μ fminimum_mag

/* fminimum_magf — Υπολογίζει την παράσταση minMagnitude(x,y) με ακρίβεια τύπου float. */
#define ελάχιστο_κατά_μέτρο_απλής_ακρίβειας fminimum_magf
#define ελάχ_κ_μ_α fminimum_magf

/* fminimum_magl — Υπολογίζει την παράσταση minMagnitude(x,y) με ακρίβεια τύπου long double. */
#define ελάχιστο_κατά_μέτρο_εκτεταμένης_ακρίβειας fminimum_magl
#define ελάχ_κ_μ_ε fminimum_magl

/* fmaximum_num — Υπολογίζει την παράσταση max(x,y) με ακρίβεια τύπου double. */
#define μέγιστο_αριθμητικό fmaximum_num
#define μέγ_κ_αρ fmaximum_num

/* fmaximum_numf — Υπολογίζει την παράσταση max(x,y) με ακρίβεια τύπου float. */
#define μέγιστο_αριθμητικό_απλής_ακρίβειας fmaximum_numf
#define μέγ_κ_αρ_α fmaximum_numf

/* fmaximum_numl — Υπολογίζει την παράσταση max(x,y) με ακρίβεια τύπου long double. */
#define μέγιστο_αριθμητικό_εκτεταμένης_ακρίβειας fmaximum_numl
#define μέγ_κ_αρ_ε fmaximum_numl

/* fminimum_num — Υπολογίζει την παράσταση min(x,y) με ακρίβεια τύπου double. */
#define ελάχιστο_αριθμητικό fminimum_num
#define ελάχ_κ_αρ fminimum_num

/* fminimum_numf — Υπολογίζει την παράσταση min(x,y) με ακρίβεια τύπου float. */
#define ελάχιστο_αριθμητικό_απλής_ακρίβειας fminimum_numf
#define ελάχ_κ_αρ_α fminimum_numf

/* fminimum_numl — Υπολογίζει την παράσταση min(x,y) με ακρίβεια τύπου long double. */
#define ελάχιστο_αριθμητικό_εκτεταμένης_ακρίβειας fminimum_numl
#define ελάχ_κ_αρ_ε fminimum_numl

/* fmaximum_mag_num — Υπολογίζει την παράσταση maxMagnitude(x,y) με ακρίβεια τύπου double. */
#define μέγιστο_κατά_μέτρο_αριθμητικό fmaximum_mag_num
#define μέγ_κ_μαρ fmaximum_mag_num

/* fmaximum_mag_numf — Υπολογίζει την παράσταση maxMagnitude(x,y) με ακρίβεια τύπου float. */
#define μέγιστο_κατά_μέτρο_αριθμητικό_απλής_ακρίβειας fmaximum_mag_numf
#define μέγ_κ_μαρ_α fmaximum_mag_numf

/* fmaximum_mag_numl — Υπολογίζει την παράσταση maxMagnitude(x,y) με ακρίβεια τύπου long double. */
#define μέγιστο_κατά_μέτρο_αριθμητικό_εκτεταμένης_ακρίβειας fmaximum_mag_numl
#define μέγ_κ_μαρ_ε fmaximum_mag_numl

/* fminimum_mag_num — Υπολογίζει την παράσταση minMagnitude(x,y) με ακρίβεια τύπου double. */
#define ελάχιστο_κατά_μέτρο_αριθμητικό fminimum_mag_num
#define ελάχ_κ_μαρ fminimum_mag_num

/* fminimum_mag_numf — Υπολογίζει την παράσταση minMagnitude(x,y) με ακρίβεια τύπου float. */
#define ελάχιστο_κατά_μέτρο_αριθμητικό_απλής_ακρίβειας fminimum_mag_numf
#define ελάχ_κ_μαρ_α fminimum_mag_numf

/* fminimum_mag_numl — Υπολογίζει την παράσταση minMagnitude(x,y) με ακρίβεια τύπου long double. */
#define ελάχιστο_κατά_μέτρο_αριθμητικό_εκτεταμένης_ακρίβειας fminimum_mag_numl
#define ελάχ_κ_μαρ_ε fminimum_mag_numl

/* FP_INT_UPWARD — Κατεύθυνση στρογγύλευσης C23 για τις `fromfp`/`ufromfp` και συγγενείς συναρτήσεις. */
#define στρογγύλευση_ακεραίου_προς_τα_πάνω FP_INT_UPWARD

/* FP_INT_DOWNWARD — Κατεύθυνση στρογγύλευσης C23 για τις `fromfp`/`ufromfp` και συγγενείς συναρτήσεις. */
#define στρογγύλευση_ακεραίου_προς_τα_κάτω FP_INT_DOWNWARD

/* FP_INT_TOWARDZERO — Κατεύθυνση στρογγύλευσης C23 για τις `fromfp`/`ufromfp` και συγγενείς συναρτήσεις. */
#define στρογγύλευση_ακεραίου_προς_μηδέν FP_INT_TOWARDZERO

/* FP_INT_TONEARESTFROMZERO — Κατεύθυνση στρογγύλευσης C23 για τις `fromfp`/`ufromfp` και συγγενείς συναρτήσεις. */
#define στρογγύλευση_ακεραίου_στο_πλησιέστερο_μακριά_από_μηδέν FP_INT_TONEARESTFROMZERO

/* FP_INT_TONEAREST — Κατεύθυνση στρογγύλευσης C23 για τις `fromfp`/`ufromfp` και συγγενείς συναρτήσεις. */
#define στρογγύλευση_ακεραίου_στο_πλησιέστερο FP_INT_TONEAREST

/* FP_FAST_FMA — Δείκτης του `<math.h>` για το αν η λειτουργία `fma` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_συγχωνευμένη_πολλαπλασίαση_πρόσθεση FP_FAST_FMA

/* FP_FAST_FMAF — Δείκτης του `<math.h>` για το αν η λειτουργία `fmaf` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_συγχωνευμένη_πολλαπλασίαση_πρόσθεση_απλής_ακρίβειας FP_FAST_FMAF

/* FP_FAST_FMAL — Δείκτης του `<math.h>` για το αν η λειτουργία `fmal` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_συγχωνευμένη_πολλαπλασίαση_πρόσθεση_εκτεταμένης_ακρίβειας FP_FAST_FMAL

/* FP_FAST_FADD — Δείκτης του `<math.h>` για το αν η λειτουργία `fadd` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_πρόσθεση_διπλού_σε_απλή FP_FAST_FADD

/* FP_FAST_FADDL — Δείκτης του `<math.h>` για το αν η λειτουργία `faddl` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_πρόσθεση_εκτεταμένης_σε_απλή FP_FAST_FADDL

/* FP_FAST_DADDL — Δείκτης του `<math.h>` για το αν η λειτουργία `daddl` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_πρόσθεση_εκτεταμένης_σε_διπλή FP_FAST_DADDL

/* FP_FAST_FSUB — Δείκτης του `<math.h>` για το αν η λειτουργία `fsub` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_αφαίρεση_διπλού_σε_απλή FP_FAST_FSUB

/* FP_FAST_FSUBL — Δείκτης του `<math.h>` για το αν η λειτουργία `fsubl` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_αφαίρεση_εκτεταμένης_σε_απλή FP_FAST_FSUBL

/* FP_FAST_DSUBL — Δείκτης του `<math.h>` για το αν η λειτουργία `dsubl` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_αφαίρεση_εκτεταμένης_σε_διπλή FP_FAST_DSUBL

/* FP_FAST_FMUL — Δείκτης του `<math.h>` για το αν η λειτουργία `fmul` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορος_πολλαπλασιασμός_διπλού_σε_απλή FP_FAST_FMUL

/* FP_FAST_FMULL — Δείκτης του `<math.h>` για το αν η λειτουργία `fmull` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορος_πολλαπλασιασμός_εκτεταμένης_σε_απλή FP_FAST_FMULL

/* FP_FAST_DMULL — Δείκτης του `<math.h>` για το αν η λειτουργία `dmull` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορος_πολλαπλασιασμός_εκτεταμένης_σε_διπλή FP_FAST_DMULL

/* FP_FAST_FDIV — Δείκτης του `<math.h>` για το αν η λειτουργία `fdiv` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_διαίρεση_διπλού_σε_απλή FP_FAST_FDIV

/* FP_FAST_FDIVL — Δείκτης του `<math.h>` για το αν η λειτουργία `fdivl` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_διαίρεση_εκτεταμένης_σε_απλή FP_FAST_FDIVL

/* FP_FAST_DDIVL — Δείκτης του `<math.h>` για το αν η λειτουργία `ddivl` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_διαίρεση_εκτεταμένης_σε_διπλή FP_FAST_DDIVL

/* FP_FAST_FSQRT — Δείκτης του `<math.h>` για το αν η λειτουργία `fsqrt` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_ρίζα_διπλού_σε_απλή FP_FAST_FSQRT

/* FP_FAST_FSQRTL — Δείκτης του `<math.h>` για το αν η λειτουργία `fsqrtl` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_ρίζα_εκτεταμένης_σε_απλή FP_FAST_FSQRTL

/* FP_FAST_DSQRTL — Δείκτης του `<math.h>` για το αν η λειτουργία `dsqrtl` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_ρίζα_εκτεταμένης_σε_διπλή FP_FAST_DSQRTL

/* FP_FAST_FFMA — Δείκτης του `<math.h>` για το αν η λειτουργία `ffma` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_fma_διπλού_σε_απλή FP_FAST_FFMA

/* FP_FAST_FFMAL — Δείκτης του `<math.h>` για το αν η λειτουργία `ffmal` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_fma_εκτεταμένης_σε_απλή FP_FAST_FFMAL

/* FP_FAST_DFMAL — Δείκτης του `<math.h>` για το αν η λειτουργία `dfmal` είναι συνήθως γρήγορη στην υλοποίηση. */
#define γρήγορη_fma_εκτεταμένης_σε_διπλή FP_FAST_DFMAL

/* FP_ILOGB0 — Ειδική τιμή που σχετίζεται με το αποτέλεσμα των `ilogb`/`llogb` για μηδέν. */
#define τιμή_ακέραιου_εκθέτη_για_μηδέν FP_ILOGB0

/* FP_ILOGBNAN — Ειδική τιμή που σχετίζεται με το αποτέλεσμα των `ilogb`/`llogb` για NaN. */
#define τιμή_ακέραιου_εκθέτη_για_nan FP_ILOGBNAN

/* FP_LLOGB0 — Ειδική τιμή που σχετίζεται με το αποτέλεσμα των `ilogb`/`llogb` για μηδέν. */
#define τιμή_μακρού_εκθέτη_για_μηδέν FP_LLOGB0

/* FP_LLOGBNAN — Ειδική τιμή που σχετίζεται με το αποτέλεσμα των `ilogb`/`llogb` για NaN. */
#define τιμή_μακρού_εκθέτη_για_nan FP_LLOGBNAN

/* iscanonical — Ελέγχει αν η floating τιμή έχει canonical αναπαράσταση. Μην το συγχέεις με `isnormal`, που ελέγχει αριθμητική κατηγορία. */
#define έχει_κανονική_αναπαράσταση iscanonical
#define είν_τυπ iscanonical

/* issignaling — Ελέγχει αν η τιμή είναι signaling NaN. */
#define είναι_σηματοδοτούμενο_nan issignaling
#define είν_σημ issignaling

/* issubnormal — Ελέγχει αν η τιμή είναι subnormal. */
#define είναι_υποκανονικός_κινητής issubnormal
#define είν_υποκ issubnormal

/* iszero — Ελέγχει αν η floating τιμή είναι μηδέν, περιλαμβάνοντας τα πρόσημα του μηδενός. */
#define είναι_μηδέν_κινητής iszero
#define είν_μηδ iszero

/* acospi — Υπολογίζει arccos(x)/π, δηλαδή γωνία σε ημιστροφές αντί για ακτίνια. */
#define αντίστροφο_συνημίτονο_σε_ημιστροφές acospi
#define τοξσυν_π acospi

/* acospif — Υπολογίζει arccos(x)/π, δηλαδή γωνία σε ημιστροφές αντί για ακτίνια. */
#define αντίστροφο_συνημίτονο_σε_ημιστροφές_απλής_ακρίβειας acospif
#define τοξσυν_π_α acospif

/* acospil — Υπολογίζει arccos(x)/π, δηλαδή γωνία σε ημιστροφές αντί για ακτίνια. */
#define αντίστροφο_συνημίτονο_σε_ημιστροφές_εκτεταμένης_ακρίβειας acospil
#define τοξσυν_π_ε acospil

/* asinpi — Υπολογίζει arcsin(x)/π. */
#define αντίστροφο_ημίτονο_σε_ημιστροφές asinpi
#define τοξημ_π asinpi

/* asinpif — Υπολογίζει arcsin(x)/π. */
#define αντίστροφο_ημίτονο_σε_ημιστροφές_απλής_ακρίβειας asinpif
#define τοξημ_π_α asinpif

/* asinpil — Υπολογίζει arcsin(x)/π. */
#define αντίστροφο_ημίτονο_σε_ημιστροφές_εκτεταμένης_ακρίβειας asinpil
#define τοξημ_π_ε asinpil

/* atanpi — Υπολογίζει arctan(x)/π. */
#define αντίστροφη_εφαπτομένη_σε_ημιστροφές atanpi
#define τοξεφ_π atanpi

/* atanpif — Υπολογίζει arctan(x)/π. */
#define αντίστροφη_εφαπτομένη_σε_ημιστροφές_απλής_ακρίβειας atanpif
#define τοξεφ_π_α atanpif

/* atanpil — Υπολογίζει arctan(x)/π. */
#define αντίστροφη_εφαπτομένη_σε_ημιστροφές_εκτεταμένης_ακρίβειας atanpil
#define τοξεφ_π_ε atanpil

/* atan2pi — Υπολογίζει atan2(y,x)/π, κρατώντας την πληροφορία τεταρτημορίου. */
#define γωνία_δύο_συντεταγμένων_σε_ημιστροφές atan2pi
#define τοξεφ2_π atan2pi

/* atan2pif — Υπολογίζει atan2(y,x)/π, κρατώντας την πληροφορία τεταρτημορίου. */
#define γωνία_δύο_συντεταγμένων_σε_ημιστροφές_απλής_ακρίβειας atan2pif
#define τοξεφ2_π_α atan2pif

/* atan2pil — Υπολογίζει atan2(y,x)/π, κρατώντας την πληροφορία τεταρτημορίου. */
#define γωνία_δύο_συντεταγμένων_σε_ημιστροφές_εκτεταμένης_ακρίβειας atan2pil
#define τοξεφ2_π_ε atan2pil

/* cospi — Υπολογίζει cos(π·x) χωρίς να απαιτείται να σχηματίσεις χειροκίνητα π·x. */
#define συνημίτονο_ημιστροφών cospi
#define συν_π cospi

/* cospif — Υπολογίζει cos(π·x) χωρίς να απαιτείται να σχηματίσεις χειροκίνητα π·x. */
#define συνημίτονο_ημιστροφών_απλής_ακρίβειας cospif
#define συν_π_α cospif

/* cospil — Υπολογίζει cos(π·x) χωρίς να απαιτείται να σχηματίσεις χειροκίνητα π·x. */
#define συνημίτονο_ημιστροφών_εκτεταμένης_ακρίβειας cospil
#define συν_π_ε cospil

/* sinpi — Υπολογίζει sin(π·x). */
#define ημίτονο_ημιστροφών sinpi
#define ημ_π sinpi

/* sinpif — Υπολογίζει sin(π·x). */
#define ημίτονο_ημιστροφών_απλής_ακρίβειας sinpif
#define ημ_π_α sinpif

/* sinpil — Υπολογίζει sin(π·x). */
#define ημίτονο_ημιστροφών_εκτεταμένης_ακρίβειας sinpil
#define ημ_π_ε sinpil

/* tanpi — Υπολογίζει tan(π·x). */
#define εφαπτομένη_ημιστροφών tanpi
#define εφ_π tanpi

/* tanpif — Υπολογίζει tan(π·x). */
#define εφαπτομένη_ημιστροφών_απλής_ακρίβειας tanpif
#define εφ_π_α tanpif

/* tanpil — Υπολογίζει tan(π·x). */
#define εφαπτομένη_ημιστροφών_εκτεταμένης_ακρίβειας tanpil
#define εφ_π_ε tanpil

/* llogb — Εξάγει τον εκθέτη της floating τιμής ως `long int`. */
#define μακρύς_ακέραιος_εκθέτης llogb
#define μακ_εκθ llogb

/* llogbf — Εξάγει τον εκθέτη της floating τιμής ως `long int`. */
#define μακρύς_ακέραιος_εκθέτης_απλής_ακρίβειας llogbf
#define μακ_εκθ_α llogbf

/* llogbl — Εξάγει τον εκθέτη της floating τιμής ως `long int`. */
#define μακρύς_ακέραιος_εκθέτης_εκτεταμένης_ακρίβειας llogbl
#define μακ_εκθ_ε llogbl

/* logp1 — Υπολογίζει την παράσταση ln(1+x) με ακρίβεια τύπου double. */
#define λογάριθμος_συν_ένα logp1
#define λογ_σ1 logp1

/* logp1f — Υπολογίζει την παράσταση ln(1+x) με ακρίβεια τύπου float. */
#define λογάριθμος_συν_ένα_απλής_ακρίβειας logp1f
#define λογ_σ1_α logp1f

/* logp1l — Υπολογίζει την παράσταση ln(1+x) με ακρίβεια τύπου long double. */
#define λογάριθμος_συν_ένα_εκτεταμένης_ακρίβειας logp1l
#define λογ_σ1_ε logp1l

/* compoundn — Υπολογίζει (1+x)^n με ακέραιο εκθέτη n. */
#define δύναμη_ένα_συν compoundn
#define δύν1σ compoundn

/* compoundnf — Υπολογίζει (1+x)^n με ακέραιο εκθέτη n. */
#define δύναμη_ένα_συν_απλής_ακρίβειας compoundnf
#define δύν1σ_α compoundnf

/* compoundnl — Υπολογίζει (1+x)^n με ακέραιο εκθέτη n. */
#define δύναμη_ένα_συν_εκτεταμένης_ακρίβειας compoundnl
#define δύν1σ_ε compoundnl

/* pown — Υπολογίζει x^n όταν ο εκθέτης n είναι ακέραιος `long long int`. */
#define δύναμη_ακέραιου_εκθέτη pown
#define δύν_ν pown

/* pownf — Υπολογίζει x^n όταν ο εκθέτης n είναι ακέραιος `long long int`. */
#define δύναμη_ακέραιου_εκθέτη_απλής_ακρίβειας pownf
#define δύν_ν_α pownf

/* pownl — Υπολογίζει x^n όταν ο εκθέτης n είναι ακέραιος `long long int`. */
#define δύναμη_ακέραιου_εκθέτη_εκτεταμένης_ακρίβειας pownl
#define δύν_ν_ε pownl

/* powr — Υπολογίζει την παράσταση x^y με ακρίβεια τύπου double. */
#define συνεχής_δύναμη_θετικής_βάσης powr
#define δύν_θ powr

/* powrf — Υπολογίζει την παράσταση x^y με ακρίβεια τύπου float. */
#define συνεχής_δύναμη_θετικής_βάσης_απλής_ακρίβειας powrf
#define δύν_θ_α powrf

/* powrl — Υπολογίζει την παράσταση x^y με ακρίβεια τύπου long double. */
#define συνεχής_δύναμη_θετικής_βάσης_εκτεταμένης_ακρίβειας powrl
#define δύν_θ_ε powrl

/* rsqrt — Υπολογίζει την παράσταση 1/√x με ακρίβεια τύπου double. */
#define αντίστροφη_ρίζα rsqrt
#define αντρίζα rsqrt

/* rsqrtf — Υπολογίζει την παράσταση 1/√x με ακρίβεια τύπου float. */
#define αντίστροφη_ρίζα_απλής_ακρίβειας rsqrtf
#define αντρίζα_α rsqrtf

/* rsqrtl — Υπολογίζει την παράσταση 1/√x με ακρίβεια τύπου long double. */
#define αντίστροφη_ρίζα_εκτεταμένης_ακρίβειας rsqrtl
#define αντρίζα_ε rsqrtl

/* roundeven — Στρογγυλεύει στον πλησιέστερο ακέραιο, με ακριβείς δεσμούς προς τον άρτιο ακέραιο. */
#define στρογγύλεψε_δεσμό_στο_άρτιο roundeven
#define στρ_άρτ roundeven

/* roundevenf — Στρογγυλεύει στον πλησιέστερο ακέραιο, με ακριβείς δεσμούς προς τον άρτιο ακέραιο. */
#define στρογγύλεψε_δεσμό_στο_άρτιο_απλής_ακρίβειας roundevenf
#define στρ_άρτ_α roundevenf

/* roundevenl — Στρογγυλεύει στον πλησιέστερο ακέραιο, με ακριβείς δεσμούς προς τον άρτιο ακέραιο. */
#define στρογγύλεψε_δεσμό_στο_άρτιο_εκτεταμένης_ακρίβειας roundevenl
#define στρ_άρτ_ε roundevenl

/* fromfp — Στρογγυλεύει τιμή κινητής υποδιαστολής σε προσημασμένο ακέραιο, με ρητή κατεύθυνση στρογγύλευσης και πλάτος. */
#define σε_προσημασμένη_ακέραιη_τιμή fromfp
#define ακ_απόπ fromfp

/* fromfpf — Στρογγυλεύει τιμή κινητής υποδιαστολής σε προσημασμένο ακέραιο, με ρητή κατεύθυνση στρογγύλευσης και πλάτος. */
#define σε_προσημασμένη_ακέραιη_τιμή_απλής_ακρίβειας fromfpf
#define ακ_απόπ_α fromfpf

/* fromfpl — Στρογγυλεύει τιμή κινητής υποδιαστολής σε προσημασμένο ακέραιο, με ρητή κατεύθυνση στρογγύλευσης και πλάτος. */
#define σε_προσημασμένη_ακέραιη_τιμή_εκτεταμένης_ακρίβειας fromfpl
#define ακ_απόπ_ε fromfpl

/* ufromfp — Στρογγυλεύει τιμή κινητής υποδιαστολής σε απρόσημο ακέραιο, με ρητή κατεύθυνση στρογγύλευσης και πλάτος. */
#define σε_απρόσημη_ακέραιη_τιμή ufromfp
#define απ_απόπ ufromfp

/* ufromfpf — Στρογγυλεύει τιμή κινητής υποδιαστολής σε απρόσημο ακέραιο, με ρητή κατεύθυνση στρογγύλευσης και πλάτος. */
#define σε_απρόσημη_ακέραιη_τιμή_απλής_ακρίβειας ufromfpf
#define απ_απόπ_α ufromfpf

/* ufromfpl — Στρογγυλεύει τιμή κινητής υποδιαστολής σε απρόσημο ακέραιο, με ρητή κατεύθυνση στρογγύλευσης και πλάτος. */
#define σε_απρόσημη_ακέραιη_τιμή_εκτεταμένης_ακρίβειας ufromfpl
#define απ_απόπ_ε ufromfpl

/* fromfpx — Όπως `fromfp`, αλλά εγείρει την floating εξαίρεση inexact όταν η έγκυρη στρογγυλοποίηση αλλάζει την τιμή. */
#define σε_προσημασμένη_ακέραιη_τιμή_με_ανακριβές fromfpx
#define ακ_απόπχ fromfpx

/* fromfpxf — Όπως `fromfp`, αλλά εγείρει την floating εξαίρεση inexact όταν η έγκυρη στρογγυλοποίηση αλλάζει την τιμή. */
#define σε_προσημασμένη_ακέραιη_τιμή_με_ανακριβές_απλής_ακρίβειας fromfpxf
#define ακ_απόπχ_α fromfpxf

/* fromfpxl — Όπως `fromfp`, αλλά εγείρει την floating εξαίρεση inexact όταν η έγκυρη στρογγυλοποίηση αλλάζει την τιμή. */
#define σε_προσημασμένη_ακέραιη_τιμή_με_ανακριβές_εκτεταμένης_ακρίβειας fromfpxl
#define ακ_απόπχ_ε fromfpxl

/* ufromfpx — Όπως `ufromfp`, αλλά εγείρει την floating εξαίρεση inexact όταν η έγκυρη στρογγυλοποίηση αλλάζει την τιμή. */
#define σε_απρόσημη_ακέραιη_τιμή_με_ανακριβές ufromfpx
#define απ_απόπχ ufromfpx

/* ufromfpxf — Όπως `ufromfp`, αλλά εγείρει την floating εξαίρεση inexact όταν η έγκυρη στρογγυλοποίηση αλλάζει την τιμή. */
#define σε_απρόσημη_ακέραιη_τιμή_με_ανακριβές_απλής_ακρίβειας ufromfpxf
#define απ_απόπχ_α ufromfpxf

/* ufromfpxl — Όπως `ufromfp`, αλλά εγείρει την floating εξαίρεση inexact όταν η έγκυρη στρογγυλοποίηση αλλάζει την τιμή. */
#define σε_απρόσημη_ακέραιη_τιμή_με_ανακριβές_εκτεταμένης_ακρίβειας ufromfpxl
#define απ_απόπχ_ε ufromfpxl

/* canonicalize — Μετατρέπει μια floating αναπαράσταση σε canonical μορφή και αναφέρει αν η μετατροπή πέτυχε. */
#define κανονικοποίησε_αναπαράσταση canonicalize
#define καν_αναπ canonicalize

/* canonicalizef — Μετατρέπει μια floating αναπαράσταση σε canonical μορφή και αναφέρει αν η μετατροπή πέτυχε. */
#define κανονικοποίησε_αναπαράσταση_απλής_ακρίβειας canonicalizef
#define καν_αναπ_α canonicalizef

/* canonicalizel — Μετατρέπει μια floating αναπαράσταση σε canonical μορφή και αναφέρει αν η μετατροπή πέτυχε. */
#define κανονικοποίησε_αναπαράσταση_εκτεταμένης_ακρίβειας canonicalizel
#define καν_αναπ_ε canonicalizel

/* fadd — Προσθέτει δύο `double` και στρογγυλεύει το αποτέλεσμα σε `float`. */
#define πρόσθεσε_διπλά_σε_απλή fadd
#define πρόσθ_σεα fadd

/* faddl — Προσθέτει δύο `long double` και στρογγυλεύει σε `float`. */
#define πρόσθεσε_εκτεταμένα_σε_απλή faddl
#define πρόσθ_σεα_ε faddl

/* daddl — Προσθέτει δύο `long double` και στρογγυλεύει σε `double`. */
#define πρόσθεσε_εκτεταμένα_σε_διπλή daddl
#define πρόσθ_δ_ε daddl

/* fsub — Αφαιρεί δύο `double` και στρογγυλεύει σε `float`. */
#define αφαίρεσε_διπλά_σε_απλή fsub
#define αφαίρ_σεα fsub

/* fsubl — Αφαιρεί δύο `long double` και στρογγυλεύει σε `float`. */
#define αφαίρεσε_εκτεταμένα_σε_απλή fsubl
#define αφαίρ_σεα_ε fsubl

/* dsubl — Αφαιρεί δύο `long double` και στρογγυλεύει σε `double`. */
#define αφαίρεσε_εκτεταμένα_σε_διπλή dsubl
#define αφαίρ_δ_ε dsubl

/* fmul — Πολλαπλασιάζει δύο `double` και στρογγυλεύει σε `float`. */
#define πολλαπλασίασε_διπλά_σε_απλή fmul
#define πολ_σεα fmul

/* fmull — Πολλαπλασιάζει δύο `long double` και στρογγυλεύει σε `float`. */
#define πολλαπλασίασε_εκτεταμένα_σε_απλή fmull
#define πολ_σεα_ε fmull

/* dmull — Πολλαπλασιάζει δύο `long double` και στρογγυλεύει σε `double`. */
#define πολλαπλασίασε_εκτεταμένα_σε_διπλή dmull
#define πολ_δ_ε dmull

/* fdiv — Διαιρεί δύο `double` και στρογγυλεύει σε `float`. */
#define διαίρεσε_διπλά_σε_απλή fdiv
#define διαιρ_σεα fdiv

/* fdivl — Διαιρεί δύο `long double` και στρογγυλεύει σε `float`. */
#define διαίρεσε_εκτεταμένα_σε_απλή fdivl
#define διαιρ_σεα_ε fdivl

/* ddivl — Διαιρεί δύο `long double` και στρογγυλεύει σε `double`. */
#define διαίρεσε_εκτεταμένα_σε_διπλή ddivl
#define διαιρ_δ_ε ddivl

/* ffma — Εκτελεί fused multiply-add σε `double` ορίσματα και επιστρέφει `float`. */
#define fma_διπλών_σε_απλή ffma
#define πολπρ_σεα ffma

/* ffmal — Εκτελεί fused multiply-add σε `long double` ορίσματα και επιστρέφει `float`. */
#define fma_εκτεταμένων_σε_απλή ffmal
#define πολπρ_σεα_ε ffmal

/* dfmal — Εκτελεί fused multiply-add σε `long double` ορίσματα και επιστρέφει `double`. */
#define fma_εκτεταμένων_σε_διπλή dfmal
#define πολπρ_δ_ε dfmal

/* fsqrt — Υπολογίζει τετραγωνική ρίζα `double` με αποτέλεσμα `float`. */
#define ρίζα_διπλού_σε_απλή fsqrt
#define ρίζα_σεα fsqrt

/* fsqrtl — Υπολογίζει τετραγωνική ρίζα `long double` με αποτέλεσμα `float`. */
#define ρίζα_εκτεταμένου_σε_απλή fsqrtl
#define ρίζα_σεα_ε fsqrtl

/* dsqrtl — Υπολογίζει τετραγωνική ρίζα `long double` με αποτέλεσμα `double`. */
#define ρίζα_εκτεταμένου_σε_διπλή dsqrtl
#define ρίζα_δ_ε dsqrtl

/* iseqsig — Ελέγχει αν δύο floating τιμές είναι ίσες και, σε αντίθεση με απλή σύγκριση, προκαλεί domain error όταν υπάρχει NaN. */
#define είναι_ίσα_και_σηματοδοτεί_nan iseqsig
#define ίσ_σημ iseqsig

/* totalorder — Ελέγχει την ολική διάταξη δύο floating αναπαραστάσεων, συμπεριλαμβάνοντας NaN και signed zero σύμφωνα με IEC 60559. */
#define ολική_διάταξη totalorder
#define ολ_διάτ totalorder

/* totalorderf — Ελέγχει την ολική διάταξη δύο floating αναπαραστάσεων, συμπεριλαμβάνοντας NaN και signed zero σύμφωνα με IEC 60559. */
#define ολική_διάταξη_απλής_ακρίβειας totalorderf
#define ολ_διάτ_α totalorderf

/* totalorderl — Ελέγχει την ολική διάταξη δύο floating αναπαραστάσεων, συμπεριλαμβάνοντας NaN και signed zero σύμφωνα με IEC 60559. */
#define ολική_διάταξη_εκτεταμένης_ακρίβειας totalorderl
#define ολ_διάτ_ε totalorderl

/* totalordermag — Ολική διάταξη floating τιμών κατά μέτρο. */
#define ολική_διάταξη_κατά_μέτρο totalordermag
#define ολ_διάτμ totalordermag

/* totalordermagf — Ολική διάταξη floating τιμών κατά μέτρο. */
#define ολική_διάταξη_κατά_μέτρο_απλής_ακρίβειας totalordermagf
#define ολ_διάτμ_α totalordermagf

/* totalordermagl — Ολική διάταξη floating τιμών κατά μέτρο. */
#define ολική_διάταξη_κατά_μέτρο_εκτεταμένης_ακρίβειας totalordermagl
#define ολ_διάτμ_ε totalordermagl

/* getpayload — Εξάγει το payload ενός NaN. */
#define πάρε_φορτίο_nan getpayload
#define φορτ_μηαρ getpayload

/* getpayloadf — Εξάγει το payload ενός NaN. */
#define πάρε_φορτίο_nan_απλής_ακρίβειας getpayloadf
#define φορτ_μηαρ_α getpayloadf

/* getpayloadl — Εξάγει το payload ενός NaN. */
#define πάρε_φορτίο_nan_εκτεταμένης_ακρίβειας getpayloadl
#define φορτ_μηαρ_ε getpayloadl

/* setpayload — Δημιουργεί/ορίζει quiet NaN payload. */
#define όρισε_φορτίο_nan setpayload
#define θέσε_φορτ setpayload

/* setpayloadf — Δημιουργεί/ορίζει quiet NaN payload. */
#define όρισε_φορτίο_nan_απλής_ακρίβειας setpayloadf
#define θέσε_φορτ_α setpayloadf

/* setpayloadl — Δημιουργεί/ορίζει quiet NaN payload. */
#define όρισε_φορτίο_nan_εκτεταμένης_ακρίβειας setpayloadl
#define θέσε_φορτ_ε setpayloadl

/* setpayloadsig — Δημιουργεί/ορίζει signaling NaN payload. */
#define όρισε_φορτίο_σηματοδοτούμενου_nan setpayloadsig
#define θέσε_φορτσημ setpayloadsig

/* setpayloadsigf — Δημιουργεί/ορίζει signaling NaN payload. */
#define όρισε_φορτίο_σηματοδοτούμενου_nan_απλής_ακρίβειας setpayloadsigf
#define θέσε_φορτσημ_α setpayloadsigf

/* setpayloadsigl — Δημιουργεί/ορίζει signaling NaN payload. */
#define όρισε_φορτίο_σηματοδοτούμενου_nan_εκτεταμένης_ακρίβειας setpayloadsigl
#define θέσε_φορτσημ_ε setpayloadsigl

#endif /* ELLINIKA_C_ELLINIKA_MATH_H */
