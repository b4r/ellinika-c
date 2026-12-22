#ifndef ELLINIKA_C_ELLINIKA_STDIO_H
#define ELLINIKA_C_ELLINIKA_STDIO_H

/* Generated Ελληνικά-C aliases for <stdio.h>. */
#include <stdio.h>

/* _IOFBF — Flag του `setvbuf` για πλήρως buffered stream. */
#define πλήρης_προσωρινή_αποθήκευση _IOFBF
#define εντ_πλήρ _IOFBF

/* _IOLBF — Flag του `setvbuf` για line-buffered stream. */
#define γραμμική_προσωρινή_αποθήκευση _IOLBF
#define εντ_γραμ _IOLBF

/* _IONBF — Flag του `setvbuf` για unbuffered stream. */
#define χωρίς_προσωρινή_αποθήκευση _IONBF
#define εντ_χωρίς _IONBF

/* BUFSIZ — Μέγεθος ενδιάμεσης μνήμης σε μπάιτ που επιλέγει η υλοποίηση για αποτελεσματική είσοδο και έξοδο σε ροές. */
#define προτεινόμενο_μέγεθος_ενδιάμεσης_μνήμης BUFSIZ
#define εντ_μέγεθ BUFSIZ
#define προτεινόμενο_μέγεθος_buffer BUFSIZ

/* clearerr — Μηδενίζει τις ενδείξεις τέλους αρχείου και σφάλματος της δοσμένης ροής. */
#define καθάρισε_κατάσταση_ροής clearerr
#define καθ_σφ clearerr

/* fclose — Κλείνει ανοιχτή ροή αρχείου. */
#define κλείσε_αρχείο fclose
#define κλ_αρχ fclose

/* feof — Ελέγχει αν προηγούμενη ανάγνωση ενεργοποίησε την ένδειξη τέλους αρχείου. */
#define τέλος_ροής feof
#define τέλ_ρ feof

/* ferror — Αναφέρει αν η ένδειξη σφάλματος εισόδου/εξόδου είναι ενεργή σε μια ροή. */
#define σφάλμα_ροής ferror
#define σφ_ρ ferror

/* fflush — Προωθεί τα δεδομένα που εκκρεμούν στη μνήμη μιας ροής εξόδου προς τον προορισμό τους. */
#define εκκένωσε_ροή fflush
#define εκκ_ρ fflush

/* fgetpos — Αποθηκεύει σε αντικείμενο τύπου `fpos_t` τη θέση και την κατάσταση μετατροπής χαρακτήρων της ροής. */
#define πάρε_θέση_ροής fgetpos
#define πάρε_θ fgetpos

/* fgets — Διαβάζει έως n−1 χαρακτήρες, σταματά στη νέα γραμμή ή στο τέλος αρχείου και προσθέτει τερματικό μηδέν. */
#define διάβασε_γραμμή fgets
#define διάβ_γ fgets

/* FILE — Τύπος αντικειμένου ροής της `<stdio.h>`. */
#define ροή_αρχείου FILE
#define τύπ_αρχ FILE

/* FILENAME_MAX — Μέγεθος array αρκετό για filename string όπου η υλοποίηση παρέχει σχετικό όριο. */
#define μέγιστο_μήκος_ονόματος_αρχείου FILENAME_MAX
#define όν_αρ_μεγ FILENAME_MAX

/* fopen — Ανοίγει αρχείο και επιστρέφει ροή. */
#define άνοιξε_αρχείο fopen
#define άν_αρχ fopen

/* FOPEN_MAX — Ελάχιστη εγγύηση για πλήθος ταυτόχρονα ανοιχτών ροών. */
#define μέγιστες_ταυτόχρονες_ροές FOPEN_MAX
#define ροές_μεγ FOPEN_MAX

/* fpos_t — Τύπος που αποθηκεύει πλήρη θέση/κατάσταση μιας ροής. */
#define τύπος_θέσης_ροής fpos_t
#define θεσ_ροης fpos_t

/* fputs — Γράφει συμβολοσειρά που τελειώνει σε μηδέν χωρίς να προσθέτει νέα γραμμή. */
#define γράψε_γραμμή fputs
#define γράψ_γ fputs

/* fread — Διαβάζει αντικείμενα συγκεκριμένου μεγέθους από μια ροή και επιστρέφει το πλήθος όσων διαβάστηκαν ολόκληρα. */
#define διάβασε_μπλοκ fread
#define διάβ_μπ fread

/* fseek — Αλλάζει τη θέση μέσα στη ροή ως προς το επιλεγμένο σημείο αναφοράς. */
#define μετακίνησε_θέση fseek
#define μετ_θ fseek

/* fsetpos — Επαναφέρει θέση ροής από `fpos_t`. */
#define όρισε_θέση_ροής fsetpos
#define θέσε_θ fsetpos

/* ftell — Δίνει την τρέχουσα θέση στη ροή. Σε ροή κειμένου η τιμή δεν μετρά κατ’ ανάγκη μπάιτ. */
#define θέση_αρχείου ftell
#define θέση_ρ ftell

/* fwrite — Γράφει αντικείμενα συγκεκριμένου μεγέθους σε μια ροή και επιστρέφει το πλήθος όσων γράφτηκαν ολόκληρα. */
#define γράψε_μπλοκ fwrite
#define γράψ_μπ fwrite

/* L_tmpnam — Ελάχιστο μέγεθος buffer που απαιτείται για όνομα από `tmpnam`. */
#define μήκος_προσωρινού_ονόματος L_tmpnam
#define μήκ_προσ L_tmpnam

/* remove — Ζητά τη διαγραφή αρχείου με συγκεκριμένο όνομα (ή ενδεχομένως κενού καταλόγου ανά πλατφόρμα). */
#define αφαίρεσε_αρχείο remove
#define σβ_αρχ remove

/* rename — Αλλάζει το όνομα αρχείου σύμφωνα με τους περιορισμούς της υλοποίησης και του συστήματος αρχείων. */
#define μετονόμασε_αρχείο rename
#define μετ_αρχ rename

/* rewind — Επαναφέρει αρχείο στην αρχή και καθαρίζει τις ενδείξεις σφάλματος και τέλους αρχείου. */
#define επαναφορά_αρχείου rewind
#define αρχή_ρ rewind

/* SEEK_CUR — Σημείο αναφοράς για seek από την τρέχουσα θέση. */
#define τρέχουσα_θέση_αρχείου SEEK_CUR
#define θ_τώρα SEEK_CUR

/* SEEK_END — Σημείο αναφοράς για seek από το τέλος του αρχείου. */
#define αναφορά_τέλους_αρχείου SEEK_END
#define θ_τέλος SEEK_END

/* SEEK_SET — Σημείο αναφοράς για seek από την αρχή του αρχείου. */
#define αρχή_αρχείου SEEK_SET
#define θ_αρχή SEEK_SET

/* setbuf — Επιλέγει αν η ροή θα χρησιμοποιεί ενδιάμεση μνήμη πριν από την πρώτη πράξη εισόδου ή εξόδου. */
#define όρισε_αποθήκευση_ροής setbuf
#define θέσε_εντ setbuf

/* setvbuf — Ρυθμίζει τον τρόπο προσωρινής αποθήκευσης της ροής και αναφέρει αν πέτυχε. */
#define όρισε_λειτουργία_αποθήκευσης setvbuf
#define θέσε_εντλ setvbuf

/* TMP_MAX — Ελάχιστο πλήθος μοναδικών προσωρινών ονομάτων που απαιτεί το πρότυπο από `tmpnam`. */
#define μέγιστα_προσωρινά_ονόματα TMP_MAX
#define προσ_μεγ TMP_MAX

/* tmpfile — Δημιουργεί και ανοίγει προσωρινή δυαδική ροή ανάγνωσης/εγγραφής που απομακρύνεται στο κλείσιμο ή στον κανονικό τερματισμό. */
#define προσωρινό_αρχείο tmpfile
#define προσ_αρχ tmpfile

/* tmpnam — Προτείνει όνομα αρχείου χωρίς να το δεσμεύει. Προτίμησε την άμεση δημιουργία προσωρινού αρχείου. */
#define όνομα_προσωρινού_αρχείου tmpnam
#define προσ_όν tmpnam

/* __STDC_VERSION_STDIO_H__ — Δηλώνει την έκδοση της κεφαλίδας `<stdio.h>` που παρέχει η υλοποίηση. */
#define έκδοση_κεφαλίδας_εισόδου_εξόδου __STDC_VERSION_STDIO_H__
#define έκδ_εισξ __STDC_VERSION_STDIO_H__
#define έκδοση_προτύπου_stdio __STDC_VERSION_STDIO_H__

/* _PRINTF_NAN_LEN_MAX — Μέγιστο πλήθος χαρακτήρων που μπορεί να απαιτήσει η μορφοποιημένη αναπαράσταση NaN. */
#define μέγιστο_μήκος_εκτύπωσης_μη_αριθμού _PRINTF_NAN_LEN_MAX
#define μηαρ_μήκ_μεγ _PRINTF_NAN_LEN_MAX
#define μέγιστο_μήκος_nan_εκτύπωσης _PRINTF_NAN_LEN_MAX

/* EOF — Αρνητική ακέραια σταθερά που σηματοδοτεί end-of-file ή αποτυχία σε κατάλληλες stdio λειτουργίες. */
#define τέλος_αρχείου EOF
#define τέλ_αρχ EOF

/* fgetc — Διαβάζει ένα μπάιτ ως `unsigned char` και επιστρέφει την τιμή του ως `int` ή την ένδειξη `EOF`. */
#define διάβασε_χαρακτήρα_από_ροή fgetc
#define διάβ_χρ fgetc

/* fprintf — Μορφοποιεί τιμές σύμφωνα με συμβολοσειρά μορφής και γράφει σε επιλεγμένη ροή. */
#define εμφάνισε_σε fprintf
#define εμφ_ρ fprintf

/* fputc — Γράφει έναν χαρακτήρα στη ροή αφού τον μετατρέψει σε `unsigned char`. */
#define γράψε_χαρακτήρα_σε_ροή fputc
#define γράψ_χρ fputc

/* freopen — Επανασυνδέει μια υπάρχουσα ροή με διαφορετικό αρχείο ή τρόπο ανοίγματος. */
#define ξανάνοιξε_ροή freopen
#define ξαν_άν freopen

/* fscanf — Αναλύει μορφοποιημένη είσοδο από ροή και αποθηκεύει τιμές μέσω δεικτών. */
#define διάβασε_μορφοποιημένα_από_ροή fscanf
#define διάβ_ρ fscanf

/* getc — Διαβάζει χαρακτήρα από ροή· επιτρέπεται να είναι macro. */
#define πάρε_χαρακτήρα getc
#define πάρε_χ getc

/* getchar — Διαβάζει έναν χαρακτήρα από την τυπική είσοδο και τον επιστρέφει ως `int` ή δίνει `EOF`. */
#define διάβασε_χαρακτήρα getchar
#define διάβ_χ getchar

/* perror — Γράφει στην τυπική έξοδο σφαλμάτων μήνυμα που αντιστοιχεί στην τρέχουσα τιμή του `errno`. */
#define εμφάνισε_σφάλμα perror
#define εμφ_σφ perror

/* printf — Γράφει μορφοποιημένο κείμενο στην τυπική έξοδο (`stdout`). Κάθε προδιαγραφή μετατροπής ορίζει πώς εμφανίζεται ένα όρισμα. */
#define εμφάνισε printf
#define εμφ printf

/* putc — Γράφει χαρακτήρα σε ροή· επιτρέπεται να είναι macro. */
#define βάλε_χαρακτήρα putc
#define βάλε_χ putc

/* putchar — Γράφει έναν χαρακτήρα. */
#define εμφάνισε_χαρακτήρα putchar
#define εμφ_χ putchar

/* puts — Γράφει συμβολοσειρά και αλλαγή γραμμής. */
#define εμφάνισε_γραμμή puts
#define εμφ_γ puts

/* scanf — Διαβάζει μορφοποιημένα δεδομένα από την τυπική είσοδο. */
#define διάβασε scanf
#define διάβ scanf

/* snprintf — Γράφει μορφοποιημένο κείμενο σε buffer με ανώτατο μέγεθος. */
#define μορφοποίησε_ασφαλώς snprintf
#define μορφ_ν snprintf

/* sprintf — Γράφει μορφοποιημένο κείμενο σε πίνακα χωρίς να ελέγχει τη χωρητικότητά του. */
#define μορφοποίησε_σε_κείμενο sprintf
#define μορφ_κ sprintf

/* sscanf — Διαβάζει μορφοποιημένες τιμές από συμβολοσειρά. */
#define διάβασε_από_κείμενο sscanf
#define διάβ_κ sscanf

/* stderr — Προκαθορισμένη ροή διαγνωστικών/σφάλματος. */
#define τυπικό_σφάλμα stderr
#define τυπ_σφ stderr

/* stdin — Προκαθορισμένη ροή τυπικής εισόδου. */
#define τυπική_είσοδος stdin
#define τυπ_εισ stdin

/* stdout — Προκαθορισμένη ροή τυπικής εξόδου. */
#define τυπική_έξοδος stdout
#define τυπ_εξ stdout

/* ungetc — Επιστρέφει έναν χαρακτήρα στη ροή εισόδου ώστε να διαβαστεί με την επόμενη ανάγνωση. */
#define επανάφερε_χαρακτήρα ungetc
#define επαν_χ ungetc

/* vfprintf — Παραλλαγή του `fprintf` που δέχεται `va_list`. */
#define γράψε_μορφοποιημένα_με_λίστα vfprintf
#define λ_εμφ_ρ vfprintf

/* vfscanf — Διαβάζει μορφοποιημένα δεδομένα από ροή χρησιμοποιώντας `va_list`. */
#define διάβασε_μορφοποιημένα_από_ροή_με_λίστα vfscanf
#define λ_διάβ_ρ vfscanf

/* vprintf — Παραλλαγή του `printf` που δέχεται `va_list`. */
#define εμφάνισε_με_λίστα vprintf
#define λ_εμφ vprintf

/* vscanf — Παραλλαγή της `scanf` που παίρνει `va_list`. */
#define διάβασε_με_λίστα vscanf
#define λ_διάβ vscanf

/* vsnprintf — Γράφει μορφοποιημένο κείμενο με ρητό όριο χωρητικότητας, χρησιμοποιώντας λίστα ορισμάτων. */
#define μορφοποίησε_περιορισμένα_με_λίστα vsnprintf
#define λ_μορφ_ν vsnprintf

/* vsprintf — Παραλλαγή του `sprintf` που δέχεται `va_list`. */
#define μορφοποίησε_σε_κείμενο_με_λίστα vsprintf
#define λ_μορφ_κ vsprintf

/* vsscanf — Παραλλαγή της `sscanf` που παίρνει `va_list`. */
#define διάβασε_από_κείμενο_με_λίστα vsscanf
#define λ_διάβ_κ vsscanf

#endif /* ELLINIKA_C_ELLINIKA_STDIO_H */
