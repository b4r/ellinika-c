#!/usr/bin/env python3
from __future__ import annotations
import html, json, pathlib, re, subprocess, sys, tempfile
from collections import Counter, defaultdict

from vocabulary import validate_shorts, spellings
from project_version import project_version
from manual_model import sections, english_summary, slug
from standard_profiles import PROFILES, STANDARD_KEYS, PROFILE_BY_KEY, profile_label

ROOT = pathlib.Path(__file__).resolve().parents[1]
CATALOG_PATH = ROOT/'docs'/'catalog.json'
DIAGNOSTICS_PATH = ROOT/'docs'/'diagnostics.json'

# Factual manifests used only for local coverage auditing/documentation.
# C23 core keyword/preprocessor/header sets follow the ISO C23-oriented layout
# used by current C reference material; they are symbol names, not copied prose.
C23_KEYWORDS = [
    'alignas','alignof','auto','bool','break','case','char','const','constexpr',
    'continue','default','do','double','else','enum','extern','false','float','for',
    'goto','if','inline','int','long','nullptr','register','restrict','return','short',
    'signed','sizeof','static','static_assert','struct','switch','thread_local','true',
    'typedef','typeof','typeof_unqual','union','unsigned','void','volatile','while',
    '_Alignas','_Alignof','_Atomic','_BitInt','_Bool','_Complex','_Decimal128',
    '_Decimal32','_Decimal64','_Generic','_Imaginary','_Noreturn','_Static_assert',
    '_Thread_local'
]
CONDITIONAL_KEYWORDS = ['asm','fortran']
PREPROCESSOR_TOKENS = [
    '#if','#elif','#else','#endif','#ifdef','#ifndef','#elifdef','#elifndef',
    '#define','#undef','#include','#embed','#line','#error','#warning','#pragma',
    'defined','__has_include','__has_embed','__has_c_attribute','_Pragma'
]
C23_HEADERS = [
    'assert.h','complex.h','ctype.h','errno.h','fenv.h','float.h','inttypes.h',
    'iso646.h','limits.h','locale.h','math.h','setjmp.h','signal.h','stdalign.h',
    'stdarg.h','stdatomic.h','stdbit.h','stdbool.h','stdckdint.h','stddef.h',
    'stdint.h','stdio.h','stdlib.h','stdnoreturn.h','string.h','tgmath.h',
    'threads.h','time.h','uchar.h','wchar.h','wctype.h'
]
OPTIONAL_UMBRELLA_HEADERS = {'stdatomic.h','threads.h','uchar.h','stdbit.h','stdckdint.h'}

# Historical knowledge is deliberately retained. This timeline is original
# project prose informed by public C history/reference material; it is used by
# both the HTML manual and the self-contained CLI history guide.
HISTORY_TIMELINE = [
    ('1969–1973', 'B → NB → C', 'Η οικογένεια που οδήγησε στη C γεννήθηκε μέσα στην ανάπτυξη του Unix. Ως το 1972 το όνομα C είχε καθιερωθεί και ως το 1973 μεγάλο μέρος του Unix είχε ξαναγραφτεί στη γλώσσα.'),
    ('1978', 'K&R C', 'Η πρώτη έκδοση του The C Programming Language κατέγραψε τη de-facto γλώσσα πριν υπάρξει ISO/ANSI standard. Παλαιός κώδικας μπορεί ακόμη να φέρει συνήθειες αυτής της εποχής.'),
    ('1989 / 1990', 'C89 / C90', 'Το ANSI C89 τυποποίησε τη γλώσσα και το ISO υιοθέτησε ουσιαστικά το ίδιο πρότυπο ως C90. Εδώ σταθεροποιούνται πολλά από τα interfaces που θεωρούμε σήμερα «κλασική C».'),
    ('1995', 'C95 amendment', 'Η τροποποίηση του C90 διεύρυνε σημαντικά την υποστήριξη wide/multibyte χαρακτήρων και πρόσθεσε μεταξύ άλλων το <wchar.h>, το <wctype.h> και το <iso646.h>.'),
    ('1999', 'C99', 'Μεγάλη αναθεώρηση: νέα αριθμητικά/γλωσσικά εργαλεία, bool μέσω <stdbool.h>, complex arithmetic, inline, // comments, variable-length arrays και πολλές library επεκτάσεις.'),
    ('2011', 'C11', 'Προστέθηκαν memory model και atomics/threads, _Generic, alignment facilities, _Noreturn/static assertions, Unicode character types και άλλα σύγχρονα εργαλεία συστημάτων.'),
    ('2018', 'C17', 'Μικρότερη αναθεώρηση που κυρίως ενσωμάτωσε διορθώσεις defect reports. Το Ελληνικά-C το κρατά ως default target λόγω της ευρείας σημερινής φορητότητας.'),
    ('2024 (γνωστό ως C23)', 'C23 / ISO/IEC 9899:2024', 'Η έκδοση που σχεδιάστηκε ως C23 δημοσιεύθηκε ως ISO/IEC 9899:2024. Προσθέτει νέες λέξεις-κλειδιά και headers, κάνει αρκετές παλιές macro-γέφυρες περιττές και ορίζει __STDC_VERSION__ ως 202311L.'),
]

HISTORICAL_NOTES = [
    ('<stdbool.h>', 'C99 → C23', 'Στο C99–C17 τα bool/true/false ήταν convenience macros. Στο C23 είναι γλωσσικές ορθογραφίες και τα παλιά macros αφαιρέθηκαν· το compatibility macro __bool_true_false_are_defined παραμένει deprecated.'),
    ('<stdalign.h>', 'C11 → C23', 'Στο C11/C17 έδινε alignas/alignof macros πάνω από _Alignas/_Alignof. Στο C23 alignas/alignof είναι keywords, οπότε τα τέσσερα compatibility macros αφαιρέθηκαν από το primary surface.'),
    ('<stdnoreturn.h>', 'C11 → C23', 'Το noreturn macro επεκτείνεται σε _Noreturn. Το header και τα _Noreturn spellings είναι deprecated στο C23 υπέρ του attribute [[noreturn]].'),
    ('<iso646.h>', 'C95+', 'Διατηρεί εναλλακτικές λεκτικές γραφές όπως and/or/not/bitand για ιστορικά character-set προβλήματα. Η ύπαρξή του είναι χρήσιμη ιστορική γνώση ακόμη κι αν σύγχρονα πληκτρολόγια δεν τη χρειάζονται.'),
    ('gets', 'C90/C99 → removed C11', 'Η gets ήταν επικίνδυνη επειδή δεν μπορούσε να περιορίσει το input buffer. Αφαιρέθηκε από το C11. Η αναφορά πρέπει να θυμίζει παλιό source χωρίς να την προτείνει.'),
    ('old-style functions', 'K&R/C90 compatibility → removed C23', 'Οι παλιές function declarations/definitions χωρίς prototypes επιβίωσαν για δεκαετίες για συμβατότητα αλλά αφαιρέθηκαν στο C23. Παλαιός κώδικας εξακολουθεί να τις περιέχει.'),
]

# Primary public C23 symbols for headers whose coverage is audited symbol-by-symbol.
# Optional Annex K bounds-checking interfaces and conditionally enabled IEC 60559
# extension families are tracked separately and do not count against this primary set.
HEADER_MANIFESTS = {
    'ctype.h': [
        'isalnum','isalpha','isblank','iscntrl','isdigit','isgraph','islower','isprint',
        'ispunct','isspace','isupper','isxdigit','tolower','toupper'
    ],
    'string.h': [
        'NULL','size_t','memcpy','memccpy','memmove','strcpy','strncpy','strdup','strndup',
        'strcat','strncat','memcmp','strcmp','strcoll','strncmp','strxfrm','memchr','strchr',
        'strcspn','strpbrk','strrchr','strspn','strstr','strtok','memset','memset_explicit',
        'strerror','strlen','__STDC_VERSION_STRING_H__'
    ],
    'stdio.h': [
        'FILE','fpos_t','size_t','NULL','stdin','stdout','stderr','remove','rename','tmpfile',
        'tmpnam','fclose','fflush','fopen','freopen','setbuf','setvbuf','printf','fprintf',
        'sprintf','snprintf','scanf','fscanf','sscanf','vprintf','vfprintf','vsprintf',
        'vsnprintf','vscanf','vfscanf','vsscanf','fgetc','fgets','fputc','fputs','getc',
        'getchar','putc','putchar','puts','ungetc','fread','fwrite','fgetpos','fseek','fsetpos',
        'ftell','rewind','clearerr','feof','ferror','perror','EOF','FOPEN_MAX','FILENAME_MAX',
        'BUFSIZ','_IOFBF','_IOLBF','_IONBF','SEEK_SET','SEEK_CUR','SEEK_END','TMP_MAX','L_tmpnam',
        '_PRINTF_NAN_LEN_MAX','__STDC_VERSION_STDIO_H__'
    ],
    'stdlib.h': [
        'div_t','ldiv_t','lldiv_t','size_t','wchar_t','NULL','EXIT_FAILURE','EXIT_SUCCESS',
        'MB_CUR_MAX','RAND_MAX','atof','atoi','atol','atoll','strfromd','strfromf','strfroml',
        'strtod','strtof','strtold','strtol','strtoll','strtoul','strtoull','rand','srand',
        'aligned_alloc','calloc','free','free_sized','free_aligned_sized','malloc','realloc',
        'abort','atexit','at_quick_exit','exit','_Exit','getenv','quick_exit','system','bsearch',
        'qsort','abs','labs','llabs','div','ldiv','lldiv','mblen','mbtowc','wctomb','mbstowcs',
        'wcstombs','memalignment','__STDC_VERSION_STDLIB_H__'
    ],
}

# v0.7 audited primary surfaces. These manifests intentionally omit Annex K
# and conditionally enabled IEC 60559 extension families, while including the
# ordinary public C23 names a learner encounters in each header.
_STDINT_WIDTHS = (8,16,32,64)
HEADER_MANIFESTS['stdint.h'] = (
    [f'{stem}{n}_t' for n in _STDINT_WIDTHS for stem in ('int','uint','int_fast','uint_fast','int_least','uint_least')]
    + ['intmax_t','uintmax_t','intptr_t','uintptr_t']
    + [f'INT{n}_{s}' for n in _STDINT_WIDTHS for s in ('MIN','MAX','WIDTH')]
    + [f'UINT{n}_{s}' for n in _STDINT_WIDTHS for s in ('MAX','WIDTH')]
    + [f'INT_FAST{n}_{s}' for n in _STDINT_WIDTHS for s in ('MIN','MAX','WIDTH')]
    + [f'UINT_FAST{n}_{s}' for n in _STDINT_WIDTHS for s in ('MAX','WIDTH')]
    + [f'INT_LEAST{n}_{s}' for n in _STDINT_WIDTHS for s in ('MIN','MAX','WIDTH')]
    + [f'UINT_LEAST{n}_{s}' for n in _STDINT_WIDTHS for s in ('MAX','WIDTH')]
    + ['INTMAX_MIN','INTMAX_MAX','INTMAX_WIDTH','UINTMAX_MAX','UINTMAX_WIDTH',
       'INTPTR_MIN','INTPTR_MAX','INTPTR_WIDTH','UINTPTR_MAX','UINTPTR_WIDTH',
       'PTRDIFF_MIN','PTRDIFF_MAX','PTRDIFF_WIDTH','SIZE_MAX','SIZE_WIDTH',
       'SIG_ATOMIC_MIN','SIG_ATOMIC_MAX','SIG_ATOMIC_WIDTH','WCHAR_MIN','WCHAR_MAX','WCHAR_WIDTH',
       'WINT_MIN','WINT_MAX','WINT_WIDTH']
    + [f'INT{n}_C' for n in _STDINT_WIDTHS] + [f'UINT{n}_C' for n in _STDINT_WIDTHS]
    + ['INTMAX_C','UINTMAX_C','__STDC_VERSION_STDINT_H__']
)
_INT_FAMILIES = ('8','16','32','64','LEAST8','LEAST16','LEAST32','LEAST64','FAST8','FAST16','FAST32','FAST64','MAX','PTR')
HEADER_MANIFESTS['inttypes.h'] = (
    ['__STDC_VERSION_INTTYPES_H__','imaxdiv_t','imaxabs','imaxdiv','strtoimax','strtoumax','wcstoimax','wcstoumax']
    + [f'PRI{s}{fam}' for fam in _INT_FAMILIES for s in ('d','i','o','u','x','X','b')]
    + [f'SCN{s}{fam}' for fam in _INT_FAMILIES for s in ('d','i','o','u','x','b')]
)
HEADER_MANIFESTS['time.h'] = [
    'NULL','CLOCKS_PER_SEC','TIME_UTC','clock_t','size_t','time_t','timespec','tm',
    'clock','difftime','mktime','timegm','time','timespec_get','timespec_getres',
    'asctime','ctime','gmtime','gmtime_r','localtime','localtime_r','strftime',
    'TIME_MONOTONIC','TIME_ACTIVE','TIME_THREAD_ACTIVE','__STDC_VERSION_TIME_H__'
]
HEADER_MANIFESTS['uchar.h'] = [
    'mbstate_t','size_t','char8_t','char16_t','char32_t','mbrtoc8','c8rtomb',
    'mbrtoc16','c16rtomb','mbrtoc32','c32rtomb','__STDC_VERSION_UCHAR_H__'
]
HEADER_MANIFESTS['wctype.h'] = [
    'wctrans_t','wctype_t','wint_t','WEOF','iswalnum','iswalpha','iswblank','iswcntrl',
    'iswdigit','iswgraph','iswlower','iswprint','iswpunct','iswspace','iswupper','iswxdigit',
    'iswctype','wctype','towlower','towupper','towctrans','wctrans'
]

# v0.8 numerical-section audits. complex.h covers the ordinary C99 complex
# families and precision variants. fenv.h includes the C23 mode-state additions.
_COMPLEX_BASE = ('cacos','cacosh','casin','casinh','catan','catanh','ccos','ccosh','csin','csinh','ctan','ctanh','cexp','clog','cabs','cpow','csqrt','carg','cimag','conj','cproj','creal')
HEADER_MANIFESTS['complex.h'] = (
    ['__STDC_VERSION_COMPLEX_H__','complex','I','_Complex_I','CMPLX','CMPLXF','CMPLXL']
    + [name+suf for name in _COMPLEX_BASE for suf in ('','f','l')]
)
HEADER_MANIFESTS['float.h'] = [
    '__STDC_VERSION_FLOAT_H__','FLT_ROUNDS','FLT_EVAL_METHOD','FLT_HAS_SUBNORM','DBL_HAS_SUBNORM','LDBL_HAS_SUBNORM',
    'FLT_RADIX','FLT_MANT_DIG','DBL_MANT_DIG','LDBL_MANT_DIG','FLT_DECIMAL_DIG','DBL_DECIMAL_DIG','LDBL_DECIMAL_DIG',
    'DECIMAL_DIG','FLT_DIG','DBL_DIG','LDBL_DIG','FLT_MIN_EXP','DBL_MIN_EXP','LDBL_MIN_EXP',
    'FLT_MIN_10_EXP','DBL_MIN_10_EXP','LDBL_MIN_10_EXP','FLT_MAX_EXP','DBL_MAX_EXP','LDBL_MAX_EXP',
    'FLT_MAX_10_EXP','DBL_MAX_10_EXP','LDBL_MAX_10_EXP','FLT_MAX','DBL_MAX','LDBL_MAX',
    'FLT_EPSILON','DBL_EPSILON','LDBL_EPSILON','FLT_MIN','DBL_MIN','LDBL_MIN',
    'FLT_TRUE_MIN','DBL_TRUE_MIN','LDBL_TRUE_MIN','INFINITY','NAN','FLT_SNAN','DBL_SNAN','LDBL_SNAN'
]
HEADER_MANIFESTS['fenv.h'] = [
    'fenv_t','fexcept_t','femode_t','FE_ALL_EXCEPT','FE_DIVBYZERO','FE_INEXACT','FE_INVALID',
    'FE_OVERFLOW','FE_UNDERFLOW','FE_DOWNWARD','FE_TONEAREST','FE_TOWARDZERO','FE_UPWARD',
    'FE_DFL_ENV','FE_DFL_MODE','feclearexcept','fegetexceptflag','feraiseexcept','fesetexceptflag',
    'fetestexcept','fegetround','fesetround','fegetenv','feholdexcept','fesetenv','feupdateenv',
    'fegetmode','fesetmode','__STDC_VERSION_FENV_H__'
]
HEADER_MANIFESTS['wchar.h'] = [
    '__STDC_VERSION_WCHAR_H__','wchar_t','size_t','mbstate_t','wint_t','tm','MB_UTF16','MB_UTF32','MB_UTF8',
    'NULL','WCHAR_MAX','WCHAR_MIN','WCHAR_UTF16','WCHAR_UTF32','WCHAR_UTF8','WCHAR_WIDTH','WEOF',
    'fwprintf','fwscanf','swprintf','swscanf','vfwprintf','vfwscanf','vswprintf','vswscanf','vwprintf','vwscanf','wprintf','wscanf',
    'fgetwc','fgetws','fputwc','fputws','fwide','getwc','getwchar','putwc','putwchar','ungetwc',
    'wcstod','wcstof','wcstold','wcstol','wcstoll','wcstoul','wcstoull','wcscpy','wcsncpy','wmemcpy','wmemmove','wcscat','wcsncat',
    'wcscmp','wcscoll','wcsncmp','wcsxfrm','wmemcmp','wcschr','wcscspn','wcspbrk','wcsrchr','wcsspn','wcsstr','wcstok','wmemchr',
    'wcslen','wmemset','wcsftime','btowc','wctob','mbsinit','mbrlen','mbrtowc','wcrtomb','mbsrtowcs','wcsrtombs'
]

# v0.10 standards-facing audit manifests. These are fixed factual symbol lists,
# intentionally independent from docs/catalog.json so a missing catalog entry is
# detected rather than silently shrinking the audit. The primary math.h list is
# the non-decimal C23 Annex B.11 surface; opt-in IEC 60559 BFP functions are
# tracked separately.
HEADER_MANIFESTS['math.h'] = ['acos',
 'acosh',
 'asin',
 'asinh',
 'atan',
 'atan2',
 'atanh',
 'cbrt',
 'ceil',
 'copysign',
 'cos',
 'cosh',
 'double_t',
 'erf',
 'erfc',
 'exp',
 'exp2',
 'expm1',
 'fabs',
 'fdim',
 'float_t',
 'floor',
 'fma',
 'fmax',
 'fmin',
 'fmod',
 'FP_INFINITE',
 'FP_NAN',
 'FP_NORMAL',
 'FP_SUBNORMAL',
 'FP_ZERO',
 'fpclassify',
 'frexp',
 'HUGE_VAL',
 'HUGE_VALF',
 'HUGE_VALL',
 'hypot',
 'ilogb',
 'INFINITY',
 'isfinite',
 'isgreater',
 'isgreaterequal',
 'isinf',
 'isless',
 'islessequal',
 'islessgreater',
 'isnan',
 'isnormal',
 'isunordered',
 'ldexp',
 'lgamma',
 'log',
 'log10',
 'log1p',
 'log2',
 'logb',
 'modf',
 'nan',
 'NAN',
 'nearbyint',
 'nextafter',
 'nextdown',
 'nexttoward',
 'nextup',
 'pow',
 'remainder',
 'remquo',
 'rint',
 'round',
 'scalbn',
 'signbit',
 'sin',
 'sinh',
 'sqrt',
 'tan',
 'tanh',
 'tgamma',
 'trunc',
 'math_errhandling',
 'MATH_ERRNO',
 'MATH_ERREXCEPT',
 '__STDC_VERSION_MATH_H__',
 'lround',
 'llround',
 'lrint',
 'llrint',
 'scalbln',
 'acosf',
 'acosl',
 'acoshf',
 'acoshl',
 'asinf',
 'asinl',
 'asinhf',
 'asinhl',
 'atanf',
 'atanl',
 'atan2f',
 'atan2l',
 'atanhf',
 'atanhl',
 'cbrtf',
 'cbrtl',
 'ceilf',
 'ceill',
 'copysignf',
 'copysignl',
 'cosf',
 'cosl',
 'coshf',
 'coshl',
 'erff',
 'erfl',
 'erfcf',
 'erfcl',
 'expf',
 'expl',
 'exp2f',
 'exp2l',
 'expm1f',
 'expm1l',
 'fabsf',
 'fabsl',
 'fdimf',
 'fdiml',
 'floorf',
 'floorl',
 'fmaf',
 'fmal',
 'fmaxf',
 'fmaxl',
 'fminf',
 'fminl',
 'fmodf',
 'fmodl',
 'frexpf',
 'frexpl',
 'hypotf',
 'hypotl',
 'ilogbf',
 'ilogbl',
 'ldexpf',
 'ldexpl',
 'lgammaf',
 'lgammal',
 'logf',
 'logl',
 'log10f',
 'log10l',
 'log1pf',
 'log1pl',
 'log2f',
 'log2l',
 'logbf',
 'logbl',
 'modff',
 'modfl',
 'nanf',
 'nanl',
 'nearbyintf',
 'nearbyintl',
 'nextafterf',
 'nextafterl',
 'nexttowardf',
 'nexttowardl',
 'nextupf',
 'nextupl',
 'nextdownf',
 'nextdownl',
 'powf',
 'powl',
 'remainderf',
 'remainderl',
 'remquof',
 'remquol',
 'rintf',
 'rintl',
 'roundf',
 'roundl',
 'scalbnf',
 'scalbnl',
 'scalblnf',
 'scalblnl',
 'sinf',
 'sinl',
 'sinhf',
 'sinhl',
 'sqrtf',
 'sqrtl',
 'tanf',
 'tanl',
 'tanhf',
 'tanhl',
 'tgammaf',
 'tgammal',
 'truncf',
 'truncl',
 'lroundf',
 'lroundl',
 'llroundf',
 'llroundl',
 'lrintf',
 'lrintl',
 'llrintf',
 'llrintl',
 'exp10',
 'exp10f',
 'exp10l',
 'exp10m1',
 'exp10m1f',
 'exp10m1l',
 'exp2m1',
 'exp2m1f',
 'exp2m1l',
 'log10p1',
 'log10p1f',
 'log10p1l',
 'log2p1',
 'log2p1f',
 'log2p1l',
 'rootn',
 'rootnf',
 'rootnl',
 'fmaximum',
 'fmaximumf',
 'fmaximuml',
 'fminimum',
 'fminimumf',
 'fminimuml',
 'fmaximum_mag',
 'fmaximum_magf',
 'fmaximum_magl',
 'fminimum_mag',
 'fminimum_magf',
 'fminimum_magl',
 'fmaximum_num',
 'fmaximum_numf',
 'fmaximum_numl',
 'fminimum_num',
 'fminimum_numf',
 'fminimum_numl',
 'fmaximum_mag_num',
 'fmaximum_mag_numf',
 'fmaximum_mag_numl',
 'fminimum_mag_num',
 'fminimum_mag_numf',
 'fminimum_mag_numl',
 'FP_INT_UPWARD',
 'FP_INT_DOWNWARD',
 'FP_INT_TOWARDZERO',
 'FP_INT_TONEARESTFROMZERO',
 'FP_INT_TONEAREST',
 'FP_FAST_FMA',
 'FP_FAST_FMAF',
 'FP_FAST_FMAL',
 'FP_FAST_FADD',
 'FP_FAST_FADDL',
 'FP_FAST_DADDL',
 'FP_FAST_FSUB',
 'FP_FAST_FSUBL',
 'FP_FAST_DSUBL',
 'FP_FAST_FMUL',
 'FP_FAST_FMULL',
 'FP_FAST_DMULL',
 'FP_FAST_FDIV',
 'FP_FAST_FDIVL',
 'FP_FAST_DDIVL',
 'FP_FAST_FSQRT',
 'FP_FAST_FSQRTL',
 'FP_FAST_DSQRTL',
 'FP_FAST_FFMA',
 'FP_FAST_FFMAL',
 'FP_FAST_DFMAL',
 'FP_ILOGB0',
 'FP_ILOGBNAN',
 'FP_LLOGB0',
 'FP_LLOGBNAN',
 '#pragma STDC FP_CONTRACT',
 'iscanonical',
 'issignaling',
 'issubnormal',
 'iszero',
 'acospi',
 'acospif',
 'acospil',
 'asinpi',
 'asinpif',
 'asinpil',
 'atanpi',
 'atanpif',
 'atanpil',
 'atan2pi',
 'atan2pif',
 'atan2pil',
 'cospi',
 'cospif',
 'cospil',
 'sinpi',
 'sinpif',
 'sinpil',
 'tanpi',
 'tanpif',
 'tanpil',
 'llogb',
 'llogbf',
 'llogbl',
 'logp1',
 'logp1f',
 'logp1l',
 'compoundn',
 'compoundnf',
 'compoundnl',
 'pown',
 'pownf',
 'pownl',
 'powr',
 'powrf',
 'powrl',
 'rsqrt',
 'rsqrtf',
 'rsqrtl',
 'roundeven',
 'roundevenf',
 'roundevenl',
 'fromfp',
 'fromfpf',
 'fromfpl',
 'ufromfp',
 'ufromfpf',
 'ufromfpl',
 'fromfpx',
 'fromfpxf',
 'fromfpxl',
 'ufromfpx',
 'ufromfpxf',
 'ufromfpxl',
 'canonicalize',
 'canonicalizef',
 'canonicalizel',
 'fadd',
 'faddl',
 'daddl',
 'fsub',
 'fsubl',
 'dsubl',
 'fmul',
 'fmull',
 'dmull',
 'fdiv',
 'fdivl',
 'ddivl',
 'ffma',
 'ffmal',
 'dfmal',
 'fsqrt',
 'fsqrtl',
 'dsqrtl',
 'iseqsig']
HEADER_MANIFESTS['limits.h'] = ['__STDC_VERSION_LIMITS_H__',
 'BITINT_MAXWIDTH',
 'BOOL_WIDTH',
 'CHAR_BIT',
 'CHAR_WIDTH',
 'SCHAR_WIDTH',
 'UCHAR_WIDTH',
 'SHRT_WIDTH',
 'USHRT_WIDTH',
 'INT_WIDTH',
 'UINT_WIDTH',
 'LONG_WIDTH',
 'ULONG_WIDTH',
 'LLONG_WIDTH',
 'ULLONG_WIDTH',
 'BOOL_MAX',
 'SCHAR_MIN',
 'SCHAR_MAX',
 'UCHAR_MAX',
 'CHAR_MIN',
 'CHAR_MAX',
 'MB_LEN_MAX',
 'SHRT_MIN',
 'SHRT_MAX',
 'USHRT_MAX',
 'INT_MIN',
 'INT_MAX',
 'UINT_MAX',
 'LONG_MIN',
 'LONG_MAX',
 'ULONG_MAX',
 'LLONG_MIN',
 'LLONG_MAX',
 'ULLONG_MAX']
HEADER_MANIFESTS['stddef.h'] = ['nullptr_t',
 'ptrdiff_t',
 'size_t',
 'max_align_t',
 'wchar_t',
 'NULL',
 '__STDC_VERSION_STDDEF_H__',
 'offsetof',
 'unreachable']
HEADER_MANIFESTS['float.h'] = ['__STDC_VERSION_FLOAT_H__',
 'FLT_ROUNDS',
 'FLT_EVAL_METHOD',
 'FLT_HAS_SUBNORM',
 'DBL_HAS_SUBNORM',
 'LDBL_HAS_SUBNORM',
 'FLT_RADIX',
 'FLT_MANT_DIG',
 'DBL_MANT_DIG',
 'LDBL_MANT_DIG',
 'FLT_DECIMAL_DIG',
 'DBL_DECIMAL_DIG',
 'LDBL_DECIMAL_DIG',
 'DECIMAL_DIG',
 'FLT_IS_IEC_60559',
 'DBL_IS_IEC_60559',
 'LDBL_IS_IEC_60559',
 'FLT_DIG',
 'DBL_DIG',
 'LDBL_DIG',
 'FLT_MIN_EXP',
 'DBL_MIN_EXP',
 'LDBL_MIN_EXP',
 'FLT_MIN_10_EXP',
 'DBL_MIN_10_EXP',
 'LDBL_MIN_10_EXP',
 'FLT_MAX_EXP',
 'DBL_MAX_EXP',
 'LDBL_MAX_EXP',
 'FLT_MAX_10_EXP',
 'DBL_MAX_10_EXP',
 'LDBL_MAX_10_EXP',
 'FLT_MAX',
 'DBL_MAX',
 'LDBL_MAX',
 'FLT_NORM_MAX',
 'DBL_NORM_MAX',
 'LDBL_NORM_MAX',
 'FLT_EPSILON',
 'DBL_EPSILON',
 'LDBL_EPSILON',
 'FLT_MIN',
 'DBL_MIN',
 'LDBL_MIN',
 'FLT_SNAN',
 'DBL_SNAN',
 'LDBL_SNAN',
 'FLT_TRUE_MIN',
 'DBL_TRUE_MIN',
 'LDBL_TRUE_MIN',
 'INFINITY',
 'NAN']
HEADER_MANIFESTS['fenv.h'] = ['fenv_t',
 'fexcept_t',
 'femode_t',
 'FE_DFL_MODE',
 'FE_DIVBYZERO',
 'FE_INEXACT',
 'FE_INVALID',
 'FE_OVERFLOW',
 'FE_UNDERFLOW',
 'FE_ALL_EXCEPT',
 'FE_DOWNWARD',
 'FE_TONEAREST',
 'FE_TONEARESTFROMZERO',
 'FE_TOWARDZERO',
 'FE_UPWARD',
 'FE_DFL_ENV',
 '__STDC_VERSION_FENV_H__',
 '#pragma STDC FENV_ACCESS',
 '#pragma STDC FENV_ROUND',
 '#pragma STDC FENV_ROUND FE_DYNAMIC',
 'feclearexcept',
 'fegetexceptflag',
 'feraiseexcept',
 'fesetexcept',
 'fesetexceptflag',
 'fetestexceptflag',
 'fetestexcept',
 'fegetmode',
 'fegetround',
 'fesetmode',
 'fesetround',
 'fegetenv',
 'feholdexcept',
 'fesetenv',
 'feupdateenv']


HEADER_MANIFESTS['assert.h'] = ['__STDC_VERSION_ASSERT_H__','assert']

# v0.11 remaining core-library audits. These continue the same rule used by
# earlier manifests: top-level standardized names are audited independently
# from catalog contents. Struct members are documented as teaching material
# when useful, but are not silently mixed into the top-level symbol count.
HEADER_MANIFESTS['errno.h'] = ['errno','EDOM','EILSEQ','ERANGE']

HEADER_MANIFESTS['locale.h'] = [
    'lconv','NULL','LC_ALL','LC_COLLATE','LC_CTYPE','LC_MONETARY','LC_NUMERIC','LC_TIME',
    'setlocale','localeconv'
]
HEADER_MANIFESTS['signal.h'] = [
    'sig_atomic_t','SIG_DFL','SIG_ERR','SIG_IGN','SIGABRT','SIGFPE','SIGILL','SIGINT',
    'SIGSEGV','SIGTERM','signal','raise'
]
HEADER_MANIFESTS['setjmp.h'] = [
    '__STDC_VERSION_SETJMP_H__','jmp_buf','setjmp','longjmp'
]
HEADER_MANIFESTS['stdarg.h'] = [
    '__STDC_VERSION_STDARG_H__','va_list','va_start','va_arg','va_copy','va_end'
]
HEADER_MANIFESTS['stdckdint.h'] = [
    '__STDC_VERSION_STDCKDINT_H__','ckd_add','ckd_sub','ckd_mul'
]

_STDBIT_OPS = (
    'leading_zeros','leading_ones','trailing_zeros','trailing_ones',
    'first_leading_zero','first_leading_one','first_trailing_zero','first_trailing_one',
    'count_zeros','count_ones','has_single_bit','bit_width','bit_floor','bit_ceil'
)
_STDBIT_TYPED_SUFFIXES = ('uc','us','ui','ul','ull')
HEADER_MANIFESTS['stdbit.h'] = (
    ['__STDC_VERSION_STDBIT_H__','__STDC_ENDIAN_LITTLE__','__STDC_ENDIAN_BIG__','__STDC_ENDIAN_NATIVE__']
    + [f'stdc_{op}' for op in _STDBIT_OPS]
    + [f'stdc_{op}_{suf}' for op in _STDBIT_OPS for suf in _STDBIT_TYPED_SUFFIXES]
)

HEADER_MANIFESTS['threads.h'] = [
    'ONCE_FLAG_INIT','TSS_DTOR_ITERATIONS',
    'cnd_t','thrd_t','tss_t','mtx_t','tss_dtor_t','thrd_start_t',
    'mtx_plain','mtx_recursive','mtx_timed','once_flag',
    'thrd_busy','thrd_error','thrd_nomem','thrd_success','thrd_timedout',
    'call_once',
    'cnd_broadcast','cnd_destroy','cnd_init','cnd_signal','cnd_timedwait','cnd_wait',
    'mtx_destroy','mtx_init','mtx_lock','mtx_timedlock','mtx_trylock','mtx_unlock',
    'thrd_create','thrd_current','thrd_detach','thrd_equal','thrd_exit','thrd_join','thrd_sleep','thrd_yield',
    'tss_create','tss_delete','tss_get','tss_set'
]

_ATOMIC_LOCK_FREE = [
    'ATOMIC_BOOL_LOCK_FREE','ATOMIC_CHAR_LOCK_FREE','ATOMIC_CHAR8_T_LOCK_FREE',
    'ATOMIC_CHAR16_T_LOCK_FREE','ATOMIC_CHAR32_T_LOCK_FREE','ATOMIC_WCHAR_T_LOCK_FREE',
    'ATOMIC_SHORT_LOCK_FREE','ATOMIC_INT_LOCK_FREE','ATOMIC_LONG_LOCK_FREE',
    'ATOMIC_LLONG_LOCK_FREE','ATOMIC_POINTER_LOCK_FREE'
]
_ATOMIC_TYPES = [
    'atomic_bool','atomic_char','atomic_schar','atomic_uchar','atomic_short','atomic_ushort',
    'atomic_int','atomic_uint','atomic_long','atomic_ulong','atomic_llong','atomic_ullong',
    'atomic_char8_t','atomic_char16_t','atomic_char32_t','atomic_wchar_t',
    'atomic_int_least8_t','atomic_uint_least8_t','atomic_int_least16_t','atomic_uint_least16_t',
    'atomic_int_least32_t','atomic_uint_least32_t','atomic_int_least64_t','atomic_uint_least64_t',
    'atomic_int_fast8_t','atomic_uint_fast8_t','atomic_int_fast16_t','atomic_uint_fast16_t',
    'atomic_int_fast32_t','atomic_uint_fast32_t','atomic_int_fast64_t','atomic_uint_fast64_t',
    'atomic_intptr_t','atomic_uintptr_t','atomic_size_t','atomic_ptrdiff_t','atomic_intmax_t','atomic_uintmax_t'
]
_ATOMIC_OPS = [
    'atomic_init','kill_dependency','atomic_thread_fence','atomic_signal_fence','atomic_is_lock_free',
    'atomic_store','atomic_store_explicit','atomic_load','atomic_load_explicit',
    'atomic_exchange','atomic_exchange_explicit',
    'atomic_compare_exchange_strong','atomic_compare_exchange_strong_explicit',
    'atomic_compare_exchange_weak','atomic_compare_exchange_weak_explicit',
    'atomic_fetch_add','atomic_fetch_add_explicit','atomic_fetch_sub','atomic_fetch_sub_explicit',
    'atomic_fetch_or','atomic_fetch_or_explicit','atomic_fetch_xor','atomic_fetch_xor_explicit',
    'atomic_fetch_and','atomic_fetch_and_explicit',
    'atomic_flag_test_and_set','atomic_flag_test_and_set_explicit',
    'atomic_flag_clear','atomic_flag_clear_explicit'
]
HEADER_MANIFESTS['stdatomic.h'] = (
    ['__STDC_VERSION_STDATOMIC_H__'] + _ATOMIC_LOCK_FREE + ['ATOMIC_FLAG_INIT']
    + ['memory_order','memory_order_relaxed','memory_order_consume','memory_order_acquire',
       'memory_order_release','memory_order_acq_rel','memory_order_seq_cst','atomic_flag']
    + _ATOMIC_TYPES + _ATOMIC_OPS
)


# v0.12 compatibility/type-generic audits. After these manifests every one of
# the 31 C23 standard headers has an explicit standards-facing primary audit.
# Compatibility profiles are kept separate when C23 removed or deprecated the
# old convenience macros rather than pretending they remain primary C23 API.
HEADER_MANIFESTS['iso646.h'] = [
    'and','and_eq','bitand','bitor','compl','not','not_eq','or','or_eq','xor','xor_eq'
]
HEADER_MANIFESTS['stdbool.h'] = ['__bool_true_false_are_defined']
HEADER_MANIFESTS['stdalign.h'] = []
HEADER_MANIFESTS['stdnoreturn.h'] = ['noreturn']
HEADER_MANIFESTS['tgmath.h'] = ['__STDC_VERSION_TGMATH_H__', 'acos', 'acosh', 'acospi', 'asin', 'asinh', 'asinpi', 'atan', 'atan2', 'atan2pi', 'atanh', 'atanpi', 'cbrt', 'ceil', 'compoundn', 'copysign', 'cos', 'cosh', 'cospi', 'dadd', 'ddiv', 'dfma', 'dmul', 'dsqrt', 'dsub', 'erf', 'erfc', 'exp', 'exp10', 'exp10m1', 'exp2', 'exp2m1', 'expm1', 'fabs', 'fadd', 'fdim', 'fdiv', 'ffma', 'floor', 'fma', 'fmax', 'fmaximum', 'fmaximum_mag', 'fmaximum_mag_num', 'fmaximum_num', 'fmin', 'fminimum', 'fminimum_mag', 'fminimum_mag_num', 'fminimum_num', 'fmod', 'fmul', 'frexp', 'fromfp', 'fromfpx', 'fsqrt', 'fsub', 'hypot', 'ilogb', 'ldexp', 'lgamma', 'llogb', 'llrint', 'llround', 'log', 'log10', 'log10p1', 'log1p', 'log2', 'log2p1', 'logb', 'logp1', 'lrint', 'lround', 'nearbyint', 'nextafter', 'nextdown', 'nexttoward', 'nextup', 'pow', 'pown', 'powr', 'remainder', 'remquo', 'rint', 'rootn', 'round', 'roundeven', 'rsqrt', 'scalbln', 'scalbn', 'sin', 'sinh', 'sinpi', 'sqrt', 'tan', 'tanh', 'tanpi', 'tgamma', 'trunc', 'ufromfp', 'ufromfpx']

CONDITIONAL_HEADER_MANIFESTS = {
    'stdbit.h': {'C2y draft bit rotations (not C23)': [f'stdc_{op}{suf}' for op in ('rotate_left','rotate_right') for suf in ('', '_uc','_us','_ui','_ul','_ull')]},
    'string.h': {'POSIX extension (not ISO C23)': ['strnlen']},
    'wchar.h': {'POSIX extension (not ISO C23)': ['wcsnlen']},
    'stdatomic.h': {
        'historical C11-C17 ATOMIC_VAR_INIT (deprecated C17, removed C23)': ['ATOMIC_VAR_INIT'],
    },
    'stdbool.h': {
        'legacy C99-C17 bool/true/false macros (removed as macros in C23)': ['bool','true','false'],
    },
    'stdalign.h': {
        'legacy C11-C17 alignment convenience macros (removed in C23)': ['alignas','alignof','__alignas_is_defined','__alignof_is_defined'],
    },
    'tgmath.h': {
        'complex generic macros when complex arithmetic is supported': ['carg','cimag','conj','cproj','creal'],
        'IEC 60559 decimal floating-point profile (__STDC_IEC_60559_DFP__)': [
            'd32add','d32div','d32fma','d32mul','d32sqrt','d32sub',
            'd64add','d64div','d64fma','d64mul','d64sqrt','d64sub',
            'llquantexp','quantize','quantum','samequantum'
        ],
    },
    'inttypes.h': {
        'optional uppercase binary printf format (%B / PRIB*)': [f'PRIB{fam}' for fam in _INT_FAMILIES],
    },
    'math.h': {
        'IEC 60559 BFP opt-in (__STDC_WANT_IEC_60559_EXT__)': ['totalorder',
 'totalorderf',
 'totalorderl',
 'totalordermag',
 'totalordermagf',
 'totalordermagl',
 'getpayload',
 'getpayloadf',
 'getpayloadl',
 'setpayload',
 'setpayloadf',
 'setpayloadl',
 'setpayloadsig',
 'setpayloadsigf',
 'setpayloadsigl'],
    },
}

# Standards-evolution audit. This is intentionally distinct from the current
# C23 symbol/header surface audit above: it records how the language changed
# between published editions instead of only asking what exists today.
# Edition-level source: ISO/IEC 9899:2024 Annex M (N3220).
# C17 corrections source: WG14 N2243, summary rows whose status is C17.
# Historical profiles before C11. K&R is deliberately descriptive rather than
# pretending to be an ISO edition. C89/C90 are the same ANSI/ISO language
# generation; C95 is ISO C90 + Amendment 1; C99 is the second ISO edition.
KNR_PROFILE_NOTES = [
    'pre-standard Kernighan & Ritchie C dialect family; no ISO conformance mode exists',
    'traditional identifier-list function definitions and declarations',
    'implicit int and implicit function declarations were common',
    'no const, enum, signed, void, or volatile keywords in the original K&R language',
    'compiler support is necessarily compatibility/emulation rather than exact standard conformance',
]

C89_PROFILE_NOTES = [
    'first ANSI C standard: ANSI X3.159-1989',
    'introduced the standardized prototype/type-checking model and ANSI library baseline',
    'added const, enum, signed, void, and volatile to the standardized language',
    'serves as the US-origin baseline that was internationally adopted as ISO C90',
]

C90_PROFILE_NOTES = [
    'first ISO C edition: ISO/IEC 9899:1990, derived from ANSI C89',
    'language generation is effectively the C89/ANSI C baseline rather than a new feature wave',
    'Technical Corrigendum 1 (1994) and Technical Corrigendum 2 (1996) form correction layers',
]

C95_EDITION_CHANGES = [
    '__STDC_VERSION__ version-identification macro',
    'restricted character set support via digraphs and <iso646.h>',
    'wide-character library additions in <wchar.h> and <wctype.h>',
]

C99_EDITION_CHANGES = [
    'restricted character set support via digraphs and <iso646.h>',
    'wide character library <wchar.h> and <wctype.h>',
    'more precise aliasing rules through effective type',
    'restrict type qualifier',
    'variable length arrays',
    'flexible array members',
    'static and type qualifiers in parameter array declarators',
    'complex and imaginary support with <complex.h>',
    'type-generic mathematics with <tgmath.h>',
    'long long integer type',
    'increased minimum translation limits',
    'additional floating-point characteristics',
    'removal of implicit int',
    'reliable integer division semantics',
    'universal character names',
    'extended identifiers',
    'hexadecimal floating constants and %a/%A conversions',
    'compound literals',
    'designated initializers',
    '// line comments',
    'extended integer types and <inttypes.h>/<stdint.h>',
    'removal of implicit function declarations',
    'preprocessor arithmetic in intmax_t/uintmax_t range',
    'mixed declarations and code',
    'block scope for selection and iteration statements',
    'integer constant type rules',
    'integer promotion rules',
    'variadic macros',
    'vscanf family',
    'additional mathematical functions',
    'math_errhandling',
    'floating-point environment <fenv.h>',
    'IEC 60559 floating-point support',
    'trailing comma in enum declarations',
    '%lf conversion accepted by printf',
    'inline functions',
    'snprintf and vsnprintf',
    'boolean type and <stdbool.h>',
    'idempotent type qualifiers',
    'empty macro arguments',
    'structure tag compatibility changes',
    'additional predefined macros',
    '_Pragma operator',
    'standard pragmas',
    '__func__ predefined identifier',
    'va_copy',
    'additional strftime conversion specifiers',
    'language-independent arithmetic annex',
    'deprecation of ungetc at the start of a binary file',
    'removal of deprecation for aliased array parameters',
    'array-to-pointer conversion no longer restricted to lvalues',
    'relaxed aggregate and union initialization',
    'relaxed portable header-name rules',
    'return-expression consistency',
]

C11_EDITION_CHANGES = [
    'conditional (optional) features',
    'threads, memory sequencing, atomics, and thread storage',
    'additional floating-point characteristic macros',
    'alignment query/specification',
    'Unicode characters and strings',
    'type-generic expressions',
    'static assertions',
    'anonymous structures and unions',
    'no-return functions',
    'macros to create complex numbers',
    'exclusive file opening',
    'removal of gets',
    'aligned_alloc, at_quick_exit, and quick_exit',
    'conditional bounds-checking interfaces',
    'conditional analyzability support',
]

C17_INCORPORATED_DRS = [
    (400, 'realloc with size zero problems'),
    (401, '"happens before" cannot be cyclic'),
    (402, 'memory model coherence is not aligned with C++11'),
    (403, 'malloc() and free() in the memory model'),
    (404, 'joke fragment remains in a footnote'),
    (405, 'mutex specification not aligned with C++11 on total order'),
    (406, 'visible sequences of side effects are redundant'),
    (407, 'SC fences do not restrict modification order enough'),
    (410, 'ilogb inconsistent with lrint/lround'),
    (412, '#elif'),
    (414, 'typos in threads.h'),
    (415, 'missing divide by zero entry in Annex J.2'),
    (416, 'defect regarding tss_t'),
    (417, 'missing entries in Annex J'),
    (419, 'meaning of generic function'),
    (423, 'underspecification for qualified rvalues'),
    (426, 'complex arithmetic ambiguity in G.5.1'),
    (428, 'sprintf-family runtime constraint in Annex K'),
    (429, 'gets_s input discard when s is NULL'),
    (430, 'getenv_s maxsize may be zero'),
    (431, 'atomic_compare_exchange equality of structs'),
    (433, 'constraints for wide character function'),
    (434, 'missing Atomic constraint'),
    (436, 'interpretation of C11 6.8.5#6'),
    (437, 'clock overflow'),
    (438, 'ungetc/ungetwc file position after discarding pushback'),
    (439, 'definition of full expression'),
    (441, 'floating-point review issue 2'),
    (444, 'alignment issues part 1'),
    (445, 'alignment issues part 2'),
    (447, 'Boolean conversion from complex'),
    (448, 'semantics of a # non-directive'),
    (450, 'tmpnam_s clears s[0]'),
    (452, 'effective type in loop invariant'),
    (453, 'atomic flag type and operations'),
    (457, 'ctime_s in Annex K'),
    (458, 'ATOMIC_XXX_LOCK_FREE macros as constant expressions'),
    (459, 'atomic_load missing const qualifier'),
    (460, 'aligned_alloc underspecified'),
    (462, 'objects accessed in signal handlers'),
    (464, 'behavior of the #line directive'),
    (465, 'atomic_is_lock_free inconsistency'),
    (468, 'strncpy_s clobbers buffer past null'),
    (470, 'mtx_trylock may fail spuriously'),
    (471, 'complex math functions cacosh and ctanh'),
    (472, 'complex arithmetic introduction and CMPLX'),
    (473, 'misleading range-error wording'),
    (475, 'Atomic library references to atomic types'),
    (477, 'nan string argument'),
    (480, 'condition-variable spurious wake-ups'),
    (481, 'controlling expression of _Generic'),
    (485, 'ATOMIC_VAR_INIT specification'),
    (487, 'timespec versus tm'),
    (491, 'keywords that match reserved identifiers'),
]

C23_EDITION_CHANGES = [
    'new keywords and compatibility spellings/macros',
    'removed integer-width constraints and non-two-complement signed representations',
    'one-argument static_assert',
    'removed identifier-list (old-style) function definitions',
    'empty function parameter lists mean void',
    'POSIX harmonization',
    'ISO/IEC 60559 floating-point harmonization',
    'DECIMAL_DIG made obsolescent',
    'library header version-test macros',
    'labels before declarations and at the end of compound statements',
    'standard attributes',
    'u8 character prefix',
    'mandated UTF-8/UTF-16/UTF-32 encodings for u8/u/U literals',
    'separate literal and execution encodings',
    'mbrtoc8 and c8rtomb',
    'storage-class specifiers on compound literals',
    'constexpr object definitions and expanded constant expressions',
    'empty-brace initialization',
    'typeof and typeof_unqual',
    'improved tag compatibility',
    '_BitInt bit-precise integer types',
    'wider rules for enumerations without fixed underlying types',
    'fixed underlying types for enumerations',
    'new <stdbit.h> bit/byte utilities',
    'const-preserving library interfaces',
    '#embed',
    'nullptr and nullptr_t',
    '__VA_OPT__ and macro-invocation clarifications',
    'mandated variably modified types (not necessarily VLAs)',
    'unnamed parameters in function definitions',
    'ellipsis-only variadic parameter lists and revised va_start',
    'Unicode identifiers following UAX #31',
    'memset_explicit',
    'memalignment',
    'extended/bit-precise integers may exceed intmax_t/uintmax_t',
    'clarified potentially reserved identifiers',
    'mandated call_once',
    'ptrdiff_t minimum width reduced to at least 16',
    '__has_include',
    'qualifier changes for _Imaginary_I and _Complex_I',
    'qualifier-preserving search macros',
    '@, $, and backtick in source/execution character set',
    'auto type inference for single-object definitions',
    '#elifdef and #elifndef',
    '#warning',
    'binary integer literals and binary formatted I/O',
    'digit separators',
    'removed mixed wide/narrow string-literal concatenation support',
    'additional time bases and timespec_getres',
    'timegm',
    'zero-sized reallocations are undefined behavior',
    'free_sized and free_aligned_sized',
    'unreachable feature',
    'printf/scanf length modifiers for exact/fast-width integer types',
]

C23_REMOVED_GROUPS = [
    'old-style function declarations/definitions',
    "signed integer representations other than two's complement",
    'permission for u/U literals not to be UTF-16/UTF-32',
    'mixed wide string literal concatenation',
    'defined support for realloc with size zero',
    '__alignof_is_defined and __alignas_is_defined',
    'static_assert compatibility macro in <assert.h>',
    'thread_local compatibility macro in <threads.h>',
]

C23_DEPRECATED_GROUPS = [
    '<stdnoreturn.h>',
    'old IEC 60559 feature-test macros',
    '_Noreturn function specifier',
    '_Noreturn attribute token',
    'asctime',
    'ctime',
    'DECIMAL_DIG',
    'INFINITY/DEC_INFINITY/NAN/DEC_NAN definitions in <math.h>',
    '__bool_true_false_are_defined',
]

assert len(C95_EDITION_CHANGES) == 3
assert len(C99_EDITION_CHANGES) == 54
assert len(C11_EDITION_CHANGES) == 15
assert len(C17_INCORPORATED_DRS) == 54
assert len(C23_EDITION_CHANGES) == 54
assert len(C23_REMOVED_GROUPS) == 8
assert len(C23_DEPRECATED_GROUPS) == 9


def load():
    return json.loads(CATALOG_PATH.read_text(encoding='utf-8'))

def load_diagnostics():
    return json.loads(DIAGNOSTICS_PATH.read_text(encoding='utf-8'))

def validate_diagnostics(diag):
    seen=set()
    for r in diag.get('rules',[]):
        rid=r.get('id','')
        if not rid or rid in seen:
            raise ValueError(f'duplicate/missing diagnostic rule id: {rid!r}')
        seen.add(rid)
        if not r.get('patterns') or not r.get('title_el') or not r.get('explanation_el'):
            raise ValueError(f'incomplete diagnostic rule: {rid}')

def validate_catalog(data):
    """Fail the maintainer build on ambiguous generated reference keys."""
    project_version(data)
    validate_shorts(data['entries'])
    paths = [slug(e).casefold() for e in data['entries']]
    if len(set(paths)) != len(paths):
        raise ValueError('Reference filenames collide on a case-insensitive volume')
    for field in ('id','greek','c'):
        seen={}
        for e in data['entries']:
            value=e[field]
            if value in seen:
                raise ValueError(f"duplicate catalog {field}: {value!r} ({seen[value]!r} and {e.get('c')!r})")
            seen[value]=e.get('c')
    for e in data['entries']:
        if not e.get('greek') or not e.get('c') or not e.get('summary_el'):
            raise ValueError(f"incomplete catalog entry: {e.get('id')!r}")

def esc(s): return html.escape(str(s or ''), quote=True)
def inline(s):
    x=esc(s or '')
    return re.sub(r'`([^`]+)`', r'<code>\1</code>', x)
def aliasable(e): return e.get('aliasable', True)
def c_names(e): return [e['c'], *(e.get('c_aliases') or [])]

def guard_for(name): return 'ELLINIKA_C_'+re.sub(r'[^A-Z0-9]+','_',name.upper()).strip('_')
def wrapper_for(header): return 'ellinika_'+header.replace('.h','').replace('-','_')+'.h'

def macro_line(e):
    return f"#define {e['greek']} {e['c']}"

def emit_alias_lines(entries):
    lines=[]
    seen=set()
    for e in entries:
        if not aliasable(e) or e['greek'] in seen: continue
        seen.add(e['greek'])
        lines.append(f"/* {e['c']} — {e['summary_el']} */")
        for g in spellings(e):
            lines.append(f"#define {g} {e['c']}")
        lines.append('')
    return lines

def generate_headers(data):
    inc=ROOT/'include'/'ellinika-c'; inc.mkdir(parents=True, exist_ok=True)
    # Stage beside the destination so each replacement stays on one filesystem.
    # Readers compiling against the previous headers never see a missing or
    # truncated file. Unchanged headers retain their timestamps.
    with tempfile.TemporaryDirectory(dir=inc.parent) as tmp:
        staged = pathlib.Path(tmp)
        write_headers(data, staged)
        names = {p.name for p in staged.iterdir()}
        for name in sorted(names, key=lambda n: n in ('ellinika.h', 'ελληνικά.h')):
            source, target = staged/name, inc/name
            if not target.is_file() or source.read_bytes() != target.read_bytes():
                source.replace(target)
        for old in inc.glob('ellinika_*.h'):
            if old.name not in names and '/* Generated Ελληνικά-C aliases for <'.encode('utf-8') in old.read_bytes():
                old.unlink(missing_ok=True)


def write_headers(data, inc):
    entries=data['entries']

    core=[e for e in entries if aliasable(e) and not e.get('header')]
    guard='ELLINIKA_C_LANGUAGE_H'
    lines=[f'#ifndef {guard}',f'#define {guard}','','/* Generated from docs/catalog.json. */','']
    lines += emit_alias_lines(core)
    lines += [f'#endif /* {guard} */','']
    (inc/'ellinika_language.h').write_text('\n'.join(lines),encoding='utf-8')

    by_header=defaultdict(list)
    for e in entries:
        if aliasable(e) and e.get('header'):
            by_header[e['header']].append(e)

    for h, subset in sorted(by_header.items()):
        filename=wrapper_for(h); guard=guard_for(filename)
        lines=[f'#ifndef {guard}',f'#define {guard}','','/* Generated Ελληνικά-C aliases for <'+h+'>. */',f'#include <{h}>','']
        lines += emit_alias_lines(subset)
        lines += [f'#endif /* {guard} */','']
        (inc/filename).write_text('\n'.join(lines),encoding='utf-8')

    # Compatibility aggregate retained from earlier releases.
    (inc/'ellinika_types.h').write_text('''#ifndef ELLINIKA_C_TYPES_H
#define ELLINIKA_C_TYPES_H
#include "ellinika_stddef.h"
#include "ellinika_stdint.h"
#endif
''',encoding='utf-8')
    (inc/'ellinika_diag.h').write_text('''#ifndef ELLINIKA_C_DIAG_H
#define ELLINIKA_C_DIAG_H
#include "ellinika_assert.h"
#include "ellinika_errno.h"
#endif
''',encoding='utf-8')

    base=[]; optional=[]
    for h in sorted(by_header):
        w=wrapper_for(h)
        if h in {'stddef.h','stdint.h','assert.h','errno.h'}: continue
        (optional if h in OPTIONAL_UMBRELLA_HEADERS else base).append((h,w))
    umbrella=['#ifndef ELLINIKA_C_ELLINIKA_H','#define ELLINIKA_C_ELLINIKA_H','',
              '/* Ελληνικά-C: Greek vocabulary aliases over ISO C. */',
              '#include "ellinika_language.h"','#include "ellinika_types.h"','#include "ellinika_diag.h"']
    for h,w in base: umbrella.append(f'#include "{w}"')
    if optional:
        umbrella += ['','/* Optional/newer facilities are included only when the host has them. */','#if defined(__has_include)']
        for h,w in optional:
            umbrella += [f'#  if __has_include(<{h}>)',f'#    include "{w}"','#  endif']
        umbrella += ['#endif']
    umbrella += ['','#endif /* ELLINIKA_C_ELLINIKA_H */','']
    (inc/'ellinika.h').write_text('\n'.join(umbrella),encoding='utf-8')
    (inc/'ελληνικά.h').write_text('#ifndef ELLINIKA_C_GREEK_UMBRELLA_H\n#define ELLINIKA_C_GREEK_UMBRELLA_H\n#include "ellinika.h"\n#endif\n',encoding='utf-8')


def covered_names(data):
    names=set()
    for e in data['entries']:
        names.update(c_names(e))
    return names

def coverage(data):
    names=covered_names(data)
    pp=set()
    for e in data['entries']:
        if e['category']=='preprocessor': pp.update(c_names(e))
    headers=Counter(e.get('header') for e in data['entries'] if e.get('header'))
    return {
      'keywords': {'total':len(C23_KEYWORDS),'covered':sum(x in names for x in C23_KEYWORDS),'missing':[x for x in C23_KEYWORDS if x not in names]},
      'conditional_keywords': {'total':len(CONDITIONAL_KEYWORDS),'covered':sum(x in names for x in CONDITIONAL_KEYWORDS),'missing':[x for x in CONDITIONAL_KEYWORDS if x not in names]},
      'preprocessor': {'total':len(PREPROCESSOR_TOKENS),'covered':sum(x in pp for x in PREPROCESSOR_TOKENS),'missing':[x for x in PREPROCESSOR_TOKENS if x not in pp]},
      'headers': [{'header':h,'entries':headers.get(h,0)} for h in C23_HEADERS],
      'major_headers': {
          h: {'total':len(symbols),'covered':sum(x in names for x in symbols),'missing':[x for x in symbols if x not in names]}
          for h,symbols in HEADER_MANIFESTS.items()
      },
      'conditional_header_audits': {
          h: {label: {'total':len(symbols),'covered':sum(x in names for x in symbols),'missing':[x for x in symbols if x not in names]}
              for label,symbols in profiles.items()}
          for h,profiles in CONDITIONAL_HEADER_MANIFESTS.items()
      },
      'standard_evolution': {
          'knr': {'profile_notes':len(KNR_PROFILE_NOTES), 'kind':'pre-standard historical profile'},
          'c89': {'profile_notes':len(C89_PROFILE_NOTES), 'kind':'ANSI baseline'},
          'c90': {'profile_notes':len(C90_PROFILE_NOTES), 'kind':'ISO baseline'},
          'c95': {'documented':len(C95_EDITION_CHANGES), 'total':3, 'kind':'C90 Amendment 1'},
          'c99': {'documented':len(C99_EDITION_CHANGES), 'total':54},
          'c11': {'documented':len(C11_EDITION_CHANGES), 'total':15},
          'c17': {'documented':len(C17_INCORPORATED_DRS), 'total':54, 'major_edition_changes':0},
          'c23': {'documented':len(C23_EDITION_CHANGES), 'total':54},
          'c23_lifecycle_removed': {'documented':len(C23_REMOVED_GROUPS), 'total':8},
          'c23_lifecycle_deprecated': {'documented':len(C23_DEPRECATED_GROUPS), 'total':9},
      },
    }

def nav(data, rel=''):
    cats=data['categories']
    core_keys=[k for k in cats if not k.startswith('library/')]
    lib_keys=[k for k in cats if k.startswith('library/')]
    rows=[f'<a class="brand" href="{rel}index.html">Ελληνικά-C</a>',
          f'<a href="{rel}learn.html">Μάθηση C</a>',
          f'<a href="{rel}examples.html">Παραδείγματα</a>',
          f'<a href="{rel}transition.html">Μετάβαση σε C</a>',
          f'<a href="{rel}history.html">Ιστορία C</a>',
          f'<a href="{rel}standards.html">C11 / C17 / C23</a>',
          f'<a href="{rel}features.html">Host features</a>',
          f'<a href="{rel}portability.html">Φορητότητα</a>',
          f'<a href="{rel}platform.html">Platform validation</a>',
          f'<a href="{rel}lint.html">Unicode lint</a>',
          f'<a href="{rel}diagnostics.html">Compiler diagnostics</a>',
          f'<a href="{rel}community.html">Community notes</a>',
          f'<a href="{rel}editor.html">Editors</a>',
          f'<a href="{rel}project.html">Project state</a>',
          f'<a href="{rel}progress.html">Πρόοδος έργου</a>',
          f'<a href="{rel}language.html">Γλώσσα & έννοιες</a>',
          f'<a href="{rel}library.html">Τυπική βιβλιοθήκη</a>',
          f'<a href="{rel}headers.html">Headers</a>',
          f'<a href="{rel}coverage.html">Κάλυψη</a>',
          f'<a href="{rel}search.html">Αναζήτηση <kbd>/</kbd></a>',
          '<div class="nav-heading">Πυρήνας</div>']
    for k in core_keys: rows.append(f'<a href="{rel}legacy.html#{esc(k)}">{esc(cats[k])}</a>')
    rows.append('<div class="nav-heading">Βιβλιοθήκη</div>')
    for k in lib_keys: rows.append(f'<a href="{rel}legacy.html#{esc(k)}">{esc(cats[k])}</a>')
    return '\n'.join(rows)

def page_shell(title, body, data, rel='', toc='', target=''):
    toc_html=f'<nav class="page-toc"><div class="nav-heading">Στη σελίδα</div>{toc}</nav>' if toc else ''
    target_attr=f' data-doc-target="{esc(target)}"' if target else ''
    return f'''<!doctype html>
<html lang="el" data-theme="system"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="color-scheme" content="light dark"><title>{esc(title)} — Ελληνικά-C</title>
<script>try{{const t=localStorage.getItem('ellinika-c-theme')||'system';document.documentElement.dataset.theme=t;}}catch(_){{}}</script>
<link rel="stylesheet" href="{rel}style.css"></head>
<body{target_attr}><header class="top"><a class="top-brand" href="{rel}index.html">Ελληνικά-C <small>manual</small></a><span class="top-tagline">Ελληνική ορολογία · πραγματικό ISO C</span><div class="top-actions"><a class="top-search" href="{rel}search.html">Αναζήτηση <kbd>/</kbd></a><label class="theme-control">Θέμα <select id="theme-select" aria-label="Θέμα εμφάνισης"><option value="system">Σύστημα</option><option value="light">Φωτεινό</option><option value="dark">Σκοτεινό</option></select></label></div></header>
<div class="layout"><aside>{nav(data,rel)}</aside><main>{body}</main>{toc_html}</div>
<footer>Ελληνικά-C {esc(data['project']['version'])} · πρωτότυπη εκπαιδευτική τεκμηρίωση · η σημασιολογία, το ABI και η undefined behavior παραμένουν της C.</footer>
<script src="{rel}search-index.js"></script><script src="{rel}community-data.js"></script><script src="{rel}search.js"></script><script src="{rel}theme.js"></script><script src="{rel}community.js"></script></body></html>'''

def badge(text, cls=''):
    return f'<span class="badge {cls}">{esc(text)}</span>'

def entry_card(e, rel=""):
    h=f' &lt;{esc(e["header"])}&gt;' if e.get('header') else ''
    aliases=e.get('c_aliases') or []
    alt=f'<div class="aliases">επίσης: {", ".join("<code>"+esc(x)+"</code>" for x in aliases)}</div>' if aliases else ''
    if e.get('short'):
        alt += '<div>Σύντομη γραφή <code>'+esc(e['short'])+'</code></div>'
    return f'''<article class="entry-card"><h3><a href="{rel}reference/{slug(e)}"><code>{esc(e['greek'])}</code></a> <span class="arrow">→</span> <code>{esc(e['c'])}</code></h3><div class="meta">{badge(e['standard'],'std')} {esc(e['kind'])}{h}</div><p>{inline(e['summary_el'])}</p>{alt}</article>'''

def section(id_, title, content): return f'<section id="{esc(id_)}"><h2>{esc(title)}</h2>{content}</section>'

def generate_site(data):
    site=ROOT/'docs'/'site'; ref=site/'reference'; hdrdir=site/'headers'; ref.mkdir(parents=True,exist_ok=True); hdrdir.mkdir(parents=True,exist_ok=True)
    for p in site.rglob('*'):
        if p.is_file(): p.unlink()
    ref.mkdir(parents=True,exist_ok=True)
    hdrdir.mkdir(parents=True,exist_ok=True)
    entries=data['entries']; cats=data['categories']; cov=coverage(data); diag=load_diagnostics(); validate_diagnostics(diag)
    aliases=sum(aliasable(e) for e in entries); docs_only=len(entries)-aliases
    aliases=sum(1 for e in entries for name in spellings(e))
    headers=len({e.get('header') for e in entries if e.get('header')})

    hero=f'''<section class="hero"><p class="eyebrow">OFFLINE C REFERENCE</p><h1>Ελληνικά-C</h1><p class="lead">Μάθε και γράψε πραγματικό C με ελληνική ορολογία. Κάθε λήμμα κρατά ορατό το κανονικό όνομα της C ώστε η μετάβαση στην αγγλική τεκμηρίωση να είναι άμεση.</p>
<div class="searchbox"><input id="quick-search" type="search" placeholder="π.χ. δέσμευσε, malloc, δείκτης, νήμα…" autocomplete="off"><div id="quick-results"></div></div>
<div class="stats"><div><strong>{len(entries)}</strong><span>λήμματα</span></div><div><strong>{aliases}</strong><span>χρησιμοποιήσιμα aliases</span></div><div><strong>{docs_only}</strong><span>έννοιες/σύνταξη</span></div><div><strong>{headers}</strong><span>headers με λήμματα</span></div></div></section>'''
    notice='''<section class="notice"><strong>Ο στόχος είναι να μάθεις C, όχι να κρυφτεί η C.</strong> <a href="learn.html">Ξεκίνα από τον οδηγό μάθησης</a> ή πήγαινε κατευθείαν στο reference. Τα σύμβολα, οι pointers, η μνήμη, το ABI, οι κανόνες τύπων και η συμπεριφορά του compiler παραμένουν ακριβώς C. Όπου κάτι δεν μπορεί να μετονομαστεί με header macro, η σελίδα το δηλώνει ρητά.</section>'''
    sections=[]
    for key,label in cats.items():
        subset=[e for e in entries if e['category']==key]
        if subset: sections.append(section(key,label,'<div class="cards">'+''.join(entry_card(e) for e in subset)+'</div>'))
    editions='<section class="notice"><strong>Manual editions / Εκδόσεις εγχειριδίου:</strong> <a href="en/index.html" lang="en">English</a> · <a href="el/index.html" lang="el">Ελληνικά</a></section>'
    (site/'legacy.html').write_text(page_shell('Αναφορά',editions+hero+notice+''.join(sections),data),encoding='utf-8')

    core=[e for e in entries if not e['category'].startswith('library/')]
    groups=[]
    for k in ['concepts','language','preprocessor','expressions','constants','types','functions']:
        subset=[e for e in core if e['category']==k]
        if subset: groups.append(section(k,cats[k],'<div class="cards">'+''.join(entry_card(e) for e in subset)+'</div>'))
    body='<p class="eyebrow">LANGUAGE</p><h1>Γλώσσα, σύνταξη και έννοιες</h1><p class="lead">Όχι μόνο μεταφράσεις λέξεων: εδώ τεκμηριώνονται pointers, scope, lifetime, declarations, preprocessing και οι λέξεις-κλειδιά C17/C23.</p>'+''.join(groups)
    (site/'language.html').write_text(page_shell('Γλώσσα C',body,data),encoding='utf-8')

    # A compact teaching path. This is intentionally more manual/tutorial-like than
    # the symbol reference and gives beginners a sequence in which to learn C.
    learn_toc=[]
    def lesson(sid,title,body_html):
        learn_toc.append((sid,title))
        return f'<section id="{sid}" class="lesson"><h2>{esc(title)}</h2>{body_html}</section>'
    learn='''<p class="eyebrow">LEARN C</p><h1>Μάθε C μέσα από τα Ελληνικά-C</h1>
<p class="lead">Η ενότητα αυτή εξηγεί πρώτα την ιδέα και μετά δείχνει τη σύνταξη. Το κανονικό όνομα της C παραμένει πάντα ορατό στις σελίδες αναφοράς, ώστε να μαθαίνεις μία γλώσσα — όχι δύο ασύνδετες διαλέκτους.</p>
<p><a href="el/learn.html#first">Μαθήματα με αναλυτικά παραδείγματα</a> · <a href="en/learn.html#first" lang="en">Step-by-step lessons in English</a></p>
<section class="notice"><strong>Προτεινόμενη σειρά:</strong> τιμές και τύποι → έλεγχος ροής → συναρτήσεις → pointers/μνήμη → δομές → strings/bytes → σφάλματα και undefined behavior.</section>'''
    learn += lesson('first','1. Πρώτο πρόγραμμα',r'''<p>Κάθε κανονικό C πρόγραμμα έχει σημείο εισόδου. Στο Ελληνικά-C το <code>κύρια</code> αντιστοιχεί στο <code>main</code>, ενώ <code>ακέραιος</code> είναι το πραγματικό C <code>int</code>.</p>
<pre class="example"><code>#include &lt;ellinika-c/ελληνικά.h&gt;

ακέραιος κύρια(κενό)
{
    εμφάνισε("Γεια σου, κόσμε!\n");
    επέστρεψε 0;
}</code></pre>
<p>Το <code>#include</code>, οι αγκύλες, το <code>;</code> και οι παρενθέσεις μένουν C επίτηδες. Αυτά είναι μέρος της πραγματικής σύνταξης που θα συναντήσεις παντού.</p>''')
    learn += lesson('values','2. Τιμές, μεταβλητές και τύποι',r'''<p>Η δήλωση λέει στον compiler ποιο είδος τιμής αποθηκεύεται και δίνει όνομα στο αντικείμενο.</p>
<pre class="example"><code>ακέραιος ηλικία = 27;
διπλός θερμοκρασία = 36.5;
χαρακτήρας γράμμα = 'Α';</code></pre>
<p>Οι τύποι παραμένουν οι τύποι της C: έχουν συγκεκριμένα όρια, μετατροπές και representation. Χρησιμοποίησε <code>ellinika-c show ακέραιος</code> ή τη σελίδα του <code>int</code> για τις λεπτομέρειες.</p>''')
    learn += lesson('flow','3. Συνθήκες και επαναλήψεις',r'''<p>Το <code>αν</code> είναι <code>if</code>, το <code>αλλιώς</code> είναι <code>else</code>, το <code>όσο</code> είναι <code>while</code> και το <code>για</code> είναι <code>for</code>. Η ελληνική λέξη βοηθά να διαβάσεις τη λογική, αλλά η έκφραση παραμένει κανονική C.</p>
<pre class="example"><code>για (ακέραιος i = 0; i &lt; 10; i++)
{
    αν (i % 2 == 0)
        εμφάνισε("%d είναι άρτιος\n", i);
    αλλιώς
        εμφάνισε("%d είναι περιττός\n", i);
}</code></pre>''')
    learn += lesson('functions','4. Συναρτήσεις',r'''<p>Μια C συνάρτηση έχει τύπο επιστροφής, όνομα και παραμέτρους. Τα ορίσματα της C περνούν <em>κατά τιμή</em>· αν θέλεις να τροποποιήσεις αντικείμενο του καλούντος, συνήθως περνάς pointer.</p>
<pre class="example"><code>ακέραιος άθροισε(ακέραιος α, ακέραιος β)
{
    επέστρεψε α + β;
}</code></pre>''')
    learn += lesson('pointers','5. Pointers και δυναμική μνήμη',r'''<p>Το Ελληνικά-C δεν κρύβει τα <code>*</code> και <code>&amp;</code>. Είναι κεντρικές έννοιες της C: ο pointer αποθηκεύει διεύθυνση και η αποαναφορά προσπελαύνει το αντικείμενο στη διεύθυνση.</p>
<pre class="example"><code>ακέραιος *τιμές = δέσμευσε(10 * μέγεθος *τιμές);
αν (τιμές == ουδέν)
    επέστρεψε 1;

τιμές[0] = 42;
αποδέσμευσε(τιμές);</code></pre>
<div class="warning"><strong>Προσοχή:</strong> η C δεν έχει garbage collector. Η διάρκεια ζωής, τα όρια array και η εγκυρότητα των pointers είναι ευθύνη του προγράμματος.</div>''')
    learn += lesson('structs','6. Δομές και δεδομένα',r'''<p>Η <code>δομή</code> (<code>struct</code>) ομαδοποιεί πεδία σε έναν νέο σύνθετο τύπο.</p>
<pre class="example"><code>δομή Πρόσωπο {
    σταθερός χαρακτήρας *όνομα;
    ακέραιος ηλικία;
};

δομή Πρόσωπο p = { "Μαρία", 31 };
εμφάνισε("%s: %d\n", p.όνομα, p.ηλικία);</code></pre>''')
    learn += lesson('strings','7. Strings, bytes και UTF-8',r'''<p>Στη C μια συνηθισμένη συμβολοσειρά είναι ακολουθία <code>char</code> που τελειώνει με μηδενικό byte. Η <code>μήκος_κειμένου</code> (<code>strlen</code>) μετρά <strong>bytes</strong>, όχι Unicode χαρακτήρες. Αυτό έχει ιδιαίτερη σημασία για ελληνικό UTF-8 κείμενο.</p>
<pre class="example"><code>σταθερός χαρακτήρας *κείμενο = "Ελλάδα";
εμφάνισε("bytes: %zu\n", μήκος_κειμένου(κείμενο));</code></pre>
<p>Για wide/multibyte/UTF μετατροπές δες τις ενότητες <code>&lt;wchar.h&gt;</code>, <code>&lt;wctype.h&gt;</code> και <code>&lt;uchar.h&gt;</code>.</p>''')
    learn += lesson('errors','8. Σφάλματα, όρια και undefined behavior',r'''<p>Το πιο σημαντικό μάθημα της C είναι ότι «συντάσσεται» δεν σημαίνει «είναι ασφαλές». Out-of-bounds access, use-after-free, λάθος variadic format ή ορισμένες signed overflows μπορούν να μπουν στην περιοχή της undefined behavior.</p>
<p>Οι σελίδες reference έχουν ξεχωριστή ενότητα <strong>Προσοχή</strong> όταν ένα API έχει συνηθισμένη παγίδα, και ενότητα <strong>Φορητότητα</strong> όταν η συμπεριφορά/διαθεσιμότητα εξαρτάται από standard ή implementation.</p>''')
    learn += lesson('transition','9. Μετάβαση στην κανονική ορθογραφία C',r'''<p>Ο στόχος είναι να μπορείς τελικά να διαβάσεις και τα δύο αμέσως:</p>
<table><thead><tr><th>Ελληνικά-C</th><th>C</th><th>Έννοια</th></tr></thead><tbody>
<tr><td><code>αν</code></td><td><code>if</code></td><td>εκτέλεσε υπό συνθήκη</td></tr>
<tr><td><code>για</code></td><td><code>for</code></td><td>επανάληψη με αρχικοποίηση/συνθήκη/βήμα</td></tr>
<tr><td><code>δέσμευσε</code></td><td><code>malloc</code></td><td>ζήτησε δυναμική αποθήκευση</td></tr>
<tr><td><code>αποδέσμευσε</code></td><td><code>free</code></td><td>τερμάτισε τη δυναμική αποθήκευση</td></tr>
</tbody></table>
<p>Έτσι το Ελληνικά-C λειτουργεί ως γλωσσική γέφυρα και όχι ως κλειστό οικοσύστημα.</p>''')
    learn += lesson('numerics','10. Αριθμητική κινητής υποδιαστολής και C23',r'''<p>Τα <code>float</code>, <code>double</code> και <code>long double</code> δεν είναι απλώς «περισσότερα δεκαδικά». Έχουν πεπερασμένη αναπαράσταση, κανονικές και subnormal τιμές, συγκεκριμένη ακρίβεια και περιβάλλον στρογγύλευσης.</p>
<pre class="example"><code>διπλός x = 1.0;
διπλός επόμενο = επόμενος_προς(x, 2.0);

εμφάνισε("epsilon = %.17g\n", έψιλον_διπλής_ακρίβειας);
εμφάνισε("next = %.17g\n", επόμενο);</code></pre>
<p>Το <code>DBL_EPSILON</code> περιγράφει το βήμα γύρω από το 1, όχι ένα παγκόσμιο tolerance. Τα <code>nextafter</code>/<code>nextup</code> σε βοηθούν να δεις τις πραγματικές γειτονικές αναπαραστάσιμες τιμές.</p>
<p>Το C23 προσθέτει families όπως <code>roundeven</code>, <code>fromfp</code>, τις συναρτήσεις σε μονάδες π (<code>sinpi</code>, <code>acospi</code> κ.ά.) και mixed-precision operations. Το Ελληνικά-C τις τεκμηριώνει αλλά δεν υποθέτει ότι η τοπική libc τις έχει ήδη υλοποιήσει.</p>
<div class="warning"><strong>Primary vs optional:</strong> η primary κάλυψη του <code>&lt;math.h&gt;</code> καταγράφεται χωριστά από τα opt-in IEC 60559 interfaces. Έτσι το 100% δεν σημαίνει «κάθε πιθανή extension σε κάθε libc».</div>''')
    learn += lesson('variadic-locale','11. Variadic ορίσματα και locale',r'''<p>Το <code>&lt;stdarg.h&gt;</code> επιτρέπει σε μια συνάρτηση να δεχτεί μεταβλητό αριθμό ορισμάτων. Η C δεν αποθηκεύει μαζί με αυτά αυτόματα τον τύπο τους: ο κώδικας πρέπει να γνωρίζει τι θα διαβάσει, και ισχύουν οι default argument promotions.</p>
<pre class="example"><code>λίστα_μεταβλητών_ορισμάτων args;
έναρξη_μεταβλητών_ορισμάτων(args, πλήθος);
ακέραιος x = επόμενο_μεταβλητό_όρισμα(args, ακέραιος);
τέλος_μεταβλητών_ορισμάτων(args);</code></pre>
<div class="warning"><strong>Προσοχή:</strong> λάθος τύπος στο <code>va_arg</code> μπορεί να οδηγήσει σε undefined behavior. Το <code>locale</code> είναι επίσης ιδιαίτερο: το <code>setlocale</code> αλλάζει process-global κατάσταση και επηρεάζει parsing/formatting/character handling APIs.</div>''')
    learn += lesson('atomics','12. Atomics, νήματα και memory ordering',r'''<p>Τα atomics του C11 δεν είναι «μεταβλητές που είναι πάντα ασφαλείς» γενικά. Εγγυώνται συγκεκριμένες ατομικές προσπελάσεις και συμμετέχουν στο C memory model. Η σειρά μνήμης (<code>memory_order</code>) καθορίζει τι συγχρονίζεται και πότε.</p>
<pre class="example"><code>ατομικός_ακέραιος μετρητής;
αρχικοποίησε_ατομικό(&amp;μετρητής, 0);
πρόσθεσε_ατομικά_ρητά(&amp;μετρητής, 1, σειρά_χαλαρή);</code></pre>
<p>Η <code>σειρά_χαλαρή</code> εγγυάται atomicity για την ίδια πράξη, όχι γενική ordering άλλων φορτώσεων/αποθηκεύσεων. Για concurrent algorithms διάβαζε πάντα τη σελίδα της συγκεκριμένης memory order πριν τη χρησιμοποιήσεις.</p>''')
    learn += lesson('bits','13. C23 bits και ελεγμένη ακέραια αριθμητική',r'''<p>Το C23 προσθέτει το <code>&lt;stdbit.h&gt;</code> για portable bit operations και το <code>&lt;stdckdint.h&gt;</code> για αριθμητική που αναφέρει overflow αντί να σε αναγκάζει να το ανακαλύψεις μετά.</p>
<pre class="example"><code>απρόσημος ακέραιος x = 0x2D;
εμφάνισε("ones = %u\n", πλήθος_μονάδων_μπιτ(x));

ακέραιος αποτέλεσμα;
λογικός υπερχείλιση = ελεγχόμενη_πρόσθεση(&amp;αποτέλεσμα, a, b);</code></pre>
<p>Οι typed παραλλαγές του <code>stdbit.h</code> παραμένουν διαθέσιμες όταν χρειάζεται ακριβής τύπος. Το Ελληνικά-C τις ονομάζει ρητά αντί να κρύβει το suffix.</p>''')
    learn += lesson('compat-generic','14. Compatibility headers και type-generic μαθηματικά',r'''<p>Μερικά C headers υπάρχουν κυρίως επειδή η γλώσσα εξελίχθηκε. Το <code>&lt;stdbool.h&gt;</code> έδινε macros για <code>bool</code>/<code>true</code>/<code>false</code> πριν γίνουν γλωσσικές ορθογραφίες στο C23. Αντίστοιχα το <code>&lt;stdalign.h&gt;</code> έδινε convenience macros πριν τα <code>alignas</code>/<code>alignof</code> γίνουν keywords.</p>
<p>Το <code>&lt;iso646.h&gt;</code> είναι ακόμη παλαιότερη γέφυρα: δίνει λεκτικές γραφές όπως <code>and</code>, <code>or</code> και <code>bitand</code> για τελεστές που κάποτε ήταν δύσκολο να πληκτρολογηθούν σε ορισμένα character sets. Το Ελληνικά-C καταγράφει αυτή την ιστορία, αλλά δεν σε αναγκάζει να μάθεις τα αγγλικά compatibility macros.</p>
<h3>Type-generic math</h3>
<p>Το <code>&lt;tgmath.h&gt;</code> είναι διαφορετικό: δεν είναι απλή παλιά συμβατότητα. Επιτρέπει σε ένα όνομα όπως <code>sqrt</code> να επιλέξει <code>sqrtf</code>, <code>sqrt</code> ή <code>sqrtl</code> από τον τύπο του ορίσματος. Επειδή το Ελληνικά-C alias <code>ρίζα</code> επεκτείνεται πρώτα σε <code>sqrt</code>, συνεχίζει κανονικά μέσα στο type-generic macro του C.</p>
<pre class="example"><code>float α = 9.0f;
long double β = 25.0L;

float ρα = ρίζα(α);          /* επιλέγει sqrtf */
long double ρβ = ρίζα(β);    /* επιλέγει sqrtl */</code></pre>
<div class="notice"><strong>Η ιδέα:</strong> η ελληνική επιφάνεια δεν αντιγράφει τη βιβλιοθήκη. Η κανονική macro expansion της C εξακολουθεί να αποφασίζει ποια πραγματική συνάρτηση θα χρησιμοποιηθεί.</div>''')
    learn += lesson('unicode-lint','15. Unicode identifiers και ασφαλής ανάγνωση source',r'''<p>Το Ελληνικά-C ενθαρρύνει πραγματικά ελληνικά identifiers, άρα πρέπει να παίρνει το Unicode σοβαρά. Δύο identifiers μπορούν να φαίνονται ίδια αλλά να έχουν διαφορετικά code points, π.χ. ένας προ-συντεθειμένος χαρακτήρας και ο ίδιος χαρακτήρας γραμμένος με combining mark.</p>
<pre><code>ellinika-c lint πρόγραμμα.c</code></pre>
<p>Το linter ελέγχει UTF-8, NFC normalization, ανάμιξη Ελληνικών/Λατινικών/Κυριλλικών, επιλεγμένα οπτικά confusables, bidi controls, zero-width/format characters και Unicode punctuation που μοιάζει με C syntax.</p>
<div class="warning"><strong>Δεν αλλάζει το source.</strong> Το linter αναφέρει το πρόβλημα και, όπου μπορεί, προτείνει NFC γραφή. Η απόφαση παραμένει στον προγραμματιστή.</div>
<p>Η Unicode Annex #31 προτείνει normalization για identifiers· για case-sensitive γλώσσες το NFC είναι η συνήθης κατάλληλη μορφή. Η UTS #39 ορίζει μηχανισμούς για mixed-script/confusable detection. Το Ελληνικά-C χρησιμοποιεί πλήρη NFC normalization tables αλλά το confusable subset είναι σκόπιμα συντηρητικό και εστιασμένο σε Greek/Latin/Cyrillic hazards, όχι πλήρης UTS #39 implementation.</p>
<p>Γράψε τα ελληνικά ονόματα με ελληνικά γράμματα. Ο έλεγχος δέχεται και τις καταγεγραμμένες παλαιότερες γραφές για συμβατότητα.</p>''')
    learn += lesson('diagnostics','16. Compiler diagnostics: διάβασε πρώτα το πραγματικό μήνυμα',r'''<p>Το Ελληνικά-C δεν κρύβει τα diagnostics του GCC/Clang/MSVC. Όταν το <code>compile</code> αναγνωρίζει ένα συνηθισμένο error ή warning, εμφανίζει πρώτα αυτούσιο το μήνυμα του compiler και μετά ξεχωριστή ελληνική επεξήγηση με stable <code>ELDxxx</code> rule ID.</p>
<pre class="example"><code>ellinika-c compile πρόγραμμα.c -o πρόγραμμα
# μόνο το raw compiler output:
ellinika-c compile πρόγραμμα.c --raw-diagnostics -o πρόγραμμα</code></pre>
<p>Η ελληνική βοήθεια είναι teaching context, όχι δεύτερος compiler. Αν δεν αναγνωριστεί το diagnostic — για παράδειγμα επειδή ο compiler χρησιμοποιεί άλλο locale ή διαφορετική διατύπωση — δεν αλλάζει τίποτα στο πραγματικό αποτέλεσμα.</p>''')
    learn += lesson('portability','17. Φορητότητα: «δουλεύει εδώ» δεν σημαίνει «ανήκει στο target standard»',r'''<p>Δοκίμασε να πάρεις ένα C23 παράδειγμα και να το ελέγξεις πρώτα ως C17:</p>
<pre class="example"><code>ellinika-c portability examples/bits_checked.c --std c17
ellinika-c portability examples/bits_checked.c --std c23</code></pre>
<p>Πριν τρέξεις τη δεύτερη εντολή, προσπάθησε να προβλέψεις ποια findings θα εξαφανιστούν. Μετά άλλαξε το source: αφαίρεσε μία C23 function ή πρόσθεσε conditional interface και ξανατρέξε το audit.</p>
<p>Αυτό διδάσκει δύο διαφορετικές ερωτήσεις: <strong>τι επιτρέπει το standard που επέλεξα;</strong> και <strong>τι υποστηρίζει ο compiler/libc που έχω μπροστά μου;</strong>.</p>''')
    toc=''.join(f'<a href="#{sid}">{esc(title)}</a>' for sid,title in learn_toc)
    (site/'learn.html').write_text(page_shell('Μάθηση C',learn,data,toc=toc),encoding='utf-8')


    transition=r'''<p class="eyebrow">BRIDGE TO C</p><h1>Από Ελληνικά-C σε συμβατική C</h1>
<p class="lead">Το Ελληνικά-C είναι γέφυρα. Οι εντολές <code>translate</code> και <code>explain</code> σε βοηθούν να βλέπεις το ίδιο πρόγραμμα και με τη διεθνή ορθογραφία της C.</p>
<h2>Μετάφραση source</h2>
<pre class="example"><code>ellinika-c translate πρόγραμμα.c -o program.c</code></pre>
<p>Ο μεταφραστής αλλάζει μόνο αναγνωριστικά Ελληνικά-C. Δεν πειράζει string literals, comments ή δικά σου ελληνικά ονόματα μεταβλητών. Το umbrella include του Ελληνικά-C αφαιρείται και αντικαθίσταται από τα standard headers που απαιτούν τα aliases που πραγματικά χρησιμοποιούνται.</p>
<div class="notice"><strong>Σημαντικό:</strong> Αυτό δεν είναι άλλος compiler ούτε transpiler νέας γλώσσας. Είναι lexical αποτύπωση του λεξιλογίου πάνω στην ίδια C σημασιολογία.</div>
<h2>Εξήγηση source</h2>
<pre class="example"><code>ellinika-c explain πρόγραμμα.c</code></pre>
<p>Η εντολή εμφανίζει κάθε Ελληνικά-C όρο που βρήκε, την κανονική C γραφή, το standard/header, πόσες φορές χρησιμοποιείται και την πρώτη γραμμή όπου εμφανίζεται.</p>
<h2>Παράδειγμα</h2>
<div class="compare"><div><h3>Ελληνικά-C</h3><pre><code>ακέραιος κύρια(κενό)
{
    για (ακέραιος i = 0; i &lt; 3; ++i)
        εμφάνισε("%d\n", i);
    επέστρεψε 0;
}</code></pre></div><div><h3>Συμβατική C</h3><pre><code>int main(void)
{
    for (int i = 0; i &lt; 3; ++i)
        printf("%d\n", i);
    return 0;
}</code></pre></div></div>
<h2>Γιατί υπάρχει</h2><p>Ο στόχος δεν είναι να μείνεις εξαρτημένος από ελληνικά aliases. Ο στόχος είναι να μάθεις την έννοια με οικεία ορολογία και μετά να αναγνωρίζεις αμέσως την κανονική C λέξη.</p>'''
    (site/'transition.html').write_text(page_shell('Μετάβαση σε C',transition,data),encoding='utf-8')

    timeline_rows=''.join(f'<tr><td><strong>{esc(year)}</strong></td><td><code>{esc(name)}</code></td><td>{esc(desc)}</td></tr>' for year,name,desc in HISTORY_TIMELINE)
    history_notes=''.join(f'<section class="audit"><h3><code>{esc(item)}</code> <span class="badge std">{esc(period)}</span></h3><p>{esc(desc)}</p></section>' for item,period,desc in HISTORICAL_NOTES)
    history_body=f'''<p class="eyebrow">HISTORY</p><h1>Ιστορία και εξέλιξη της C</h1>
<p class="lead">Το Ελληνικά-C δεν διαγράφει την παλιά C όταν μια νεότερη έκδοση την αντικαθιστά. Η ιστορική γνώση βοηθά να διαβάζεις πραγματικό source που γράφτηκε σε διαφορετικές δεκαετίες και να καταλαβαίνεις γιατί υπάρχουν ορισμένα headers, macros και περίεργες συμβάσεις.</p>
<section class="notice"><strong>Κανόνας τεκμηρίωσης:</strong> obsolete, removed και deprecated interfaces παραμένουν στην αναφορά με σαφές version/status label. Δεν παρουσιάζονται όμως ως η προτεινόμενη σύγχρονη λύση.</section>
<h2>Χρονογραμμή</h2><table><thead><tr><th>Περίοδος</th><th>Έκδοση</th><th>Τι να θυμάσαι</th></tr></thead><tbody>{timeline_rows}</tbody></table>
<h2>Compatibility που αξίζει να θυμόμαστε</h2>{history_notes}
<h2>Πώς να το χρησιμοποιείς</h2>
<p>Όταν συναντάς παλιό source, έλεγξε το badge του λήμματος και το ιστορικό header profile πριν αλλάξεις κάτι. Κάποια patterns είναι απλώς παλιά· άλλα είναι πλέον αφαιρεμένα ή επικίνδυνα. Η μετάβαση πρέπει να γίνεται με κατανόηση της έκδοσης της C που στόχευε ο αρχικός κώδικας.</p>
<p>CLI: <code>ellinika-c history</code>. Για symbol-level πληροφορία χρησιμοποίησε <code>ellinika-c show ΟΝΟΜΑ</code> και <code>ellinika-c header HEADER</code>.</p>'''
    (site/'history.html').write_text(page_shell('Ιστορία C',history_body,data),encoding='utf-8')

    def standards_items(items):
        return '<ol>'+''.join(f'<li>{esc(x)}</li>' for x in items)+'</ol>'
    c17_rows=''.join(f'<tr><td><code>DR {n}</code></td><td>{esc(title)}</td></tr>' for n,title in C17_INCORPORATED_DRS)
    standards_body=(
        '<p class="eyebrow">C PROFILES / STANDARD EVOLUTION</p><h1>K&R → C89 → C90 → C95 → C99 → C11 → C17 → C23 · C2y draft</h1>'
        '<p class="lead">Αυτό το audit είναι ξεχωριστό από την τρέχουσα C23 symbol coverage. '
        'Διατηρεί μηχανικά ελέγξιμο το ιστορικό των δημοσιευμένων εκδόσεων.</p>'
        f'<div class="stats"><div><strong>{len(C11_EDITION_CHANGES)}/15</strong><span>C11 major changes</span></div>'
        f'<div><strong>{len(C17_INCORPORATED_DRS)}/54</strong><span>C17 incorporated DRs</span></div>'
        f'<div><strong>{len(C23_EDITION_CHANGES)}/54</strong><span>C23 major changes</span></div></div>'
        '<section><h2>C11 / ISO C 2011</h2><p>Annex M lists 15 major third-edition changes.</p>'
        + standards_items(C11_EDITION_CHANGES) + '</section>'
        '<section><h2>C17 / ISO C 2018</h2><p>Annex M records no major fourth-edition feature changes; '
        'the 54 WG14 defect reports incorporated into C17 are audited individually.</p>'
        '<table><thead><tr><th>DR</th><th>Summary</th></tr></thead><tbody>' + c17_rows + '</tbody></table></section>'
        '<section><h2>C23 / ISO/IEC 9899:2024</h2><p>Annex M lists 54 major fifth-edition changes.</p>'
        + standards_items(C23_EDITION_CHANGES) + '</section>'
        f'<section><h2>C23 lifecycle cross-check</h2><h3>Removed — {len(C23_REMOVED_GROUPS)}/8</h3>'
        + standards_items(C23_REMOVED_GROUPS)
        + f'<h3>Deprecated — {len(C23_DEPRECATED_GROUPS)}/9</h3>' + standards_items(C23_DEPRECATED_GROUPS) + '</section>'
        '<section class="notice"><strong>Audit boundary:</strong> Annex-M top-level edition changes, every WG14 C17-incorporated DR, '
        'and a C23 removed/deprecated lifecycle cross-check. Editorial punctuation and paragraph renumbering are not counted as language features.</section>'
    )
    (site/'standards.html').write_text(page_shell('C profiles / standards',standards_body,data),encoding='utf-8')

    features_body=r'''<p class="eyebrow">HOST CAPABILITIES</p><h1>Τι υποστηρίζει πραγματικά το τοπικό σύστημα;</h1>
<p class="lead">Η reference coverage απαντά «τι ορίζει και τεκμηριώνει η C/Ελληνικά-C». Το <code>features</code> απαντά «τι δέχονται ο compiler και τα headers αυτού του συγκεκριμένου μηχανήματος;».</p>
<pre class="example"><code>ellinika-c features --std c11
ellinika-c features --std c17
ellinika-c features --std c23
ellinika-c features --std c2y   # draft probe; may report unsupported
ellinika-c features --std c23 --json
ellinika-c features --std c23 --save host.json
ellinika-c features --std c23 --cache
ellinika-c features --std c23 --cached
ellinika-c features --schema</code></pre>
<p>Το capability model επιλέγει headers/APIs ανά edition: C89/C90 ελέγχουν το βασικό 15-header set, C95 προσθέτει τα Amendment-1 headers, C99 προσθέτει τα C99 headers, C11/C17 προσθέτουν τα C11 headers, C23 ελέγχει και τα 31 standard headers, και C2y κληρονομεί μόνο το γνωστό C23 surface μέχρι να καταγραφούν draft-specific additions. Το K&R profile είναι compatibility-only και δεν παρουσιάζει ISO standard-header set. Τα implementation macros και τα αποτελέσματα μπορούν να εξαχθούν ως σταθερό JSON schema για scripts, CI ή offline comparison.</p>
<div class="notice"><strong>Reference coverage ≠ host support.</strong> Ένα λήμμα μπορεί να είναι πλήρως τεκμηριωμένο ενώ η libc ή ο compiler του χρήστη δεν το έχει ακόμη υλοποιήσει.</div>
<h2>Live, saved και cached reports</h2><p>Το <code>--json</code> γράφει machine-readable report. Το <code>--save FILE</code> αποθηκεύει snapshot σε συγκεκριμένο αρχείο. Το <code>--cache</code> χρησιμοποιεί το platform-appropriate cache directory· το <code>--cached</code> διαβάζει μόνο αυτό το snapshot και δεν ξανατρέχει probes.</p>
<h2>Γιατί compile probe και όχι μόνο version number;</h2><p>Compiler και standard library εξελίσσονται ανεξάρτητα. Έτσι το πραγματικό compile probe έχει μεγαλύτερη αξία από μια υπόθεση βασισμένη μόνο σε version string ή <code>__STDC_VERSION__</code>.</p>
<h2>Τι σημαίνει YES;</h2><p><strong>YES</strong> σημαίνει μόνο ότι το συγκεκριμένο test έγινε δεκτό στο επιλεγμένο mode. Δεν είναι πιστοποιητικό πλήρους standards conformance.</p>'''
    (site/'features.html').write_text(page_shell('Host features',features_body,data),encoding='utf-8')

    portability_body=r'''<p class="eyebrow">PORTABILITY</p><h1>Σύγκρινε το source με το standard και το πραγματικό host</h1>
<p class="lead">Η εντολή <code>portability / φορητότητα</code> επαναχρησιμοποιεί το ίδιο capability model με το <code>features</code> και το συνδυάζει με τα γνωστά symbols που εμφανίζονται στο source.</p>
<pre class="example"><code>ellinika-c portability πρόγραμμα.c --std c11
ellinika-c portability πρόγραμμα.c --std c17
ellinika-c φορητότητα πρόγραμμα.c --πρότυπο c23
ellinika-c portability πρόγραμμα.c --std c23 --json
ellinika-c portability --schema</code></pre>
<h2>Stable findings</h2><table><thead><tr><th>Κωδικός</th><th>Σημασία</th></tr></thead><tbody>
<tr><td><code>ELP001</code></td><td>Το symbol εισήχθη σε νεότερο C standard από τον επιλεγμένο στόχο.</td></tr>
<tr><td><code>ELP002</code></td><td>Conditional/optional profile· η καθολική διαθεσιμότητα δεν πρέπει να θεωρείται δεδομένη.</td></tr>
<tr><td><code>ELP003</code></td><td>Το τοπικό compiler/header environment δεν δέχθηκε το απαιτούμενο standard header στο επιλεγμένο mode.</td></tr>
<tr><td><code>ELP004</code></td><td>Historical/deprecated/removed status που αξίζει έλεγχο σε νέο C23 source.</td></tr>
</tbody></table>
<div class="notice"><strong>Δεν είναι δεύτερος compiler.</strong> Το audit είναι source/reference portability guidance. Η τελική αλήθεια για build/ABI/runtime παραμένει στον πραγματικό target compiler και platform.</div>
<h2>Παράδειγμα</h2><p>Ένα πρόγραμμα που χρησιμοποιεί <code>stdc_count_ones</code> ή <code>ckd_add</code> μπορεί να δουλεύει άψογα στον σημερινό host, αλλά το <code>--std c17</code> θα επισημάνει <code>ELP001</code> επειδή αυτά είναι C23 interfaces. Αυτό ξεχωρίζει το «δουλεύει εδώ» από το «ανήκει στο standard που στόχευσα».</p>'''
    (site/'portability.html').write_text(page_shell('Φορητότητα',portability_body,data),encoding='utf-8')


    unicode_inc=(ROOT/'src'/'unicode_tables.inc').read_text(encoding='utf-8')
    um=re.search(r'ELLINIKA_UNICODE_DATA_VERSION\s+"([^"]+)"',unicode_inc)
    unicode_version=um.group(1) if um else 'unknown'
    lint_body=f'''<p class="eyebrow">SOURCE QUALITY</p><h1>Unicode-aware Greek source linting</h1>
<p class="lead">Το Ελληνικά-C επιτρέπει πραγματικά ελληνικά identifiers, οπότε η αναγνωσιμότητα δεν πρέπει να βασίζεται μόνο στο τι μοιάζει ίδιο στην οθόνη. Το <code>lint</code> εξετάζει τα πραγματικά Unicode code points του source χωρίς να το τροποποιεί.</p>
<pre class="example"><code>ellinika-c lint πρόγραμμα.c
ellinika-c lint πρόγραμμα.c --warnings-ok
ellinika-c lint --rules</code></pre>
<div class="notice"><strong>Normalization:</strong> το release περιέχει παγωμένους Unicode {esc(unicode_version)} canonical-decomposition/composition, combining-class και identifier tables. Η έκδοση είναι ενσωματωμένη στο binary ώστε ένα build να μην αλλάζει σιωπηρά συμπεριφορά ανάλογα με το OS.</div>
<h2>Κανόνες</h2>
<table><thead><tr><th>Κωδικός</th><th>Επίπεδο</th><th>Έλεγχος</th></tr></thead><tbody>
<tr><td><code>ELU001</code></td><td>error</td><td>Μη έγκυρο UTF-8.</td></tr>
<tr><td><code>ELU002</code></td><td>warning</td><td>Identifier που δεν είναι NFC, μαζί με προτεινόμενη NFC γραφή.</td></tr>
<tr><td><code>ELU003</code></td><td>warning</td><td>Ανάμιξη Greek/Latin/Cyrillic στο ίδιο user identifier.</td></tr>
<tr><td><code>ELU004</code></td><td>warning</td><td>Greek-focused οπτικά συγχύσιμο identifier με άλλο identifier του ίδιου αρχείου.</td></tr>
<tr><td><code>ELU005</code></td><td>error</td><td>Unicode bidi control, ακόμη και μέσα σε comment/string.</td></tr>
<tr><td><code>ELU006</code></td><td>warning</td><td>Zero-width/format/invisible χαρακτήρας.</td></tr>
<tr><td><code>ELU007</code></td><td>warning</td><td>Ασυνήθιστο Unicode whitespace όπως NBSP.</td></tr>
<tr><td><code>ELU008</code></td><td>warning</td><td>Διαφορετικές raw ορθογραφίες που καταλήγουν στο ίδιο NFC identifier.</td></tr>
<tr><td><code>ELU009</code></td><td>warning</td><td>Unicode punctuation που μοιάζει με C syntax: ελληνικό <code>;</code>, smart quotes, <code>−</code>, <code>≠</code>, <code>≤</code>, <code>≥</code>, <code>←</code> κ.ά.</td></tr>
</tbody></table>
<h2>Γιατί NFC;</h2><p>Η Unicode Annex #31 εξηγεί ότι normalization αποφεύγει identifiers που φαίνονται ισοδύναμα αλλά συγκρίνονται διαφορετικά. Σε case-sensitive identifier systems το NFC είναι η συνήθης επιλογή. Το Ελληνικά-C δεν κάνει αυτόματη διόρθωση: αναφέρει τη διαφορά και δείχνει την προτεινόμενη γραφή.</p>
<h2>Mixed scripts και confusables</h2><p>Η Unicode UTS #39 διακρίνει mixed-script και whole-script confusables. Το Ελληνικά-C ανιχνεύει mixing Greek/Latin/Cyrillic και ένα συντηρητικό σύνολο ιδιαίτερα ορατών lookalikes. <strong>Δεν ισχυρίζεται πλήρη UTS #39 confusable conformance.</strong> Αυτό κρατά τα warnings κατανοητά και αποφεύγει να παρουσιάσει μια μερική skeleton table ως κάτι πληρέστερο.</p>
<h2>Exit status</h2><p>Καθαρό source επιστρέφει 0. Findings επιστρέφουν 1. I/O/usage failure επιστρέφει 2. Με <code>--warnings-ok</code> τα warnings εξακολουθούν να εμφανίζονται αλλά δεν αποτυγχάνει η εντολή, εκτός αν υπάρχει error.</p>
<h2>Ελληνικές γραφές</h2><p>Προτίμησε το <code>πλάτος_μπιτ</code> ή το <code>δυφ_πλ</code>. Ο έλεγχος δέχεται και την ακριβή παλαιότερη γραφή για συμβατότητα. Εξακολουθεί να επισημαίνει την ανάμειξη αλφαβήτων σε δικά σου ονόματα.</p>'''
    (site/'lint.html').write_text(page_shell('Unicode lint',lint_body,data),encoding='utf-8')

    diag_sections=[]
    for r in diag.get('rules',[]):
        hints=''.join(f'<li>{inline(x)}</li>' for x in r.get('hints_el',[]))
        related=', '.join(f'<code>{esc(x)}</code>' for x in r.get('related',[]))
        pats='; '.join(f'<code>{esc(x)}</code>' for x in r.get('patterns',[]))
        diag_sections.append(f'''<section id="{esc(r['id'])}" class="lesson"><h2><code>{esc(r['id'])}</code> — {esc(r['title_el'])}</h2><p>{inline(r['explanation_el'])}</p><h3>Τι να ελέγξεις</h3><ul>{hints}</ul><details><summary>Compiler patterns που αναγνωρίζει αυτή η έκδοση</summary><p>{pats}</p></details><p><strong>Σχετικά:</strong> {related}</p></section>''')
    diagnostics_body=f'''<p class="eyebrow">COMPILER TEACHING LAYER</p><h1>Ελληνικές επεξηγήσεις κάτω από τα πραγματικά diagnostics</h1>
<p class="lead">Το <code>ellinika-c compile</code> εκτελεί τον κανονικό host compiler. Το output του compiler αναπαράγεται αυτούσιο και μετά, μόνο όταν αναγνωριστεί γνωστό diagnostic pattern, προστίθεται ξεχωριστή ελληνική επεξήγηση.</p>
<section class="notice"><strong>Δεν αντικαθιστούμε τον compiler.</strong> Exit status, πραγματικό error/warning text και compiler semantics παραμένουν του GCC/Clang/MSVC. Το Ελληνικά-C προσθέτει teaching context μετά το αυθεντικό diagnostic. Με <code>--raw-diagnostics</code> ζητάς μόνο το compiler output.</section>
<pre class="example"><code>ellinika-c compile πρόγραμμα.c -o πρόγραμμα
ellinika-c compile πρόγραμμα.c --raw-diagnostics -o πρόγραμμα
ellinika-c diagnostics --rules
ellinika-c diagnostics compiler.log</code></pre>
<p><strong>Native compiler flags:</strong> επιλογές όπως <code>-I</code>, <code>-D</code>, <code>-O2</code>, <code>-pthread</code> και linker flags προωθούνται στον πραγματικό compiler. Με <code>--</code> όλα τα επόμενα arguments περνούν χωρίς Ελληνικά-C interpretation.</p>
<h2>Γιατί textual matching;</h2><p>Η πρώτη έκδοση είναι συντηρητική και portable: αναγνωρίζει συνηθισμένες αγγλικές διατυπώσεις GCC/Clang/MSVC χωρίς να αλλάζει locale ή diagnostic flags του compiler. Αν ο compiler χρησιμοποιεί άλλη γλώσσα ή διαφορετική διατύπωση, απλώς δεν προστίθεται βοήθεια· το πραγματικό diagnostic εξακολουθεί να εμφανίζεται.</p>
<h2>Source-local typo suggestion</h2><p>Όταν ένα undeclared identifier μπορεί να αποκωδικοποιηθεί από το compiler diagnostic, το <code>ELS001</code> συγκρίνει το όνομα με identifiers του ίδιου source και με το Ελληνικά-C/C reference. Missing accents και κοντινά spellings μπορούν έτσι να δείξουν την πιθανή δήλωση χωρίς αυτόματη αλλαγή.</p><h2>Κανόνες</h2>{''.join(diag_sections)}'''
    (site/'diagnostics.html').write_text(page_shell('Compiler diagnostics',diagnostics_body,data),encoding='utf-8')

    community_body=r'''<p class="eyebrow">LAYERED DOCUMENTATION</p><h1>Community και τοπικές σημειώσεις χωρίς νέο binary release</h1>
<p class="lead">Η canonical αναφορά παραμένει ενσωματωμένη στο <code>ellinika-c</code>. Προαιρετικά JSON αρχεία μπορούν να προσθέτουν παραδείγματα, tips, warnings και προσωπικές σημειώσεις χωρίς αναβάθμιση του executable.</p>
<section class="notice"><strong>Trust boundary:</strong> external content συμπληρώνει αλλά δεν αντικαθιστά την canonical Ελληνικά-C/C αναφορά. Το JSON δεν εκτελείται ως πρόγραμμα από το binary. Τοπικά packs είναι ρητή επιλογή του χρήστη· community Git packs φορτώνονται μόνο όταν περνούν τον repository-integrity έλεγχο.</section>
<h2>Ένα JSON ανά λήμμα / function / concept</h2><pre class="example"><code>{
  "schema": 1,
  "target": "malloc",
  "language": "el",
  "source": "community",
  "revision": "abc123",
  "entries": [
    {"type":"note", "title":"Γιατί sizeof(*p);", "author":"example-user", "text":"Μια πρακτική εξήγηση..."}
  ]
}</code></pre>
<p>Το <code>target</code> είναι το canonical C symbol/target της σελίδας. Το pack schema βρίσκεται ως <code>docs/community.schema.json</code>.</p>
<h2>Χειροκίνητη offline εγκατάσταση</h2><pre class="example"><code>ellinika-c docs install malloc-notes.json
ellinika-c docs list
ellinika-c docs hash malloc-notes.json
ellinika-c docs ./reference</code></pre>
<p>Το άθροισμα ελέγχου SHA-256 προσδιορίζει το ακριβές περιεχόμενο του αρχείου κατά την εγκατάσταση. Τα τοπικά αρχεία μπορούν να τροποποιηθούν και χωρίς σύνδεση στο διαδίκτυο.</p>
<h2>Community Git repository</h2><p>Το repository έχει <code>packs/*.json</code>, <code>community-manifest.json</code> και <code>SHA256SUMS</code>. Το SHA-256 manifest προστατεύει από αλλοιωμένο/μερικώς ενημερωμένο content: αν η επαλήθευση αποτύχει, τα community packs δεν μπαίνουν στο generated manual.</p><pre class="example"><code># maintainer: ξαναυπολόγισε integrity metadata
ellinika-c docs rehash ./community-repo

# user: πρώτη εγκατάσταση / update
ellinika-c docs update https://example.org/community-docs.git
ellinika-c docs update

# έλεγχος
ellinika-c docs verify
ellinika-c docs status</code></pre>
<section class="warning"><strong>Integrity ≠ authenticity.</strong> Ένα σωστό <code>SHA256SUMS</code> αποδεικνύει ότι τα checked-out pack files συμφωνούν με το manifest του repository. Δεν αποδεικνύει από μόνο του ποιος δημοσίευσε το repository.</section>
<h2>Pin του publisher signer</h2><p>Αν θέλεις fail-closed publisher authenticity, μπορείς να καρφιτσώσεις το ακριβές fingerprint του Git signing key που εμπιστεύεσαι. Από εκείνη τη στιγμή, community packs εμφανίζονται μόνο όταν το <code>HEAD</code> έχει καλή Git signature από ακριβώς αυτό το fingerprint.</p><pre class="example"><code>ellinika-c docs trust status
ellinika-c docs trust pin FINGERPRINT
ellinika-c docs verify
ellinika-c docs update

# επιστροφή σε integrity-only mode
ellinika-c docs trust clear</code></pre>
<section class="notice"><strong>Local trust, όχι hidden magic:</strong> το signer pin αποθηκεύεται στο local documentation-data directory. Δεν επηρεάζει τα προσωπικά/local JSON packs. Ένα pin mismatch ή unsigned community commit κάνει το renderer να παραλείπει τα community packs αντί να τα εμφανίζει με warning.</section>
<p>Το repository metadata schema βρίσκεται ως <code>docs/community-manifest.schema.json</code>. Η canonical τεκμηρίωση εξακολουθεί να δουλεύει πλήρως χωρίς Git ή community packs.</p>
<h2>Γιατί αυτό ταιριάζει στον τρόπο μάθησης</h2><p>Το formal reference λέει τι εγγυάται η C. Τα community examples μπορούν να δείχνουν μικρά, πληκτρολογήσιμα προγράμματα και πρακτικές εξηγήσεις: γράψε → πρόβλεψε → τρέξε → άλλαξε → κατάλαβε. Οι προσωπικές σου σημειώσεις μπορούν να ζουν στο ίδιο UI χωρίς να γίνονται “official facts”.</p>'''
    (site/'community.html').write_text(page_shell('Community notes',community_body,data),encoding='utf-8')

    project_body = r'''<p class="eyebrow">PROJECT CONTINUITY</p><h1>Κατάσταση και συνέχεια του project</h1>
<p class="lead">Η τεκμηρίωση του project είναι μέρος του ίδιου του release. Το executable ενσωματώνει README, START-HERE, φιλοσοφία, αρχιτεκτονική, status, roadmap, αποφάσεις, ορολογία και testing/coverage.</p>
<section class="notice"><strong>Ανάκτησέ τα από οποιοδήποτε binary:</strong><pre><code>ellinika-c project ./project-state</code></pre>Το αρχείο <code>START-HERE.txt</code> περιγράφει τα πρώτα βήματα για τη μεταγλώττιση και τον έλεγχο του έργου.</section>
<h2>Αρχεία συνέχειας</h2><table><tr><th>Αρχείο</th><th>Ρόλος</th></tr>
<tr><td><code>START-HERE.txt</code></td><td>Συνοπτικός οδηγός για τη συντήρηση του έργου.</td></tr>
<tr><td><code>PHILOSOPHY.md</code></td><td>Γιατί υπάρχει το project και ποιοι κανόνες καθοδηγούν τις αποφάσεις.</td></tr>
<tr><td><code>PROGRESS.md</code></td><td>Τρέχουσα κατάσταση, δοκιμές και περιορισμοί.</td></tr>
<tr><td><code>ROADMAP.md</code></td><td>Τι ακολουθεί, με προτεραιότητες και λόγους.</td></tr>
<tr><td><code>DECISIONS.md</code></td><td>Σημαντικές αρχιτεκτονικές/γλωσσικές αποφάσεις και rationale.</td></tr>
<tr><td><code>TESTING.md</code> / <code>TEST-RESULTS.md</code></td><td>Μεθοδολογία δοκιμών και παλαιότερα αποτελέσματα.</td></tr>
<tr><td><code>TERMINOLOGY.md</code></td><td>Αποφάσεις για ελληνικούς όρους και γιατί επιλέχθηκαν.</td></tr>
<tr><td><code>COVERAGE.md</code></td><td>Machine-audited coverage και ερμηνεία των ποσοστών.</td></tr></table>'''
    (site/'project.html').write_text(page_shell('Project state', project_body, data), encoding='utf-8')
    progress_text=(ROOT/'PROGRESS.md').read_text(encoding='utf-8') if (ROOT/'PROGRESS.md').is_file() else ''
    progress_body='<p class="eyebrow">PROJECT STATUS</p><h1>Πρόοδος έργου</h1><p class="lead">Κάλυψη τεκμηρίωσης, δοκιμές και εκκρεμότητες του έργου.</p><pre><code>'+esc(progress_text)+'</code></pre>'
    (site/'progress.html').write_text(page_shell('Πρόοδος',progress_body,data),encoding='utf-8')
    platform_text=(ROOT/'PLATFORM-STATUS.md').read_text(encoding='utf-8') if (ROOT/'PLATFORM-STATUS.md').is_file() else ''
    platform_body='<p class="eyebrow">NATIVE EVIDENCE</p><h1>Platform validation</h1><p class="lead">Validated σημαίνει build + execution πάνω στο πραγματικό target, όχι απλώς cross-target compiler detection.</p><section class="notice"><strong>Dependency-free baseline validation (v0.21+):</strong><pre><code>ellinika-c platform validate --output PLATFORM-VALIDATION.json --text PLATFORM-VALIDATION.txt\nellinika-c πλατφόρμα επικύρωση --έξοδος PLATFORM-VALIDATION.json --κείμενο PLATFORM-VALIDATION.txt</code></pre>Το exact native binary κάνει hash τον εαυτό του και τρέχει το baseline smoke matrix χωρίς να απαιτεί Python στο target.</section><section><h2>Portable validation kit</h2><pre><code>ellinika-c platform kit ./validation-kit\nellinika-c πλατφόρμα κιτ ./validation-kit</code></pre><p>Τα shell/PowerShell launchers καλούν τον built-in validator. Το bundled Python harness παραμένει προαιρετικό independent maintainer cross-check.</p></section><pre><code>'+esc(platform_text)+'</code></pre>'
    (site/'platform.html').write_text(page_shell('Platform validation',platform_body,data),encoding='utf-8')

    vim_manifest_path=ROOT/'editor'/'vim'/'manifest.json'
    vim_manifest=json.loads(vim_manifest_path.read_text(encoding='utf-8')) if vim_manifest_path.is_file() else {'alias_count':aliases,'groups':{}}
    editor_manifest_path=ROOT/'editor'/'manifest.json'
    editor_manifest=json.loads(editor_manifest_path.read_text(encoding='utf-8')) if editor_manifest_path.is_file() else {'alias_count':aliases,'editors':{}}
    vim_groups=''.join(f'<tr><td><code>{esc(k)}</code></td><td>{v}</td></tr>' for k,v in vim_manifest.get('groups',{}).items() if v)
    editor_body=f'''<p class="eyebrow">EDITOR SUPPORT</p><h1>Editor syntax ecosystem</h1>
<p class="lead">Το Ελληνικά-C κρατά ένα authoritative vocabulary model και παράγει native syntax packages για Vim/Neovim, Kate, VS Code, Sublime Text και TextMate. Δεν υπάρχουν ανεξάρτητες χειροκίνητες λίστες aliases και κανένα package δεν επιβάλλει literal χρώματα.</p>
<section class="notice"><strong>{editor_manifest.get('alias_count',aliases):,} usable aliases από τον ίδιο catalog.</strong> K&R/C89/C90/C95/C99/C11/C17/C23/C2y profile/lifecycle metadata παράγεται μαζί με τα semantic groups, ενώ η κανονική C grammar παραμένει η βάση όπου το editor format το επιτρέπει.</section>
<h2>Export από το binary</h2><pre><code># Vim / Neovim
ellinika-c editor vim ~/.vim
ellinika-c editor nvim ~/.config/nvim

# Multi-editor packages
ellinika-c editor kate ./kate-syntax
ellinika-c editor vscode ./ellinika-c-vscode
ellinika-c editor sublime ./Ellinika-C
ellinika-c editor textmate ./Ellinika-C.tmbundle
ellinika-c editor all ./all-editors</code></pre>
<h2>Vim / Neovim</h2><p>Το filetype είναι <code>ellinika-c</code>. Τα <code>*.ellinika.c</code> / <code>*.ελληνικά.c</code> αναγνωρίζονται απευθείας και ordinary <code>*.c</code> files content-detect το Ελληνικά-C include. Η Vim 9.1 regression τρέχει πραγματικό syntax engine για όλα τα aliases.</p><pre><code>:EllinikaCStandard c11
:EllinikaCStandard c17
:EllinikaCStandard c23
:help ellinika-c</code></pre>
<h3>Vim semantic groups</h3><table><tr><th>Ομάδα</th><th>Aliases</th></tr>{vim_groups}</table>
<h2>Kate / KSyntaxHighlighting</h2><p>Παράγονται XML definitions για K&R, C89, C90, C95, C99, C11, C17, C23 και C2y και γίνεται include της built-in C syntax. Το default C23 profile αντιστοιχεί στα <code>*.ellinika.c</code> / <code>*.ελληνικά.c</code>. Τα styles είναι KDE semantic defaults, όχι fixed palette.</p>
<h2>Visual Studio Code</h2><p>Το package περιέχει TextMate JSON grammars για K&R/C89/C90/C95/C99/C11/C17/C23/C2y και μικρό extension helper που κοιτάζει τις πρώτες 120 γραμμές ordinary <code>.c</code> files για Ελληνικά-C include. Το command <strong>Ελληνικά-C: Select C Standard</strong> αλλάζει lifecycle profile για το τρέχον editor και δεν επαναφέρεται σιωπηρά στο save.</p>
<h2>Sublime Text 4</h2><p>Τα generated <code>.sublime-syntax</code> profiles κάνουν <code>extends</code> την built-in C syntax και prepend τα Ελληνικά-C scopes. Ένα μικρό plugin παρέχει ordinary <code>.c</code> include detection και historical/profile commands από K&R έως C23, συν C2y draft.</p>
<h2>TextMate</h2><p>Το generated <code>Ellinika-C.tmbundle</code> περιέχει εννέα plist grammars κάτω από <code>source.c.*</code>, ώστε τα συνηθισμένα C scope selectors να παραμένουν σχετικά. Τα dedicated Ελληνικά-C filenames ενεργοποιούν το C23 profile· K&R/C89/C90/C95/C99/C11/C17/C2y επιλέγονται χειροκίνητα.</p>
<h2>Runtime evidence</h2><pre><code>ellinika-c editor test all
ellinika-c editor test vim
ellinika-c editor test nvim</code></pre><p>Το εκτελέσιμο ελέγχει τη λειτουργία του Vim και του Neovim. Για τα Kate, VS Code, Sublime Text και TextMate οι αυτοματοποιημένες δοκιμές ελέγχουν τη δομή και τους κανόνες των πακέτων. Η λειτουργία τους μέσα σε κάθε εφαρμογή απαιτεί ξεχωριστή δοκιμή.</p>
<section class="warning subtle"><strong>Evidence rule:</strong> generated + structurally validated δεν σημαίνει native editor runtime validated. Στο τρέχον Linux host, Vim 9.1 έχει πραγματικό runtime evidence· Neovim και τα νέα GUI targets παραμένουν ξεχωριστό feedback/evidence track μέχρι να εκτελεστούν.</section>'''
    (site/'editor.html').write_text(page_shell('Editor syntax ecosystem',editor_body,data),encoding='utf-8')

    # Embed the real repository examples into the generated manual so examples
    # cannot drift away from the source files users can compile.
    example_info={
      'shorthand.c':('Πλήρεις και σύντομες γραφές','Οι δύο γραφές για dsqrt και truncl στο ίδιο πρόγραμμα C23.'),
      'hello.c':('Γεια σου κόσμε','Το ελάχιστο πρόγραμμα και η βασική έξοδος.'),
      'bridge_to_c.c':('Γέφυρα προς συμβατική C','Παράδειγμα για `ellinika-c explain` και `ellinika-c translate`.'),
      'euler1.c':('Project Euler #1','Ένα μικρό πρόβλημα λογικής με loop, modulo και συσσώρευση.'),
      'pointers.c':('Pointers και μνήμη','Δυναμική δέσμευση, indexing και αποδέσμευση.'),
      'selection_and_loops.c':('Επιλογή και βρόχοι','if/switch/for/while σε Ελληνικά-C.'),
      'strings.c':('Strings','Βασικές λειτουργίες συμβολοσειρών της C.'),
      'structures.c':('Structs','Ομαδοποίηση πεδίων με δομή.'),
      'fixed_integers.c':('Ακέραιοι σταθερού πλάτους','`stdint.h` types, limits και `inttypes.h` format macros σε πραγματικό παράδειγμα.'),
      'wide_text.c':('Wide text','`wchar_t` και μέτρηση wide-string στοιχείων.'),
      'time_basics.c':('Χρόνος και ημερομηνία','Βασική χρήση `time`, `gmtime` και `strftime` με ελληνικά aliases.'),
      'float_limits.c':('Όρια κινητής υποδιαστολής','`float.h`: radix, precision, epsilon, normal minimum, true minimum και subnormal support.'),
      'numerics.c':('Αριθμητικές οικογένειες','`math.h`: οι float/double/long double παραλλαγές με ρητή ελληνική ορολογία ακρίβειας.'),
      'complex_numbers.c':('Μιγαδικοί αριθμοί','`complex.h`: μέτρο, πραγματικό και φανταστικό μέρος με πραγματική C σημασιολογία.'),
      'variadic_locale.c':('Variadic ορίσματα και locale','`stdarg.h` και `locale.h`: μεταβλητά ορίσματα και η καθολική κατάσταση locale της C.'),
      'atomics.c':('Ατομικές πράξεις','`stdatomic.h`: πραγματικές C11 atomics και ρητή memory ordering χωρίς να κρύβεται το C memory model.'),
      'bits_checked.c':('Bits και ελεγμένη αριθμητική','C23 `stdbit.h` και `stdckdint.h`: bit utilities και overflow-aware arithmetic.'),
      'type_generic_math.c':('Type-generic μαθηματικά','`tgmath.h`: το ίδιο ελληνικό όνομα επιλέγει float/double/long double implementation από τον τύπο.'),
      'stddef_limits.c':('Όρια και layout τύπων','`limits.h` και `stddef.h`: εύρος ακεραίων, bits ανά char και `offsetof` σε πραγματική δομή.'),
    }
    parts=['<p class="eyebrow">EXAMPLES</p><h1>Πλήρη παραδείγματα</h1><p class="lead">Αυτά είναι τα ίδια source files που δοκιμάζονται από το test suite. Μπορείς να τα αντιγράψεις αυτούσια και να τα μεταγλωττίσεις με <code>ellinika-c compile</code>.</p>']
    for ep in sorted((ROOT/'examples').glob('*.c')):
        title,desc=example_info.get(ep.name,(ep.stem,'Παράδειγμα Ελληνικά-C.'))
        code=ep.read_text(encoding='utf-8')
        parts.append(f'<section id="ex-{esc(ep.stem)}"><h2>{esc(title)} <span class="count">{esc(ep.name)}</span></h2><p>{esc(desc)}</p><pre class="example"><code>{esc(code)}</code></pre><p><code>ellinika-c compile {esc(ep.name)} -o {esc(ep.stem)}</code></p></section>')
    (site/'examples.html').write_text(page_shell('Παραδείγματα',''.join(parts),data),encoding='utf-8')

    libs=[e for e in entries if e['category'].startswith('library/')]
    byh=defaultdict(list)
    for e in libs: byh[e.get('header') or '(χωρίς header)'].append(e)
    parts=['<p class="eyebrow">STANDARD LIBRARY</p><h1>Τυπική βιβλιοθήκη</h1><p class="lead">Οι λειτουργίες οργανώνονται ανά C header, όπως σε τεχνικό reference, αλλά οι σελίδες τους ακολουθούν πιο διδακτική δομή τύπου manual.</p>']
    for h in sorted(byh):
        parts.append(f'<section id="h-{esc(h.replace(".","-"))}"><h2><code>&lt;{esc(h)}&gt;</code> <span class="count">{len(byh[h])} λήμματα</span></h2><div class="cards">'+''.join(entry_card(e) for e in byh[h])+'</div></section>')
    (site/'library.html').write_text(page_shell('Τυπική βιβλιοθήκη',''.join(parts),data),encoding='utf-8')

    # Header index and explicit honesty about per-header completeness.
    hdr_counts=Counter(e.get('header') for e in entries if e.get('header'))
    rows=[]
    for h in C23_HEADERS:
        n=hdr_counts.get(h,0)
        audited=cov.get('major_headers',{}).get(h)
        if audited:
            status=f"ελεγμένο {audited['covered']}/{audited['total']}" + (' ✓' if not audited['missing'] else '')
            optional_profiles=cov.get('conditional_header_audits',{}).get(h,{})
            if optional_profiles:
                status += ' · ' + ' · '.join(f"optional {obj['covered']}/{obj['total']}" for obj in optional_profiles.values())
        else:
            status='έχει λήμματα — όχι ακόμη πλήρες audit' if n else 'εκκρεμεί ανάπτυξη'
        hp='headers/'+h.replace('.h','')+'.html'
        rows.append(f'<tr><td><a href="{hp}"><code>&lt;{esc(h)}&gt;</code></a></td><td>{n}</td><td>{status}</td></tr>')
    body='''<p class="eyebrow">HEADERS</p><h1>Χάρτης της τυπικής βιβλιοθήκης</h1><p class="lead">Ο πίνακας καλύπτει και τα 31 C23 standard headers με explicit standards-facing audit. Primary και compatibility/conditional profiles εμφανίζονται χωριστά ώστε ένα ιστορικό ή opt-in interface να μη βαφτίζεται primary C23 API.</p><table><thead><tr><th>Header</th><th>Λήμματα</th><th>Κατάσταση</th></tr></thead><tbody>'''+''.join(rows)+'''</tbody></table>'''
    (site/'headers.html').write_text(page_shell('Headers',body,data),encoding='utf-8')

    # Dedicated per-header pages: a cppreference-like map with PHP-manual-like
    # teaching context and direct links to every Greek/C symbol page.
    guides_path=ROOT/'docs'/'header-guides.json'
    header_guides=json.loads(guides_path.read_text(encoding='utf-8')) if guides_path.exists() else {}
    for h in C23_HEADERS:
        subset=[e for e in entries if e.get('header')==h]
        audited=cov.get('major_headers',{}).get(h)
        standards=sorted({e.get('standard','') for e in subset if e.get('standard')})
        cats_here=sorted({cats.get(e['category'],e['category']) for e in subset})
        status=(f'<strong>{audited["covered"]}/{audited["total"]}</strong> primary symbols documented' if audited else 'Header represented; exact symbol audit is still pending.')
        if audited and not audited['missing']: status+=' <span class="audit-ok">✓</span>'
        missing=''
        if audited and audited['missing']:
            missing='<div class="warning"><strong>Λείπουν:</strong> '+', '.join(f'<code>{esc(x)}</code>' for x in audited['missing'])+'</div>'
        optional_html=''
        for label,obj in cov.get('conditional_header_audits',{}).get(h,{}).items():
            opt_missing=', '.join(f'<code>{esc(x)}</code>' for x in obj['missing']) if obj['missing'] else 'κανένα'
            optional_html += f'<section class="notice"><strong>Conditional audit — {esc(label)}:</strong> {obj["covered"]}/{obj["total"]}. Λείπουν: {opt_missing}. Αυτό το profile δεν μετρά στο primary ποσοστό επειδή απαιτεί opt-in/implementation support.</section>'
        cards=''.join(entry_card(e, '../') for e in subset) if subset else '<p>Δεν υπάρχουν ακόμη λήμματα.</p>'
        guide=header_guides.get(h,{})
        detailed=''
        if guide:
            detailed=f'''<section class="manual-section"><h2>Purpose / Σκοπός</h2>
            <p><strong>EL:</strong> {esc(guide.get('el',''))}</p><p><strong>EN:</strong> {esc(guide.get('en',''))}</p>
            <h2>History and evolution / Ιστορία και εξέλιξη</h2>
            <p><strong>EL:</strong> {esc(guide.get('history_el',''))}</p>
            <p><strong>EN:</strong> {esc(guide.get('history_en',''))}</p>
            <h2>Executable example / Εκτελέσιμο παράδειγμα</h2>
            <p>{esc(guide.get('label_el',''))}</p><p class="english">{esc(guide.get('label_en',''))}</p>
            <h3>Ελληνικά-C</h3><pre class="example"><code>{esc(guide.get('source_el',''))}</code></pre>
            <h3>ISO C</h3><pre class="example"><code>{esc(guide.get('source_c',''))}</code></pre></section>'''
        hbody=f'''<p class="crumb"><a href="../headers.html">Headers</a> / &lt;{esc(h)}&gt;</p>
<p class="eyebrow">STANDARD HEADER</p><h1><code>&lt;{esc(h)}&gt;</code></h1>
<p class="lead">Ελληνική επιφάνεια τεκμηρίωσης πάνω από το πραγματικό standard header <code>&lt;{esc(h)}&gt;</code>. Οι aliases δεν επανυλοποιούν τη βιβλιοθήκη· καταλήγουν στα κανονικά C symbols της τοπικής libc.</p>
<div class="stats"><div><strong>{len(subset)}</strong><span>λήμματα αυτού του header</span></div><div><strong>{status}</strong><span>κατάσταση audit</span></div></div>
<section><h2>Πώς να το χρησιμοποιήσεις</h2><pre><code>#include &lt;ellinika-c/ελληνικά.h&gt;

/* ή μόνο το συγκεκριμένο wrapper: */
#include &lt;ellinika-c/{esc(wrapper_for(h))}&gt;</code></pre>
<p>Standards που εμφανίζονται στα λήμματα: {esc(', '.join(standards) or '—')}. Θεματικές: {esc(', '.join(cats_here) or '—')}.</p>{missing}</section>
{detailed}
<section><h2>Λήμματα / Reference entries</h2><div class="cards">{cards}</div></section>
{optional_html}
<section class="notice"><strong>Σημασιολογία:</strong> κάθε alias παραπέμπει στο πραγματικό symbol της C. Διαθεσιμότητα C23/optional interfaces εξαρτάται από compiler και libc· δες το πεδίο Φορητότητα στο αντίστοιχο λήμμα.</section>'''
        (hdrdir/(h.replace('.h','')+'.html')).write_text(page_shell('&lt;'+h+'&gt;',hbody,data,rel='../'),encoding='utf-8')

    def audit_block(name,obj):
        missing=obj['missing']; cls='ok' if not missing else 'partial'
        details='<p class="audit-missing"><strong>Λείπουν:</strong> '+', '.join(f'<code>{esc(x)}</code>' for x in missing)+'</p>' if missing else '<p class="audit-ok">Δεν λείπει κανένα όνομα από αυτό το manifest.</p>'
        return f'<article class="audit {cls}"><h2>{esc(name)}</h2><div class="meter"><strong>{obj["covered"]}/{obj["total"]}</strong></div>{details}</article>'
    body='''<p class="eyebrow">AUDIT</p><h1>Κάλυψη αναφοράς</h1><p class="lead">Αυτός ο έλεγχος παράγεται από τον ίδιο κατάλογο που παράγει headers, CLI, man pages και HTML. Έτσι η λέξη “πλήρες” μπορεί να ελεγχθεί μηχανικά.</p>'''
    body += audit_block('C23 core keywords',cov['keywords'])+audit_block('Conditionally-supported keywords',cov['conditional_keywords'])+audit_block('Preprocessor tokens',cov['preprocessor'])
    body += '<h2>Symbol-by-symbol header audits</h2><p>Τα παρακάτω headers έχουν πλέον ρητό primary-symbol manifest. Optional Annex K και conditionally enabled IEC extensions αναφέρονται χωριστά και δεν κρύβονται μέσα στο ποσοστό.</p>'
    for h,obj in cov.get('major_headers',{}).items(): body += audit_block('<'+h+'> primary C23 surface',obj)
    if cov.get('conditional_header_audits'):
        body += '<h2>Conditional / opt-in audits</h2><p>Αυτά τα interfaces είναι τυποποιημένα αλλά απαιτούν feature opt-in ή συγκεκριμένη implementation υποστήριξη. Δεν αυξάνουν ούτε μειώνουν το primary ποσοστό.</p>'
        for h,profiles in cov['conditional_header_audits'].items():
            for label,obj in profiles.items(): body += audit_block(f'<{h}> — {label}',obj)
    evo=cov['standard_evolution']
    body += '<h2>Standards-evolution audits</h2>'
    body += '<article class="audit ok"><h2>K&R / C89 / C90 historical baselines</h2><div class="meter"><strong>documented</strong></div><p>K&R is pre-standard; C89 is the ANSI baseline and C90 its first ISO edition.</p></article>'
    body += f'<article class="audit ok"><h2>C95 Amendment 1 major changes</h2><div class="meter"><strong>{evo["c95"]["documented"]}/{evo["c95"]["total"]}</strong></div></article>'
    body += f'<article class="audit ok"><h2>C99 major edition changes</h2><div class="meter"><strong>{evo["c99"]["documented"]}/{evo["c99"]["total"]}</strong></div></article>'
    body += f'<article class="audit ok"><h2>C11 major edition changes</h2><div class="meter"><strong>{evo["c11"]["documented"]}/{evo["c11"]["total"]}</strong></div></article>'
    body += f'<article class="audit ok"><h2>C17 incorporated defect reports</h2><div class="meter"><strong>{evo["c17"]["documented"]}/{evo["c17"]["total"]}</strong></div><p>Annex M: 0 major edition changes; corrections/clarifications are audited through the C17-incorporated DR ledger.</p></article>'
    body += f'<article class="audit ok"><h2>C23 major edition changes</h2><div class="meter"><strong>{evo["c23"]["documented"]}/{evo["c23"]["total"]}</strong></div></article>'
    body += f'<article class="audit ok"><h2>C23 lifecycle cross-check</h2><div class="meter"><strong>{evo["c23_lifecycle_removed"]["documented"]}/{evo["c23_lifecycle_removed"]["total"]} removed · {evo["c23_lifecycle_deprecated"]["documented"]}/{evo["c23_lifecycle_deprecated"]["total"]} deprecated</strong></div></article>'
    body += '<section class="notice"><strong>Σημαντικό:</strong> Η keyword/preprocessor κάλυψη είναι ονομαστικά ελέγξιμη. Η βιβλιοθήκη είναι μεγαλύτερη: σε αυτή την έκδοση πολλοί headers έχουν σημαντική αλλά ακόμη όχι 100% symbol-by-symbol κάλυψη. Ο πίνακας Headers δείχνει πού βρισκόμαστε.</section>'
    (site/'coverage.html').write_text(page_shell('Κάλυψη',body,data),encoding='utf-8')
    (site/'coverage-data.json').write_text(json.dumps(cov,ensure_ascii=False,indent=2),encoding='utf-8')

    body='''<p class="eyebrow">SEARCH</p><h1>Αναζήτηση</h1><p class="lead">Αναζήτησε ελληνικό όνομα, κανονικό C symbol, εναλλακτική ορθογραφία, header, standard ή περιγραφή.</p><div class="search-tools"><div class="searchbox"><input id="search-page-input" type="search" placeholder="Αναζήτηση…" autofocus></div><select id="category-filter"><option value="">Όλες οι κατηγορίες</option></select><select id="standard-filter"><option value="">Όλα τα standards</option></select></div><div id="search-page-results" class="search-results"></div>'''
    (site/'search.html').write_text(page_shell('Αναζήτηση',body,data),encoding='utf-8')

    byid={e['id']:e for e in entries}
    for e in entries:
        related=[]
        for rid in e.get('related',[]):
            r=byid.get(rid) or next((x for x in entries if x['c']==rid),None)
            if r: related.append(f'<a href="{slug(r)}"><code>{esc(r["greek"])}</code> <span>→ {esc(r["c"])}</span></a>')
        header=f'<code>&lt;{esc(e["header"])}&gt;</code>' if e.get('header') else 'πυρήνας/σύνταξη γλώσσας'
        ids=[]
        def addsec(label,html_):
            sid='s'+str(len(ids)+1); ids.append((sid,label)); return f'<section id="{sid}" class="manual-section"><h2>{esc(label)}</h2>{html_}</section>'
        content=''
        content+=addsec('Description / Περιγραφή',f'<p>{inline(e["summary_el"])}</p><p class="english">{inline(english_summary(e) or "English translation pending / Εκκρεμεί αγγλική μετάφραση.")}</p>')
        if e.get('syntax'): content+=addsec('Syntax / Σύνταξη',f'<pre><code>{esc(e["syntax"])}</code></pre>')
        if e.get('params'):
            params='<dl class="params">'+''.join(f'<dt><code>{esc(a)}</code></dt><dd>{inline(b)}</dd>' for a,b in e['params'])+'</dl>'
            content+=addsec('Parameters / Παράμετροι',params)
        if e.get('returns_el') or e.get('returns_en'):
            content+=addsec('Return value / Τιμή επιστροφής',
                ('<p><strong>EL:</strong> '+inline(e.get('returns_el',''))+'</p>' if e.get('returns_el') else '')+
                ('<p><strong>EN:</strong> '+inline(e.get('returns_en',''))+'</p>' if e.get('returns_en') else ''))
        if e.get('c_declaration'):
            content+=addsec('C synopsis / Σύνοψη C',f'<pre><code>{esc(e["c_declaration"])}</code></pre>')
        exs=e.get('examples') or ([] if not e.get('example') else [{'title':'Παράδειγμα #1','code':e['example']}])
        if exs:
            html_examples=[]
            for ix,ex in enumerate(exs,1):
                title=ex.get('title') or f'Παράδειγμα #{ix}'
                out=[f'<div class="example-block"><h3 class="example-title">{esc(title)}</h3>']
                if ex.get('code'):out.append(f'<h4>Ελληνικά-C — Greek source</h4><pre class="example"><code>{esc(ex["code"])}</code></pre>')
                if ex.get('c_code'):out.append(f'<h4>C — Equivalent C source</h4><pre class="example"><code>{esc(ex["c_code"])}</code></pre>')
                if ex.get('stdin'):out.append(f'<h4>Standard input / Τυπική είσοδος</h4><pre>{esc(ex["stdin"])}</pre>')
                if ex.get('alternate_stdout'):out.append('<h4>Other valid output / Άλλη έγκυρη έξοδος</h4><pre>'+esc(''.join(ex['alternate_stdout']))+'</pre>')
                if ex.get('expected') or ex.get('expected_verified'):
                    out.append(f'<div class="example-output"><strong>Expected / Αναμενόμενο</strong><pre><code>{esc(ex.get("expected") or "(empty / κενή)")}</code></pre></div>')
                if ex.get('expected_scope'):out.append(f'<p>Output conditions / Προϋποθέσεις εξόδου: {esc(ex["expected_scope"])}</p>')
                if ex.get('expected_stderr'):out.append(f'<p>Expected stderr / Αναμενόμενα διαγνωστικά: {esc(ex["expected_stderr"])}</p>')
                if not ex.get('c_code'):out.append('<p class="muted">Fragment, not a standalone program / Απόσπασμα, όχι αυτοτελές πρόγραμμα.</p>')
                if ex.get('why_el'):out.append(f'<p><strong>Γιατί:</strong> {esc(ex["why_el"])}</p>')
                if ex.get('why_en'):out.append(f'<p><strong>Why:</strong> {esc(ex["why_en"])}</p>')
                out.append('</div>')
                html_examples.append(''.join(out))
            content+=addsec('Examples / Παραδείγματα','<div class="practice-box"><strong>Learn by doing / Μάθε γράφοντας:</strong> Type the Ελληνικά-C version, predict its output, run it, compare the conventional C version, then change one input. / Γράψε την ελληνική εκδοχή, πρόβλεψε το αποτέλεσμα, τρέξ’ την, σύγκρινε με την C και άλλαξε μία είσοδο.</div>'+''.join(html_examples))
        if e.get('notes_el') or e.get('notes_en'):
            content+=addsec('Notes / Σημειώσεις',
                ('<p><strong>EL:</strong> '+inline(e.get('notes_el',''))+'</p>' if e.get('notes_el') else '')+
                ('<p><strong>EN:</strong> '+inline(e.get('notes_en',''))+'</p>' if e.get('notes_en') else ''))
        if e.get('history_el') or e.get('history_en'):
            content+=addsec('History / Ιστορία',
                ('<p><strong>EL:</strong> '+inline(e.get('history_el',''))+'</p>' if e.get('history_el') else '')+
                ('<p><strong>EN:</strong> '+inline(e.get('history_en',''))+'</p>' if e.get('history_en') else ''))
        if e.get('warning_el') or e.get('warning_en'):
            content+=addsec('Warnings / Προσοχή', '<div class="warning">'+
                ('<p><strong>EL:</strong> '+inline(e.get('warning_el',''))+'</p>' if e.get('warning_el') else '')+
                ('<p><strong>EN:</strong> '+inline(e.get('warning_en',''))+'</p>' if e.get('warning_en') else '')+'</div>')
        if e.get('exercises_el') or e.get('exercises_en'):
            content+=addsec('Practice / Εξάσκηση',
                ('<p><strong>EL:</strong> '+inline(e.get('exercises_el',''))+'</p>' if e.get('exercises_el') else '')+
                ('<p><strong>EN:</strong> '+inline(e.get('exercises_en',''))+'</p>' if e.get('exercises_en') else ''))
        if e.get('portability_el') or e.get('portability_en'): content+=addsec('Portability / Φορητότητα', ''.join(f'<p lang="{lang}">{inline(e.get("portability_"+lang,""))}</p>' for lang in ('el','en') if e.get('portability_'+lang)))
        aliases=e.get('c_aliases') or []
        if e.get('legacy_greek'):
            content+=addsec('Παλαιότερη γραφή', '<code>'+esc(e['legacy_greek'])+'</code>')
        if e.get('short'):
            content+=addsec('Σύντομη γραφή',f'<pre><code>#define {esc(e["short"])} {esc(e["c"])}</code></pre>')
        if aliasable(e):
            alts=(' Εναλλακτικές C ορθογραφίες: '+', '.join(f'<code>{esc(x)}</code>' for x in aliases)+'.') if aliases else ''
            content+=addsec('Αντιστοίχιση Ελληνικά-C',f'<pre><code>#define {esc(e["greek"])} {esc(e["c"])}</code></pre><p>Η αντιστοίχιση είναι λεξιλογική: δεν αλλάζει τη C.{alts}</p>')
        else:
            content+=addsec('Αντιστοίχιση Ελληνικά-C','<div class="notice"><strong>Τεκμηρίωση μόνο.</strong> Αυτό είναι έννοια ή σύνταξη που δεν μπορεί να μετονομαστεί αξιόπιστα με ένα απλό header macro. Η ελληνική ονομασία υπάρχει για μάθηση και αναζήτηση.</div>')
        if related: content+=addsec('See also / Δείτε επίσης','<div class="see-also">'+' '.join(related)+'</div>')
        content+=addsec('References / Πηγές', '<p><a href="../sources.html">Project source register / Κατάλογος πηγών</a></p>' + (f'<p><a href="../headers/{esc(e["header"].replace(".h",""))}.html">Header guide / Οδηγός κεφαλίδας</a></p>' if e.get('header') in C23_HEADERS else ''))
        toc=''.join(f'<a href="#{sid}">{esc(label)}</a>' for sid,label in ids) + '<a href="#community">Community / local</a>'
        alias_badge=badge('alias διαθέσιμο','alias') if aliasable(e) else badge('τεκμηρίωση μόνο','doc')
        alt_c=''.join(f'<code>{esc(x)}</code>' for x in aliases)
        body=f'''<p class="crumb"><a href="../legacy.html">Αναφορά</a> / {esc(cats.get(e['category'],e['category']))}</p>
<div class="entry-head"><div><h1><code>{esc(e['greek'])}</code> <span class="arrow">→</span> <code>{esc(e['c'])}</code></h1><div class="badges">{badge(e['standard'],'std')}{alias_badge}{badge('<'+e['header']+'>','header') if e.get('header') else ''}</div></div></div>
{('<p class="alternate-c">Επίσης στη C: '+alt_c+'</p>') if alt_c else ''}{content}
<section id="community" class="manual-section community-section"><h2>Community & τοπικές σημειώσεις</h2><div id="community-notes"><p class="muted">Δεν έχουν φορτωθεί εξωτερικές σημειώσεις για αυτό το λήμμα.</p></div></section>
<div class="warning subtle"><strong>Κανόνας:</strong> το Ελληνικά-C δεν αλλάζει τη σημασιολογία, τα όρια, το memory model ή την undefined behavior του αντίστοιχου C construct/function.</div>'''
        (ref/slug(e)).write_text(page_shell(e['greek'],body,data,rel='../',toc=toc,target=e['c']),encoding='utf-8')

    idx=[]
    for e in entries:
        idx.append({'greek':e['greek'],'c':e['c'],'short':e.get('short',''),'aliases':(e.get('c_aliases') or [])+[e[k] for k in ('short','legacy_greek') if e.get(k)],'category':cats.get(e['category'],e['category']),'category_key':e['category'],'summary':e['summary_el'],'summary_en':english_summary(e),'header':e.get('header') or '', 'standard':e['standard'],'kind':e['kind'],'url':'reference/'+slug(e)})
    (site/'search-index.js').write_text('window.ELLINIKA_SEARCH_INDEX = '+json.dumps(idx,ensure_ascii=False)+';\n',encoding='utf-8')
    (site/'search-index.json').write_text(json.dumps(idx,ensure_ascii=False,indent=2),encoding='utf-8')
    (site/'search.js').write_text(r'''(() => {
  const data = window.ELLINIKA_SEARCH_INDEX || [];
  const escapeHtml = s => String(s).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
  const norm = s => (s || '').toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g,'');
  const score = (row,q) => {
    const g=norm(row.greek), c=norm(row.c), aliases=(row.aliases||[]).map(norm), cat=norm(row.category), text=norm(row.summary+' '+row.summary_en+' '+row.header+' '+row.standard+' '+row.kind);
    if(g===q||c===q||aliases.includes(q)) return 120;
    if(g.startsWith(q)||c.startsWith(q)||aliases.some(x=>x.startsWith(q))) return 85;
    if(g.includes(q)||c.includes(q)||aliases.some(x=>x.includes(q))) return 60;
    if(cat.includes(q)) return 30;
    if(text.includes(q)) return 15;
    return 0;
  };
  const render=(box,q,limit=100,cat='',std='')=>{
    q=norm(q.trim()); cat=cat||''; std=std||'';
    if(!q && !cat && !std){box.innerHTML=''; return;}
    const rows=data.map(x=>[q?score(x,q):1,x]).filter(([s,x])=>s && (!cat||x.category_key===cat) && (!std||x.standard===std)).sort((a,b)=>b[0]-a[0]||a[1].greek.localeCompare(b[1].greek,'el')).slice(0,limit);
    box.innerHTML = rows.length ? rows.map(([,x])=>`<a class="result" href="${x.url}"><strong>${x.greek}</strong><code>${x.c}</code><span>${x.standard}${x.header?' · &lt;'+x.header+'&gt;':''}</span><small>${escapeHtml(x.summary)}<br>${escapeHtml(x.summary_en||'')}</small></a>`).join('') : '<p class="no-results">Δεν βρέθηκαν αποτελέσματα.</p>';
  };
  const quick=document.querySelector('#quick-search'), qout=document.querySelector('#quick-results');
  if(quick&&qout) quick.addEventListener('input',()=>render(qout,quick.value,8));
  const full=document.querySelector('#search-page-input'), fout=document.querySelector('#search-page-results'), cf=document.querySelector('#category-filter'), sf=document.querySelector('#standard-filter');
  if(cf){ [...new Map(data.map(x=>[x.category_key,x.category])).entries()].sort((a,b)=>a[1].localeCompare(b[1],'el')).forEach(([v,t])=>cf.add(new Option(t,v))); }
  if(sf){ [...new Set(data.map(x=>x.standard))].sort().forEach(x=>sf.add(new Option(x,x))); }
  if(full&&fout){ const go=()=>render(fout,full.value,300,cf?.value||'',sf?.value||''); full.addEventListener('input',go); cf?.addEventListener('change',go); sf?.addEventListener('change',go); const p=new URLSearchParams(location.search).get('q'); if(p){full.value=p;go();} }
  document.addEventListener('keydown',e=>{ if(e.key==='/' && !/INPUT|TEXTAREA|SELECT/.test(document.activeElement?.tagName||'')){ e.preventDefault(); (full||quick||document.querySelector('input[type=search]'))?.focus(); } });
  document.querySelectorAll('pre.example').forEach(pre=>{ const b=document.createElement('button'); b.className='copy-code'; b.type='button'; b.textContent='Αντιγραφή'; b.addEventListener('click',async()=>{ try{ await navigator.clipboard.writeText(pre.innerText); b.textContent='Αντιγράφηκε'; setTimeout(()=>b.textContent='Αντιγραφή',1200); }catch(_){ b.textContent='Δεν ήταν δυνατή'; } }); pre.parentNode.insertBefore(b,pre); });
})();
''',encoding='utf-8')
    (site/'community-data.js').write_text('window.ELLINIKA_DOC_PACKS = [];\n',encoding='utf-8')
    (site/'theme.js').write_text(r'''(() => {
  const root=document.documentElement, select=document.querySelector('#theme-select');
  const allowed=new Set(['system','light','dark']);
  let theme='system'; try{ theme=localStorage.getItem('ellinika-c-theme')||root.dataset.theme||'system'; }catch(_){}
  if(!allowed.has(theme)) theme='system'; root.dataset.theme=theme; if(select) select.value=theme;
  if(select) select.addEventListener('change',()=>{ const t=allowed.has(select.value)?select.value:'system'; root.dataset.theme=t; try{localStorage.setItem('ellinika-c-theme',t);}catch(_){} });
})();
''',encoding='utf-8')
    (site/'community.js').write_text(r'''(() => {
  const packs=Array.isArray(window.ELLINIKA_DOC_PACKS)?window.ELLINIKA_DOC_PACKS:[];
  const target=document.body?.dataset?.docTarget, box=document.querySelector('#community-notes');
  if(!target||!box) return;
  const esc=s=>String(s===null||s===undefined?'':s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
  const matching=packs.filter(p=>p&&String(p.target||'')===target&&Array.isArray(p.entries));
  if(!matching.length) return;
  let html='';
  for(const p of matching){
    const layer=p._ellinika_layer==='community'?'community repo':(p._ellinika_layer==='local'?'local':'external'); const hash=p._ellinika_sha256?` · sha256 ${p._ellinika_sha256.slice(0,12)}…`:''; const auth=p._ellinika_authenticity?` · ${p._ellinika_authenticity}`:''; const provenance=`${layer}${auth} · ${p.source||'unspecified source'}${p.revision?' · '+p.revision:''}${hash}`;
    for(const e of p.entries){
      if(!e||!e.text) continue;
      const type=e.type||'note';
      html+=`<article class="community-note community-${esc(type)}"><div class="community-meta"><span class="badge community-badge">${esc(type)}</span>${esc(provenance)}${e.author?' · '+esc(e.author):''}</div>${e.title?`<h3>${esc(e.title)}</h3>`:''}<p>${esc(e.text).replace(/\n/g,'<br>')}</p>${e.code?`<pre class="example"><code>${esc(e.code)}</code></pre>`:''}${e.output?`<div class="example-output"><strong>Αναμενόμενο αποτέλεσμα</strong><pre><code>${esc(e.output)}</code></pre></div>`:''}</article>`;
    }
  }
  if(html) box.innerHTML='<div class="community-disclaimer"><strong>Προέλευση:</strong> τα παρακάτω είναι εξωτερικές community/local σημειώσεις. Συμπληρώνουν αλλά δεν αντικαθιστούν την canonical Ελληνικά-C/C αναφορά.</div>'+html;
})();
''',encoding='utf-8')
    (site/'style.css').write_text(r''':root{--bg:#f3f5f4;--panel:#fff;--panel2:#f7f9f8;--ink:#252b2c;--muted:#687475;--line:#d9dfdc;--link:#246e70;--link-hover:#174f51;--accent:#2d7d78;--accent2:#ad6330;--code:#edf2f0;--code-block:#202827;--code-ink:#edf5f2;--warn:#fff3d6;--note:#e9f4f2;--ok:#e8f5ec;--top:#253130;--top-ink:#f7fbfa;--shadow:0 1px 2px rgba(22,38,35,.08)}html[data-theme="light"]{color-scheme:light}html[data-theme="dark"]{color-scheme:dark;--bg:#151b1a;--panel:#1d2524;--panel2:#202a28;--ink:#edf3f1;--muted:#aab7b3;--line:#394744;--link:#7fc9c3;--link-hover:#a4dfda;--accent:#63b7b0;--accent2:#df9862;--code:#2a3533;--code-block:#0f1514;--code-ink:#edf7f4;--warn:#3b3020;--note:#1d3734;--ok:#20372a;--top:#0d1413;--top-ink:#f4faf8;--shadow:none}@media(prefers-color-scheme:dark){html[data-theme="system"]{color-scheme:dark;--bg:#151b1a;--panel:#1d2524;--panel2:#202a28;--ink:#edf3f1;--muted:#aab7b3;--line:#394744;--link:#7fc9c3;--link-hover:#a4dfda;--accent:#63b7b0;--accent2:#df9862;--code:#2a3533;--code-block:#0f1514;--code-ink:#edf7f4;--warn:#3b3020;--note:#1d3734;--ok:#20372a;--top:#0d1413;--top-ink:#f4faf8;--shadow:none}}*{box-sizing:border-box}html{scroll-behavior:smooth}body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.62 system-ui,-apple-system,"Segoe UI",sans-serif}a{color:var(--link)}a:hover{color:var(--link-hover)}.top{min-height:64px;background:var(--top);color:var(--top-ink);display:flex;align-items:center;gap:24px;padding:8px 26px;position:sticky;top:0;z-index:30;box-shadow:0 1px 0 rgba(255,255,255,.06)}.top-brand{color:var(--top-ink)!important;font-weight:800;text-decoration:none;font-size:21px;letter-spacing:-.02em}.top-brand small{font-weight:500;font-size:12px;opacity:.72;margin-left:4px}.top-tagline{color:#c7d1ce;font-size:13px}.top-actions{margin-left:auto;display:flex;align-items:center;gap:18px}.top-search{color:#e6efed;text-decoration:none;font-size:14px}.theme-control{display:flex;align-items:center;gap:7px;font-size:12px;color:#d7e0de}.theme-control select{font:inherit;color:var(--top-ink);background:#374442;border:1px solid #566561;border-radius:4px;padding:5px 7px}.layout{display:grid;grid-template-columns:275px minmax(0,980px) 205px;max-width:1540px;margin:auto;align-items:start}.layout>aside{padding:25px 18px;border-right:1px solid var(--line);min-height:calc(100vh - 64px);position:sticky;top:64px;max-height:calc(100vh - 64px);overflow:auto;background:var(--bg)}.layout>aside a,.page-toc a{display:block;padding:5px 9px;color:var(--muted);text-decoration:none;border-radius:3px;font-size:14px}.layout>aside a:hover,.page-toc a:hover{background:var(--panel2);color:var(--link)}.brand{font-size:18px!important;font-weight:800;margin-bottom:12px;color:var(--ink)!important}.nav-heading{font-size:11px;text-transform:uppercase;letter-spacing:.1em;color:var(--muted);margin:19px 9px 5px}.page-toc{padding:25px 8px;position:sticky;top:64px;max-height:calc(100vh - 64px);overflow:auto}.page-toc a{border-left:2px solid var(--line);border-radius:0}.page-toc a:hover{border-color:var(--accent)}main{padding:38px clamp(28px,4vw,68px) 64px;min-width:0;background:var(--panel);min-height:calc(100vh - 64px);box-shadow:var(--shadow)}.hero{padding-bottom:28px}.hero h1{font-size:46px;margin:.08em 0}.lead{font-size:19px;max-width:800px;color:var(--muted)}.eyebrow{font-size:11px;letter-spacing:.18em;font-weight:800;color:var(--accent);margin-bottom:5px}.crumb{font-size:13px;color:var(--muted);margin-bottom:24px}h1,h2,h3,h4{line-height:1.23;letter-spacing:-.012em}h1{font-size:38px}h2{font-size:25px;margin-top:44px;border-bottom:1px solid var(--line);padding-bottom:8px}h3{margin-top:27px}p{max-width:78ch}.manual-section{scroll-margin-top:82px}.notice,.warning,.practice-box,.community-disclaimer{padding:14px 18px;margin:20px 0;border-radius:3px}.notice{background:var(--note);border-left:4px solid var(--accent)}.warning{background:var(--warn);border-left:4px solid #b17a20}.warning.subtle{background:var(--panel2);border-color:#8b9693;color:var(--muted)}.practice-box{background:var(--panel2);border:1px solid var(--line);border-left:4px solid var(--accent2)}.cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(290px,1fr));gap:12px}.entry-card{background:var(--panel);border:1px solid var(--line);border-radius:4px;padding:15px;box-shadow:var(--shadow)}.entry-card h3{margin:0 0 7px;font-size:17px}.entry-card h3 a{text-decoration:none}.entry-card p{margin:8px 0 0;color:var(--muted)}.arrow{color:#929d99}.meta{font-size:12px;color:var(--muted)}.aliases{font-size:12px;color:var(--muted);margin-top:8px}.badge{display:inline-block;border:1px solid var(--line);background:var(--panel2);border-radius:3px;padding:2px 7px;font-size:12px;margin:0 5px 5px 0}.badge.std{background:var(--panel2)}.badge.alias{background:var(--ok)}.badge.doc{background:var(--panel2)}.badge.header{background:var(--panel2)}.community-badge{background:var(--panel2)}code{font-family:ui-monospace,SFMono-Regular,Consolas,monospace;background:var(--code);padding:.08em .3em;border-radius:2px}pre{background:var(--code-block);color:var(--code-ink);padding:18px 20px;overflow:auto;border-radius:3px;border:1px solid var(--line);line-height:1.48}pre code{background:none;padding:0;color:inherit}.example-title{font-weight:700;margin:22px 0 6px}.example{border-left:4px solid var(--accent2)}.example-block{margin:18px 0 30px}.example-output{margin-top:-20px}.copy-code{float:right;margin:0 0 5px 8px;padding:5px 9px;border:1px solid var(--line);border-radius:3px;background:var(--panel);color:var(--ink);cursor:pointer}.copy-code:hover{border-color:var(--accent)}.compare{display:grid;grid-template-columns:1fr 1fr;gap:14px}.english{color:var(--muted);font-style:italic;border-left:3px solid var(--line);padding-left:12px}.params{display:grid;grid-template-columns:max-content 1fr;gap:9px 18px}.params dt{font-weight:700}.params dd{margin:0}.searchbox{max-width:800px}.searchbox input,.search-tools select{width:100%;font-size:16px;padding:11px 13px;border:1px solid var(--line);border-radius:3px;background:var(--panel);color:var(--ink)}.search-tools{display:grid;grid-template-columns:minmax(280px,1fr) 220px 180px;gap:10px;margin-bottom:14px}.result{display:grid;grid-template-columns:1fr auto;gap:2px 12px;padding:11px 13px;background:var(--panel);border:1px solid var(--line);border-top:0;color:var(--ink);text-decoration:none}.result:first-child{border-top:1px solid var(--line)}.result strong{font-size:17px}.result span{font-size:12px;color:var(--muted);text-align:right}.result small{grid-column:1/-1;color:var(--muted)}.result:hover{background:var(--panel2)}.stats{display:flex;flex-wrap:wrap;gap:10px;margin-top:24px}.stats>div{background:var(--panel2);border:1px solid var(--line);border-radius:3px;padding:11px 15px;min-width:130px}.stats strong{display:block;font-size:21px}.stats span{font-size:12px;color:var(--muted)}.entry-head h1{font-size:36px;margin-bottom:10px}.alternate-c{color:var(--muted)}.see-also{display:flex;flex-wrap:wrap;gap:8px}.see-also a{background:var(--panel2);border:1px solid var(--line);padding:8px 10px;border-radius:3px;text-decoration:none}.see-also span{color:var(--muted);font-size:12px}.count{font-size:13px;color:var(--muted);font-weight:400;margin-left:8px}table{width:100%;border-collapse:collapse;background:var(--panel)}th,td{text-align:left;border:1px solid var(--line);padding:9px 11px}th{background:var(--panel2)}.audit{background:var(--panel);border:1px solid var(--line);border-radius:3px;padding:18px;margin:15px 0}.audit .meter strong{font-size:30px}.audit.ok{border-left:5px solid #4b9b61}.audit.partial{border-left:5px solid #c0872a}.audit-ok{color:#39774a}.muted{color:var(--muted)}.community-section{margin-top:52px}.community-note{border-top:1px solid var(--line);padding:18px 0}.community-note h3{margin:8px 0}.community-meta{font-size:12px;color:var(--muted)}.community-disclaimer{background:var(--panel2);border:1px solid var(--line)}kbd{font:12px ui-monospace,monospace;background:#44514f;color:#fff;border:1px solid #697572;border-radius:3px;padding:1px 5px}footer{max-width:1540px;margin:auto;padding:20px 30px;border-top:1px solid var(--line);color:var(--muted);font-size:13px}@media(max-width:1180px){.layout{grid-template-columns:250px minmax(0,1fr)}.page-toc{display:none}}@media(max-width:800px){.layout{display:block}.compare{grid-template-columns:1fr}.layout>aside{display:none}.top-tagline{display:none}.top{padding:7px 12px;gap:10px}.top-actions{gap:8px}.theme-control{font-size:0}.theme-control select{font-size:12px}.top-search{font-size:12px}main{padding:28px 18px}.hero h1{font-size:38px}.cards{grid-template-columns:1fr}.search-tools{grid-template-columns:1fr}.params{grid-template-columns:1fr}.params dd{margin-bottom:8px}}''',encoding='utf-8')



def generate_guide(data):
    version=data['project']['version']
    text=f'''Ελληνικά-C {version} — σύντομος οδηγός μάθησης

ΣΚΟΠΟΣ
  Το Ελληνικά-C είναι πραγματικό ISO C με ελληνικά λεξιλογικά aliases.
  Δεν κρύβει pointers, μνήμη, τύπους, ABI ή undefined behavior.

1. ΠΡΩΤΟ ΠΡΟΓΡΑΜΜΑ
  #include <ellinika-c/ελληνικά.h>

  ακέραιος κύρια(κενό)
  {{
      εμφάνισε("Γεια σου, κόσμε!\\n");
      επέστρεψε 0;
  }}

2. ΤΥΠΟΙ ΚΑΙ ΤΙΜΕΣ
  ακέραιος ηλικία = 27;        -> int
  διπλός θερμοκρασία = 36.5;   -> double
  χαρακτήρας γράμμα = 'A';     -> char

3. ΕΛΕΓΧΟΣ ΡΟΗΣ
  αν -> if, αλλιώς -> else, όσο -> while, για -> for.
  Η έκφραση και τα σύμβολα σύγκρισης παραμένουν C.

4. ΣΥΝΑΡΤΗΣΕΙΣ
  ακέραιος άθροισε(ακέραιος α, ακέραιος β)
  {{
      επέστρεψε α + β;
  }}

5. POINTERS ΚΑΙ ΜΝΗΜΗ
  ακέραιος *p = δέσμευσε(10 * μέγεθος *p);
  αν (p == ουδέν) επέστρεψε 1;
  αποδέσμευσε(p);

  Τα * και & παραμένουν κανονικοί τελεστές C. Δεν υπάρχει garbage collector.

6. STRINGS ΚΑΙ UTF-8
  Η μήκος_κειμένου -> strlen μετρά bytes, όχι Unicode χαρακτήρες.
  Αυτό είναι ιδιαίτερα σημαντικό για ελληνικό UTF-8 κείμενο.

7. ΣΦΑΛΜΑΤΑ ΚΑΙ UNDEFINED BEHAVIOR
  Out-of-bounds access, use-after-free, λάθος variadic format και άλλες
  παραβιάσεις μπορούν να προκαλέσουν undefined behavior. Διάβαζε τις ενότητες
  ΠΡΟΣΟΧΗ και Φορητότητα των λημμάτων.

8. ΠΩΣ ΧΡΗΣΙΜΟΠΟΙΕΙΣ ΤΗΝ ΑΝΑΦΟΡΑ
  ellinika-c search μνήμη
  ellinika-c show δέσμευσε
  ellinika-c show malloc
  ellinika-c coverage
  ellinika-c history
  ellinika-c features --std c23
  ellinika-c portability πρόγραμμα.c --std c17
  ellinika-c lint πρόγραμμα.c
  ellinika-c explain πρόγραμμα.c
  ellinika-c translate πρόγραμμα.c -o program.c
  ellinika-c project ./project-state
  ellinika-c docs ./reference
  ellinika-c docs trust status
  ellinika-c platform kit ./validation-kit

9. ΜΕΤΑΓΛΩΤΤΙΣΗ
  ellinika-c compile πρόγραμμα.c -o πρόγραμμα
  ellinika-c compile πρόγραμμα.c --std c23 -o πρόγραμμα
  ellinika-c compile πρόγραμμα.c --raw-diagnostics -o πρόγραμμα
  ellinika-c compile πρόγραμμα.c -I./include -DDEBUG -O2 -pthread -o πρόγραμμα
  ellinika-c compile πρόγραμμα.c -- -fsanitize=address -I./vendor

  Τα arguments που δεν ανήκουν στο Ελληνικά-C προωθούνται στον native compiler.
  Μετά από -- όλα τα επόμενα arguments προωθούνται χωρίς Ελληνικά-C parsing.

10. DIAGNOSTICS
  ellinika-c diagnostics --rules
  ellinika-c diagnostics compiler.log

Για το πλήρες tutorial με παραδείγματα, τρέξε:
  ellinika-c docs ./reference
και άνοιξε reference/el/learn.html ή reference/en/learn.html.
Για περισσότερα παραδείγματα, άνοιξε reference/examples.html.
'''
    (ROOT/'docs'/'learn.txt').write_text(text,encoding='utf-8')

def roff_escape(s): return str(s or '').replace('\\','\\e').replace('-','\\-')
def generate_history(data):
    lines=[f"Ελληνικά-C {data['project']['version']} — ιστορία και εξέλιξη της C",'',
           'ΑΡΧΗ',
           '  Η αναφορά διατηρεί historical/deprecated/removed γνώση με version labels.',
           '  Σκοπός είναι να μπορείς να διαβάζεις παλιό πραγματικό C source χωρίς να',
           '  μπερδεύεις την ιστορική συμβατότητα με τη σύγχρονη προτεινόμενη πρακτική.','',
           'ΧΡΟΝΟΓΡΑΜΜΗ']
    for year,name,desc in HISTORY_TIMELINE:
        lines += [f'  {year} — {name}',f'    {desc}','']
    lines += ['HISTORICAL / COMPATIBILITY ΣΗΜΕΙΑ']
    for item,period,desc in HISTORICAL_NOTES:
        lines += [f'  {item}  [{period}]',f'    {desc}','']
    lines += ['ΧΡΗΣΗ','  ellinika-c show ΟΝΟΜΑ','  ellinika-c header HEADER','  ellinika-c docs ./reference   # history.html','']
    (ROOT/'docs'/'history.txt').write_text('\n'.join(lines),encoding='utf-8')

def generate_standards(data):
    version=data['project']['version']
    root=[f'Ελληνικά-C {version} — standards evolution audit','',
          'Profiles: K&R, C89, C90, C95, C99, C11, C17, C23, plus C2y as explicit draft/work in progress.',
          'Compiler mappings are factual: compatibility backends are labelled as such and are not presented as standards certification.','']
    def profile(name, notes, source):
        out=root+[name,'']
        for i,item in enumerate(notes,1): out.append(f'  {i:2d}. {item}')
        out += ['',source,'']
        return out
    docs={
      'knr': profile('K&R C — pre-standard historical profile',KNR_PROFILE_NOTES,
                     'Status: historical dialect family, not an ISO standard; compilation is explicitly compatibility-based.'),
      'c89': profile('C89 — ANSI baseline',C89_PROFILE_NOTES,'Source: ANSI X3.159-1989 / WG14 historical revision record.'),
      'c90': profile('C90 — first ISO edition',C90_PROFILE_NOTES,'Source: ISO/IEC 9899:1990 / WG14 historical revision record.'),
    }
    c95=root+[f'C95 — Amendment 1 major changes documented: {len(C95_EDITION_CHANGES)}/3','']
    for i,item in enumerate(C95_EDITION_CHANGES,1): c95.append(f'  {i:2d}. {item}')
    c95 += ['','Source: ISO/IEC 9899:1990/Amd 1:1995; Annex-M historical summary.','']
    docs['c95']=c95
    c99=root+[f'C99 — major edition changes documented: {len(C99_EDITION_CHANGES)}/54','']
    for i,item in enumerate(C99_EDITION_CHANGES,1): c99.append(f'  {i:2d}. {item}')
    c99 += ['','Correction layer: TC1 (2001), TC2 (2004), TC3 (2007).','Source: ISO/IEC 9899:1999 foreword / N1256 consolidated draft.','']
    docs['c99']=c99
    c11=root+[f'C11 — major edition changes documented: {len(C11_EDITION_CHANGES)}/15','']
    for i,item in enumerate(C11_EDITION_CHANGES,1): c11.append(f'  {i:2d}. {item}')
    c11 += ['','Source: ISO/IEC 9899:2024 Annex M.4 (N3220).','']
    docs['c11']=c11
    c17=root+['C17 — major edition changes: 0',f'C17 — incorporated defect reports documented: {len(C17_INCORPORATED_DRS)}/54','']
    for n,title in C17_INCORPORATED_DRS: c17.append(f'  DR {n}: {title}')
    c17 += ['','Source: ISO/IEC 9899:2024 Annex M.3 + WG14 N2243 C17-status ledger.','']
    docs['c17']=c17
    c23=root+[f'C23 — major edition changes documented: {len(C23_EDITION_CHANGES)}/54','']
    for i,item in enumerate(C23_EDITION_CHANGES,1): c23.append(f'  {i:2d}. {item}')
    c23 += ['',f'C23 lifecycle — removed: {len(C23_REMOVED_GROUPS)}/8']
    for item in C23_REMOVED_GROUPS: c23.append(f'  - {item}')
    c23 += ['',f'C23 lifecycle — deprecated: {len(C23_DEPRECATED_GROUPS)}/9']
    for item in C23_DEPRECATED_GROUPS: c23.append(f'  - {item}')
    c23 += ['','Source: ISO/IEC 9899:2024 Annex M.2; lifecycle cross-check maintained separately.','']
    docs['c23']=c23
    c2y=root+['C2y — DRAFT / WORK IN PROGRESS','',
        '  This is the next-revision working profile after C23, not a published standard / ISO edition.',
        '  Ελληνικά-C intentionally does not freeze or invent a C2y feature list.',
        '  The known vocabulary surface currently inherits C23; no speculative removals are asserted.',
        '  Host compiler support is probed using -std=c2y only when the compiler accepts that mode.',
        '', 'Status: draft/work in progress; details may change before publication.', '']
    docs['c2y']=c2y
    for key,lines in docs.items():
        (ROOT/'docs'/f'standards-{key}.txt').write_text('\n'.join(lines),encoding='utf-8')

def generate_diagnostics(data):
    diag=load_diagnostics(); validate_diagnostics(diag)
    lines=[f"Ελληνικά-C {data['project']['version']} — compiler diagnostic teaching rules",'',
           'Το πραγματικό diagnostic του host compiler παραμένει αυτούσιο. Οι κανόνες ELDxxx',
           'προσθέτουν μόνο ξεχωριστή ελληνική επεξήγηση όταν ένα γνωστό pattern ταιριάξει.','']
    for r in diag.get('rules',[]):
        lines += [f"{r['id']} — {r['title_el']}", f"  {r['explanation_el']}"]
        for h in r.get('hints_el',[]): lines.append(f'  - {h}')
        if r.get('related'): lines.append('  Σχετικά: '+', '.join(r['related']))
        lines.append('')
    lines += ['ΧΡΗΣΗ','  ellinika-c diagnostics --rules','  ellinika-c diagnostics compiler.log','  ellinika-c compile πρόγραμμα.c -o πρόγραμμα','  ellinika-c compile πρόγραμμα.c --raw-diagnostics -o πρόγραμμα','']
    (ROOT/'docs'/'diagnostics.txt').write_text('\n'.join(lines),encoding='utf-8')

def generate_man(data):
    man=ROOT/'man'; man.mkdir(exist_ok=True)
    for p in man.glob('*'): p.unlink()
    e=data['entries']; cats=data['categories']; version=data['project']['version']; cov=coverage(data)
    one=rf'''.TH ELLINIKA-C 1 "" "Ελληνικά-C {version}" "User Commands"
.SH NAME
ellinika-c \- self-contained Greek-C reference, exporter, and native compiler helper
.SH SYNOPSIS
.B ellinika-c
.RI [ command ] " [arguments]"
.SH DESCRIPTION
Ελληνικά-C is a Greek vocabulary layer over ISO C with an embedded educational reference. The executable contains its catalog, generated C headers, man-page source, static HTML/CSS/JavaScript reference site, search index, and coverage data.
.SH DOCUMENTATION STYLE
Reference entries are organized as description, syntax, parameters, return value, examples, notes/warnings, portability, mapping, and related entries when those sections apply. The ordinary C spelling is always shown beside the Greek term.
.SH COMMANDS
.TP
.B help
Show command summary.
.TP
.B learn
Show the embedded beginner learning path in the terminal.
.TP
.B history
Show the embedded historical timeline and compatibility notes for older C revisions.
.TP
.B search TERM
Search Greek names, C spellings, headers, standards, and descriptions.
.TP
.B show NAME
Show one detailed reference entry, accepting Greek or ordinary C spelling.
.TP
.B list [CATEGORY]
List entries, optionally restricted to a category key.
.TP
.B categories
List documentation categories.
.TP
.B coverage
Show embedded vocabulary coverage audit.
.TP
.B header HEADER
Show one standard header as a CLI reference, including its audit status and Greek-to-C symbol table.
.TP
.B docs [DIRECTORY]
Generate the complete offline static HTML reference with JavaScript search.
.TP
.B man [DIRECTORY]
Generate man source files.
.TP
.B headers [DIRECTORY]
Generate the Ελληνικά-C include tree.
.TP
.B project [DIRECTORY]
Generate the embedded project continuity/handoff documentation bundle.
.TP
.B export [DIRECTORY]
Export all embedded resources: headers, HTML reference, man pages, catalog.
.TP
.B catalog [FILE]
Write the embedded documentation catalog.
.TP
.B compile SOURCE [-o OUTPUT]
Compile SOURCE for the local operating system using an installed native C compiler. Embedded headers are materialized temporarily and removed afterward. Ελληνικά-C-owned long options are consumed by the wrapper; other arguments are forwarded to the native compiler in order, and -- forces unconditional pass-through. Compiler diagnostics are replayed verbatim; recognized patterns receive a separate Greek teaching explanation unless --raw-diagnostics is used.
.TP
.B preprocess SOURCE
Run the local C preprocessor with temporary embedded Ελληνικά-C headers. Non-owned arguments are forwarded to the native compiler/preprocessor in order; -- forces unconditional pass-through.
.TP
.B translate SOURCE [-o OUTPUT]
Translate Ελληνικά-C vocabulary tokens to ordinary C without altering comments, string literals, or user identifiers; inferred standard headers replace the Ελληνικά-C umbrella include.
.TP
.B explain SOURCE
Explain each Ελληνικά-C vocabulary token used by a source file, including its ordinary C spelling, first line, usage count, standard, header, and summary.
.TP
.B lint SOURCE [--warnings-ok]
Check UTF-8 validity, NFC normalization of identifiers, Greek/Latin/Cyrillic script mixing, selected confusable identifiers, bidi/invisible controls, unusual Unicode whitespace, and punctuation that resembles C syntax. The source is never rewritten.
.TP
.B lint --rules
Show stable lint rule codes and their meaning.
.TP
.B diagnostics --rules
Show stable compiler-diagnostic teaching rule IDs and explanations.
.TP
.B diagnostics FILE
Analyze an existing compiler log and print matching Greek teaching explanations without altering the log.
.TP
.B standards knr|c89|c90|c95|c99|c11|c17|c23|c2y
Show the independently audited edition-evolution inventory. Greek alias: \fBπρότυπα\fR.
.TP
.B features [--std knr|c89|c90|c95|c99|c11|c17|c23|c2y] [--json] [--save FILE] [--cache|--cached]
Compile host-capability probes, including all standard headers, and optionally emit/save/cache a machine-readable JSON report. This is separate from reference/documentation coverage.
.TP
.B portability SOURCE [--std knr|c89|c90|c95|c99|c11|c17|c23|c2y] [--json]
Compare known symbols in SOURCE against the selected C standard and the live host capability model. Reports stable ELP001-ELP004 portability findings.
.TP
.B platform [--schema]
Show the embedded native-validation target status. Use \fBplatform kit DIRECTORY\fR to export the target-validation harness and POSIX/PowerShell launchers from the binary.
.TP
.B editor vim|nvim|kate|vscode|sublime|textmate|all [DIRECTORY]
Export one embedded editor integration or the full generated editor tree. Vim/Neovim include filetype, semantic syntax, C-derived indentation, ftplugin and help; the other targets export their native generated syntax/package formats. Greek command alias: \fBεπεξεργαστής\fR.
.TP
.B progress
Show the embedded documentation and validation status.
.TP
.B docs trust status|pin FINGERPRINT|clear
Inspect, set, or clear the local exact Git signing-fingerprint pin for the configured community documentation repository. When a pin exists, community content fails closed unless the signed HEAD exactly covers the rendered documentation tree.
.TP
.B doctor
Report platform/linkage state, embedded resource counts, and local compiler availability.
.SH COVERAGE
Core C23 keyword manifest: {cov['keywords']['covered']}/{cov['keywords']['total']} names documented. Preprocessor manifest: {cov['preprocessor']['covered']}/{cov['preprocessor']['total']} names documented. All 31 C23 standard headers have explicit primary manifests; historical, conditional, and opt-in profiles are reported separately.
.SH EXAMPLES
.nf
ellinika-c search μνήμη
ellinika-c show δέσμευσε
ellinika-c coverage
ellinika-c lint πρόγραμμα.c
ellinika-c portability πρόγραμμα.c --std c17
ellinika-c docs ./reference
ellinika-c docs trust status
ellinika-c platform kit ./validation-kit
ellinika-c editor vim ~/.vim
ellinika-c editor all ./all-editors
ellinika-c compile euler1.c -o euler1
.fi
.SH RUNTIME FILES
None are required for Ελληνικά-C itself. A native C compiler is required only for compile/preprocess.
.SH SEE ALSO
.BR cc (1),
.BR gcc (1),
.BR clang (1),
.BR ellinika-c-reference (7)
'''
    (man/'ellinika-c.1').write_text(one,encoding='utf-8')
    lines=[f'.TH ELLINIKA-C-REFERENCE 7 "" "Ελληνικά-C {version}" "Ελληνικά-C Reference"', '.SH NAME','ellinika-c-reference \\- Greek terminology and aliases for ISO C', '.SH DESCRIPTION','Compact generated index. Use \\fBellinika-c show NAME\\fR for the manual-style detailed entry, or generate the searchable HTML reference with \\fBellinika-c docs\\fR.']
    for key,label in cats.items():
        subset=[x for x in e if x['category']==key]
        if not subset: continue
        lines += ['.SH '+roff_escape(label).upper()]
        for x in subset:
            suffix=' [documentation only]' if not aliasable(x) else ''
            lines += ['.TP', f"\\fB{roff_escape(x['greek'])}\\fR  ->  \\fB{roff_escape(x['c'])}\\fR{suffix}", roff_escape(x['summary_el'])]
    lines += ['.SH SEE ALSO','ellinika-c(1), cc(1)']
    (man/'ellinika-c-reference.7').write_text('\n'.join(lines)+'\n',encoding='utf-8')
    for entry in e:
        name='ellinika-c-'+slug(entry)[:-5]
        def safe_lines(value):
            return ['\\&'+roff_escape(line) for line in value.splitlines()]
        page=[f'.TH "{name.upper()}" 7 "" "Ελληνικά-C {version}"', '.SH NAME', *safe_lines(entry['greek']+' — '+entry['c'])]
        for label,body in sections(entry):
            page += ['.SH "'+roff_escape(label)+'"','.nf',*safe_lines(body),'.fi']
        (man/(name+'.7')).write_text('\n'.join(page)+'\n',encoding='utf-8')


def main():
    data = load()
    validate_catalog(data)
    validate_diagnostics(load_diagnostics())
    subprocess.run([sys.executable,str(ROOT/'tools'/'build_vim.py')],cwd=ROOT,check=True)
    subprocess.run([sys.executable,str(ROOT/'tools'/'build_editors.py')],cwd=ROOT,check=True)
    generate_headers(data)
    generate_site(data)
    from localized_manual import generate as generate_localized
    generate_localized(data, ROOT/'docs'/'site')
    generate_guide(data); generate_history(data); generate_standards(data); generate_diagnostics(data); generate_man(data)
    cov=coverage(data)
    print(f"generated {len(data['entries'])} reference entries")
    print(f"C23 keyword coverage {cov['keywords']['covered']}/{cov['keywords']['total']}; preprocessor {cov['preprocessor']['covered']}/{cov['preprocessor']['total']}")
if __name__=='__main__': main()
