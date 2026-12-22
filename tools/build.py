#!/usr/bin/env python3
from __future__ import annotations
import json, pathlib, re, subprocess, sys, tempfile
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
    'string.h': {
        'POSIX extension (not ISO C23)': ['strnlen'],
        'C11 Annex K.3.7 (optional)': [
            'memcpy_s', 'memmove_s', 'strcpy_s', 'strncpy_s', 'strcat_s', 'strncat_s',
            'strtok_s', 'memset_s', 'strerror_s', 'strerrorlen_s', 'strnlen_s'
        ],
    },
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
        import cpp_vocabulary, literals
        write_headers(data, staged)
        cpp_vocabulary.write_headers(data, staged)
        literals.write_headers(data, staged)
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
    lines += ['#include "ellinika_literals.h"', ""]
    lines += emit_alias_lines(core)
    lines += [f'#endif /* {guard} */','']
    (inc/'ellinika_language.h').write_text('\n'.join(lines),encoding='utf-8')

    by_header=defaultdict(list)
    for e in entries:
        if aliasable(e) and e.get('header'):
            by_header[e['header']].append(e)

    # Translation keeps the source's native includes. Expose the vocabulary
    # without bringing in optional headers or changing feature-test macros.
    translated = ['/* Generated by tools/build.py for translated C sources. */',
                  '#ifndef ELLINIKA_TRANSLATE_H', '#define ELLINIKA_TRANSLATE_H',
                  '#include "ellinika_language.h"']
    for group in by_header.values():
        for entry in group:
            translated.extend(f"#define {name} {entry['c']}" for name in spellings(entry))
    translated += ['#endif', '']
    (inc/'ellinika_translate.h').write_text('\n'.join(translated), encoding='utf-8')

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
    from cpp_coverage import audit
    names=covered_names(data)
    pp=set()
    for e in data['entries']:
        if e['category']=='preprocessor': pp.update(c_names(e))
    headers=Counter(e.get('header') for e in data['entries'] if e.get('header'))
    return {
      'cpp': audit(data),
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

def generate_site(data):
    """Build only the current editions and the data shared by both."""
    from localized_manual import generate
    site = ROOT/'docs'/'site'
    site.mkdir(parents=True, exist_ok=True)
    for path in site.rglob('*'):
        if path.is_file():
            path.unlink()
    for path in (site/'headers',site/'reference'):
        if path.is_dir() and not any(path.iterdir()):
            path.rmdir()
    entries, cats = data['entries'], data['categories']
    (site/'coverage-data.json').write_text(json.dumps(coverage(data),ensure_ascii=False,indent=2),encoding='utf-8')
    (site/'community-data.js').write_text('window.ELLINIKA_DOC_PACKS = [];\n',encoding='utf-8')
    idx=[]
    for e in entries:
        idx.append({'greek':e['greek'],'c':e['c'],'short':e.get('short',''),'aliases':(e.get('c_aliases') or [])+[e[k] for k in ('short','legacy_greek') if e.get(k)],'category':cats.get(e['category'],e['category']),'category_key':e['category'],'summary':e['summary_el'],'summary_en':english_summary(e),'header':e.get('header') or '', 'standard':e['standard'],'kind':e['kind'],'url':'reference/'+slug(e)})
    from cpp_vocabulary import search_rows
    idx.extend(search_rows(data))
    import literals
    idx.extend(literals.search_rows(data))
    (site/'search-index.js').write_text('window.ELLINIKA_SEARCH_INDEX = '+json.dumps(idx,ensure_ascii=False)+';\n',encoding='utf-8')
    (site/'search-index.json').write_text(json.dumps(idx,ensure_ascii=False,indent=2),encoding='utf-8')
    generate(data, site)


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
  ellinika-c translate πρόγραμμα.c --to english -o program.c
  ellinika-c translate program.cpp --to greek --short -o ελληνικά.cpp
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
Για τη C++, άνοιξε reference/el/cpp.html ή reference/en/cpp.html.
Για τις αριθμητικές σταθερές δες reference/el/numbers.html ή reference/en/numbers.html.
Δοκίμασε ellinika-c σταθερές και ellinika-c cpp τυπ::διάνυσμα.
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
    lines += ['ΧΡΗΣΗ','  ellinika-c show ΟΝΟΜΑ','  ellinika-c header HEADER','  ellinika-c docs ./reference   # el/standards.html','']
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
Ελληνικά-C is a Greek vocabulary layer for ISO C and C++17 through C++23. The executable contains its catalog, generated C and C++ headers, man-page source, static HTML/CSS/JavaScript reference site, search index, and coverage data.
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
.B show NAME [--example[=el|en]]
Show a C reference entry. With --example write only the first Greek source example. Use --example=en for conventional C. Greek option: --παράδειγμα.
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
.B cpp --header [HEADER] [--std c++17|c++20|c++23]
List C++ vocabulary by header and mode. Omit HEADER for counts across the catalog.
Use features to check the local compiler separately.
.TP
.B cpp [NAME [--example[=el|en]]]
Write a C++ program with --example (Greek) or --example=en (conventional). Prefix a method with a dot, as in cpp .release --example. List the C++ vocabulary or look up a full name, short form or C++ spelling. A library lookup shows all four combinations of namespace and member, including mixed forms like τυπική_βιβλιοθήκη::έξ_κ. Include the required standard headers before <ellinika-c/ellinika.hpp>.
.TP
.B literals [NAME]
List or look up a numeric spelling. The integer helpers β16, β8 and β2 supply a hexadecimal, octal or binary prefix. Binary requires C23 or C++14 for standard syntax. The δ32, δ64 and δ128 helpers supply DF, DD and DL on C compilers with decimal floating support. Pass one token with a decimal point or exponent.
.TP
.B compile SOURCE [-o OUTPUT] [--std PROFILE]
Set CC for C or CXX for C++ to select a compiler explicitly. Otherwise the program looks for gcc or g++ beside the running executable, then on PATH. Windows uses the .exe suffix. Files ending in .cpp, .cc, .cxx, .C, .hpp, .hh, .hxx, .H, .cppm or .ixx default to C++17. Select at least C++20 and the appropriate compiler options for modules. Select c++17, c++20 or c++23 explicitly with --std. MSVC maps c++23 to /std:c++latest. Other source files default to C17.
Embedded headers are available during compilation. Additional arguments are forwarded in order, and -- forces pass-through. Greek diagnostic explanations apply to C unless --raw-diagnostics is set. C++ uses the compiler's diagnostics.
.TP
.B preprocess SOURCE [--std PROFILE]
Apply the same driver selection as compile. Write preprocessed source to standard output and the command line to standard error.
.TP
.B translate SOURCE [--to greek|english] [--short|--full] [-o OUTPUT]
Convert catalog names between Greek and conventional C or C++. Greek vocabulary or a wrapper header selects English output by default. Otherwise the default is full Greek. Use --to el or --to en for mixed source. Both --short and --full select Greek output and restyle existing Greek vocabulary, including namespace and library names. A C++ file suffix selects the C++ vocabulary, including supported std:: names.
Comments and string literals are preserved. Review macro use and names that shadow library symbols. The translator does not resolve scopes. Output goes to stdout unless a different output file is specified.
.TP
.B explain SOURCE
Show recognized names, their C or C++ spelling, first use, count, mode and required header. C++ recognizes qualified standard library names and Greek aliases.
.TP
.B lint SOURCE [--warnings-ok]
Check C or C++ source for UTF-8 validity, NFC normalization of identifiers, Greek/Latin/Cyrillic script mixing, selected confusable identifiers, bidi/invisible controls, unusual Unicode whitespace, and punctuation that resembles C syntax. The source is never rewritten.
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
.B standards PROFILE
Show the C edition inventory or list the C++ names available for c++17, c++20 or c++23. Greek alias: \fBπρότυπα\fR.
.TP
.B features [--std PROFILE] [--json] [--save FILE] [--cache|--cached]
Probe C headers with CC, or select c++17, c++20 or c++23 to check C++ language features, catalog headers and individual declarations with CXX. Use --json, --save or --cache to keep a machine-readable report. This is separate from reference/documentation coverage.
.TP
.B portability SOURCE [--std PROFILE] [--json]
For C, compare known symbols against the selected standard and host capabilities. For C++ choose c++17 (default), c++20 or c++23. The C++ scan checks catalog names only and reports ELP001 for newer modes. It does not probe the installed library.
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
None are required for Ελληνικά-C itself. Compile and preprocess require a native compiler for the selected language.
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
    generate_guide(data); generate_history(data); generate_standards(data); generate_diagnostics(data); generate_man(data)
    cov=coverage(data)
    print(f"generated {len(data['entries'])} reference entries")
    print(f"C23 keyword coverage {cov['keywords']['covered']}/{cov['keywords']['total']}; preprocessor {cov['preprocessor']['covered']}/{cov['preprocessor']['total']}")
if __name__=='__main__': main()
