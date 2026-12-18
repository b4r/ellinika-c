#ifndef ELLINIKA_C_ELLINIKA_H
#define ELLINIKA_C_ELLINIKA_H

/* Ελληνικά-C: Greek vocabulary aliases over ISO C. */
#include "ellinika_language.h"
#include "ellinika_types.h"
#include "ellinika_diag.h"
#include "ellinika_complex.h"
#include "ellinika_ctype.h"
#include "ellinika_fenv.h"
#include "ellinika_float.h"
#include "ellinika_inttypes.h"
#include "ellinika_limits.h"
#include "ellinika_locale.h"
#include "ellinika_math.h"
#include "ellinika_setjmp.h"
#include "ellinika_signal.h"
#include "ellinika_stdarg.h"
#include "ellinika_stdbool.h"
#include "ellinika_stdio.h"
#include "ellinika_stdlib.h"
#include "ellinika_string.h"
#include "ellinika_tgmath.h"
#include "ellinika_time.h"
#include "ellinika_wchar.h"
#include "ellinika_wctype.h"

/* Optional/newer facilities are included only when the host has them. */
#if defined(__has_include)
#  if __has_include(<stdatomic.h>)
#    include "ellinika_stdatomic.h"
#  endif
#  if __has_include(<stdbit.h>)
#    include "ellinika_stdbit.h"
#  endif
#  if __has_include(<stdckdint.h>)
#    include "ellinika_stdckdint.h"
#  endif
#  if __has_include(<threads.h>)
#    include "ellinika_threads.h"
#  endif
#  if __has_include(<uchar.h>)
#    include "ellinika_uchar.h"
#  endif
#endif

#endif /* ELLINIKA_C_ELLINIKA_H */
