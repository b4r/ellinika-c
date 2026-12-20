#ifndef ELLINIKA_C_ELLINIKA_STRING_H
#define ELLINIKA_C_ELLINIKA_STRING_H

/* Generated Ελληνικά-C aliases for <string.h>. */
#include <string.h>

/* memccpy — Αντιγράφει bytes μέχρι όριο ή μέχρι να αντιγραφεί συγκεκριμένη τιμή byte. */
#define αντίγραψε_μνήμη_μέχρι_χαρακτήρα memccpy
#define αντ_μνχ memccpy

/* memcmp — Συγκρίνει count byte από δύο αναπαραστάσεις αντικειμένων με σειρά unsigned byte. */
#define σύγκρινε_μνήμη memcmp
#define συγκ_μν memcmp

/* memcpy — Αντιγράφει bytes ανάμεσα σε περιοχές που δεν επικαλύπτονται. */
#define αντίγραψε_μνήμη memcpy
#define αντ_μν memcpy

/* memmove — Αντιγράφει bytes με ασφάλεια ακόμη και όταν οι περιοχές επικαλύπτονται. */
#define μετακίνησε_μνήμη memmove
#define μετ_μν memmove

/* memset — Γεμίζει περιοχή μνήμης με επαναλαμβανόμενη τιμή byte. */
#define γέμισε_μνήμη memset
#define γέμ_μν memset

/* memset_explicit — Γεμίζει bytes όπως η `memset`, με εγγύηση ότι η εγγραφή δεν θα αφαιρεθεί ως νεκρή από τη βελτιστοποίηση. */
#define γέμισε_μνήμη_ρητά memset_explicit
#define γέμ_μνρ memset_explicit

/* __STDC_VERSION_STRING_H__ — Δηλώνει την έκδοση της κεφαλίδας `<string.h>` που παρέχει η υλοποίηση. */
#define έκδοση_κεφαλίδας_συμβολοσειρών __STDC_VERSION_STRING_H__
#define έκδ_συμβ __STDC_VERSION_STRING_H__
#define έκδοση_προτύπου_string __STDC_VERSION_STRING_H__

/* memchr — Βρίσκει το πρώτο μπάιτ με συγκεκριμένη τιμή μέσα σε περιοχή μνήμης. */
#define βρες_μπάιτ memchr
#define βρες_μν memchr
#define βρες_byte memchr

/* strcat — Προσθέτει τα byte της πηγής στο τέλος της συμβολοσειράς προορισμού, με νέο τερματικό μηδέν. */
#define συνένωσε_κείμενο strcat
#define έν_κ strcat

/* strchr — Βρίσκει την πρώτη εμφάνιση byte σε συμβολοσειρά, συμπεριλαμβανομένου του τερματιστή κατά την αναζήτηση μηδενός. */
#define βρες_χαρακτήρα strchr
#define βρες_χ strchr

/* strcmp — Συγκρίνει λεξικογραφικά δύο C συμβολοσειρές byte. */
#define σύγκρινε_κείμενο strcmp
#define συγκ_κ strcmp

/* strcoll — Συγκρίνει δύο strings σύμφωνα με τους collation κανόνες της τρέχουσας locale. */
#define σύγκρινε_κείμενο_τοπικά strcoll
#define τοπ_συγκ strcoll

/* strcpy — Αντιγράφει συμβολοσειρά byte μαζί με το τερματικό μηδέν στον προορισμό. */
#define αντίγραψε_κείμενο strcpy
#define αντ_κ strcpy

/* strcspn — Μετρά τα αρχικά byte του str που δεν περιέχονται στο reject. */
#define μήκος_μέχρι_απαγορευμένο strcspn
#define μήκ_εκτός strcspn

/* strdup — Δεσμεύει νέα μνήμη και αντιγράφει ολόκληρη null-terminated byte string. */
#define δημιούργησε_αντίγραφο_κειμένου strdup
#define διπλ_κ strdup

/* strerror — Παράγει μήνυμα σφάλματος συγκεκριμένο για την υλοποίηση, από αριθμό σφάλματος. */
#define κείμενο_σφάλματος strerror
#define κείμ_σφ strerror

/* strlen — Μετρά bytes πριν από τον πρώτο μηδενικό χαρακτήρα μιας C συμβολοσειράς. */
#define μήκος_κειμένου strlen
#define μήκ_κ strlen

/* strncat — Προσθέτει έως count μη μηδενικά byte από την πηγή και πάντα γράφει τερματικό μηδέν. */
#define πρόσθεσε_κείμενο_περιορισμένα strncat
#define έν_κν strncat

/* strncmp — Συγκρίνει μέχρι συγκεκριμένο πλήθος χαρακτήρων δύο C strings. */
#define σύγκρινε_κείμενο_περιορισμένα strncmp
#define συγκ_κν strncmp

/* strncpy — Αντιγράφει έως count byte, γεμίζει τα υπόλοιπα με μηδενικά όταν η πηγή είναι μικρή, αλλά μπορεί να μην προσθέσει τερματικό μηδέν. */
#define αντίγραψε_κείμενο_μέχρι strncpy
#define αντ_κν strncpy

/* strndup — Δεσμεύει αντίγραφο byte string περιορίζοντας πόσα bytes εξετάζονται. */
#define δημιούργησε_αντίγραφο_κειμένου_μέχρι strndup
#define διπλ_κν strndup

/* strnlen — Μετρά το μήκος byte string χωρίς να εξετάσει περισσότερα από `n` bytes. */
#define μήκος_κειμένου_μέχρι strnlen
#define μήκ_κν strnlen

/* strpbrk — Βρίσκει το πρώτο byte του str που ανήκει στο σύνολο accept. */
#define βρες_οποιονδήποτε_χαρακτήρα strpbrk
#define βρες_χσ strpbrk

/* strrchr — Βρίσκει την τελευταία εμφάνιση ενός byte σε συμβολοσειρά με τερματισμό. */
#define βρες_τελευταίο_χαρακτήρα strrchr
#define τελ_χ strrchr

/* strspn — Μετρά τα αρχικά byte του str που ανήκουν όλα στο σύνολο accept. */
#define μήκος_επιτρεπόμενου_προθέματος strspn
#define μήκ_προθ strspn

/* strstr — Βρίσκει την πρώτη εμφάνιση υποσυμβολοσειράς μέσα σε άλλη συμβολοσειρά byte. */
#define βρες_κείμενο strstr
#define βρες_κ strstr

/* strtok — Χωρίζει τροποποιήσιμη συμβολοσειρά σε τμήματα με οποιονδήποτε χαρακτήρα διαχωρισμού και διατηρεί εσωτερική κατάσταση. */
#define τεμάχισε_κείμενο strtok
#define τεμ_κ strtok

/* strxfrm — Μετασχηματίζει string ώστε απλή `strcmp` να αναπαράγει locale collation ordering. */
#define μετασχημάτισε_για_σύγκριση strxfrm
#define μετ_συγκ strxfrm

#endif /* ELLINIKA_C_ELLINIKA_STRING_H */
