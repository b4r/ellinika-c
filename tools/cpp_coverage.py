"""Audit the C++23 vocabulary against N4950 tables 5, 6, 24 and 25.

These lists name standard tokens and headers independently of the catalog.
Library name counts have no denominator. Overloads, members and macros need
a separate audit for each header.
"""
from cpp_vocabulary import entries, headers_for

KEYWORDS = set("""
alignas alignof asm auto bool break case catch char char8_t char16_t char32_t
class concept const consteval constexpr constinit const_cast continue co_await
co_return co_yield decltype default delete do double dynamic_cast else enum
explicit export extern false float for friend goto if inline int long mutable
namespace new noexcept nullptr operator private protected public register
reinterpret_cast requires return short signed sizeof static static_assert
static_cast struct switch template this thread_local throw true try typedef
typeid typename union unsigned using virtual void volatile wchar_t while
""".split())
ALTERNATIVES = dict(zip(
    'and and_eq bitand bitor compl not not_eq or or_eq xor xor_eq'.split(),
    '&& &= & | ~ ! != || |= ^ ^='.split()))
LIBRARY = set("""
algorithm any array atomic barrier bit bitset charconv chrono codecvt compare
complex concepts condition_variable coroutine deque exception execution
expected filesystem flat_map flat_set format forward_list fstream functional
future generator initializer_list iomanip ios iosfwd iostream istream iterator
latch limits list locale map mdspan memory memory_resource mutex new numbers
numeric optional ostream print queue random ranges ratio regex scoped_allocator
semaphore set shared_mutex source_location span spanstream sstream stack
stacktrace stdexcept stdfloat stop_token streambuf string string_view strstream
syncstream system_error thread tuple type_traits typeindex typeinfo unordered_map
unordered_set utility valarray variant vector version
""".split())
C_FACILITIES = set("""
cassert cctype cerrno cfenv cfloat cinttypes climits clocale cmath csetjmp
csignal cstdarg cstddef cstdint cstdio cstdlib cstring ctime cuchar cwchar cwctype
""".split())


def audit(data):
    cpp = data['cpp']
    aliases = entries(data)
    lang = {e['c'] for e in aliases if not e.get('header')}
    expected = LIBRARY | C_FACILITIES
    if set(cpp['headers']) != expected:
        raise ValueError(f'C++ header inventory mismatch: {set(cpp["headers"]) ^ expected}')
    if KEYWORDS - lang != {'register'} or not set(ALTERNATIVES.values()) <= lang:
        raise ValueError('Check C++23 keyword and alternative operator coverage')
    counts = dict.fromkeys(sorted(expected), 0)
    for row in aliases:
        for header in headers_for(row):
            counts[header] += 1
    for h, guide in cpp['headers'].items():
        if guide['example_id'] not in cpp['examples'] or not all(
                guide.get(field+'_'+lang) for field in ('intro','practice') for lang in ('en','el')):
            raise ValueError(f'Incomplete guide for <{h}>')
    return dict(keywords=len(KEYWORDS), mapped_keywords=len(KEYWORDS & lang),
                reserved_unused=['register'], alternative_operators=len(ALTERNATIVES),
                guides=len(expected), names_per_header=counts, library_names=sum('header' in e for e in aliases),
                name_inventories=name_audit(aliases),
                methods=len(cpp['members']), reference_and_header_pairs=len(cpp['examples']))


# Each set is independent of the Greek spellings. Inventory identifiers only.
# Sources: N4950 [algorithm.syn], [numeric.ops.overview], [bit.syn],
# [numbers.syn], [cstdint.syn]. Exclude result types, macros, nonstandard
# widths, overload counts, execution policies and implementation detail names.
ALGORITHMS = set("""
all_of any_of none_of for_each for_each_n find find_if find_if_not find_end
find_first_of adjacent_find count count_if mismatch equal is_permutation search
search_n copy copy_n copy_if copy_backward move move_backward swap_ranges
iter_swap transform replace replace_if replace_copy replace_copy_if fill fill_n
generate generate_n remove remove_if remove_copy remove_copy_if unique unique_copy
reverse reverse_copy rotate rotate_copy sample shuffle shift_left shift_right
sort stable_sort partial_sort partial_sort_copy is_sorted is_sorted_until nth_element
lower_bound upper_bound equal_range binary_search is_partitioned partition
stable_partition partition_copy partition_point merge inplace_merge includes
set_union set_intersection set_difference set_symmetric_difference push_heap
pop_heap make_heap sort_heap is_heap is_heap_until min max minmax min_element
max_element minmax_element clamp lexicographical_compare
lexicographical_compare_three_way next_permutation prev_permutation
""".split())
RANGE_ALGORITHMS = (ALGORITHMS - {'iter_swap', 'lexicographical_compare_three_way'}) | set("""
contains contains_subrange find_last find_last_if find_last_if_not starts_with
ends_with fold_left fold_left_first fold_right fold_right_last fold_left_with_iter
fold_left_first_with_iter
""".split())
# ISO C++23 draft N4950 [meta.type.synop]. Each family is listed once.
TRAIT_VALUES = set("""
is_void is_null_pointer is_integral is_floating_point is_array is_pointer
is_lvalue_reference is_rvalue_reference is_member_object_pointer
is_member_function_pointer is_enum is_union is_class is_function is_reference
is_arithmetic is_fundamental is_object is_scalar is_compound is_member_pointer
is_const is_volatile is_trivial is_trivially_copyable is_standard_layout is_empty
is_polymorphic is_abstract is_final is_aggregate is_signed is_unsigned
is_bounded_array is_unbounded_array is_scoped_enum is_constructible
is_default_constructible is_copy_constructible is_move_constructible is_assignable
is_copy_assignable is_move_assignable is_swappable_with is_swappable is_destructible
is_trivially_constructible is_trivially_default_constructible
is_trivially_copy_constructible is_trivially_move_constructible
is_trivially_assignable is_trivially_copy_assignable is_trivially_move_assignable
is_trivially_destructible is_nothrow_constructible is_nothrow_default_constructible
is_nothrow_copy_constructible is_nothrow_move_constructible is_nothrow_assignable
is_nothrow_copy_assignable is_nothrow_move_assignable is_nothrow_swappable_with
is_nothrow_swappable is_nothrow_destructible is_implicit_lifetime
has_virtual_destructor has_unique_object_representations
reference_constructs_from_temporary reference_converts_from_temporary alignment_of
rank extent is_same is_base_of is_convertible is_nothrow_convertible
is_layout_compatible is_pointer_interconvertible_base_of is_invocable is_invocable_r
is_nothrow_invocable is_nothrow_invocable_r conjunction disjunction negation
""".split())
TRAIT_TRANSFORMS = set("""
remove_const remove_volatile remove_cv add_const add_volatile add_cv
remove_reference add_lvalue_reference add_rvalue_reference make_signed make_unsigned
remove_extent remove_all_extents remove_pointer add_pointer type_identity
remove_cvref decay enable_if conditional common_type common_reference
underlying_type invoke_result unwrap_reference unwrap_ref_decay
""".split())
TRAIT_OTHER = set("""
integral_constant bool_constant true_type false_type basic_common_reference
is_pointer_interconvertible_with_class is_corresponding_member is_constant_evaluated
void_t
""".split())
INVENTORIES = {
    'type_traits': (TRAIT_VALUES | {n+'_v' for n in TRAIT_VALUES}
                    | TRAIT_TRANSFORMS | {n+'_t' for n in TRAIT_TRANSFORMS}
                    | TRAIT_OTHER),
    'algorithm': ALGORITHMS | {'ranges::' + name for name in RANGE_ALGORITHMS},
    'numeric': set("""
        accumulate reduce inner_product transform_reduce partial_sum exclusive_scan
        inclusive_scan transform_exclusive_scan transform_inclusive_scan
        adjacent_difference iota ranges::iota gcd lcm midpoint
    """.split()),
    'bit': set("""
        bit_cast byteswap has_single_bit bit_ceil bit_floor bit_width rotl rotr
        countl_zero countl_one countr_zero countr_one popcount endian
    """.split()),
    'numbers': {'numbers::'+name+suffix for suffix in ('', '_v')
                for name in 'e log2e log10e pi inv_pi inv_sqrtpi ln2 ln10 sqrt2 sqrt3 inv_sqrt3 egamma phi'.split()},
    'cstdint': {sign+'int'+kind+str(width)+'_t' for sign in ('', 'u')
                for kind in ('', '_fast', '_least') for width in (8,16,32,64)}
               | {'intmax_t','uintmax_t','intptr_t','uintptr_t'},
}


# C compatibility headers, N4950 [<header>.syn]. Count named functions
# and types. Exclude macros, operators, transitive includes, the forward
# declaration of tm in cwchar and conditional intmax_t overloads in cinttypes.
# The same qualified spelling (e.g. std::remove) can have different overloads
# in different headers. Each header inventory counts that spelling once.
C_COMPAT = {
    'cctype': set("""
        isalnum isalpha isblank iscntrl isdigit isgraph islower isprint ispunct
        isspace isupper isxdigit tolower toupper
    """.split()),
    'cfenv': set("""
        fenv_t fexcept_t feclearexcept fegetexceptflag feraiseexcept fesetexceptflag
        fetestexcept fegetround fesetround fegetenv feholdexcept fesetenv feupdateenv
    """.split()),
    'cinttypes': set("""
        imaxdiv_t imaxabs imaxdiv strtoimax strtoumax wcstoimax wcstoumax
    """.split()),
    'clocale': set("""
        lconv setlocale localeconv
    """.split()),
    'cmath': set("""
        acos acosf acosl asin asinf asinl atan atanf atanl atan2 atan2f atan2l cos
        cosf cosl sin sinf sinl tan tanf tanl acosh acoshf acoshl asinh asinhf asinhl
        atanh atanhf atanhl cosh coshf coshl sinh sinhf sinhl tanh tanhf tanhl exp
        expf expl exp2 exp2f exp2l expm1 expm1f expm1l frexp frexpf frexpl ilogb
        ilogbf ilogbl ldexp ldexpf ldexpl log logf logl log10 log10f log10l log1p
        log1pf log1pl log2 log2f log2l logb logbf logbl modf modff modfl scalbn
        scalbnf scalbnl scalbln scalblnf scalblnl cbrt cbrtf cbrtl abs fabs fabsf
        fabsl hypot hypotf hypotl pow powf powl sqrt sqrtf sqrtl erf erff erfl erfc
        erfcf erfcl lgamma lgammaf lgammal tgamma tgammaf tgammal ceil ceilf ceill
        floor floorf floorl nearbyint nearbyintf nearbyintl rint rintf rintl lrint
        lrintf lrintl llrint llrintf llrintl round roundf roundl lround lroundf
        lroundl llround llroundf llroundl trunc truncf truncl fmod fmodf fmodl
        remainder remainderf remainderl remquo remquof remquol copysign copysignf
        copysignl nan nanf nanl nextafter nextafterf nextafterl nexttoward nexttowardf
        nexttowardl fdim fdimf fdiml fmax fmaxf fmaxl fmin fminf fminl fma fmaf fmal
        lerp fpclassify isfinite isinf isnan isnormal signbit isgreater isgreaterequal
        isless islessequal islessgreater isunordered assoc_laguerre assoc_laguerref
        assoc_laguerrel assoc_legendre assoc_legendref assoc_legendrel beta betaf
        betal comp_ellint_1 comp_ellint_1f comp_ellint_1l comp_ellint_2 comp_ellint_2f
        comp_ellint_2l comp_ellint_3 comp_ellint_3f comp_ellint_3l cyl_bessel_i
        cyl_bessel_if cyl_bessel_il cyl_bessel_j cyl_bessel_jf cyl_bessel_jl
        cyl_bessel_k cyl_bessel_kf cyl_bessel_kl cyl_neumann cyl_neumannf cyl_neumannl
        ellint_1 ellint_1f ellint_1l ellint_2 ellint_2f ellint_2l ellint_3 ellint_3f
        ellint_3l expint expintf expintl hermite hermitef hermitel laguerre laguerref
        laguerrel legendre legendref legendrel riemann_zeta riemann_zetaf
        riemann_zetal sph_bessel sph_besself sph_bessell sph_legendre sph_legendref
        sph_legendrel sph_neumann sph_neumannf sph_neumannl float_t double_t
    """.split()),
    'csetjmp': set("""
        jmp_buf longjmp
    """.split()),
    'csignal': set("""
        sig_atomic_t signal raise
    """.split()),
    'cstdarg': set("""
        va_list
    """.split()),
    'cstddef': set("""
        ptrdiff_t size_t max_align_t nullptr_t byte to_integer
    """.split()),
    'cstdio': set("""
        remove rename tmpfile tmpnam fclose fflush fopen freopen setbuf setvbuf
        fprintf fscanf printf scanf snprintf sprintf sscanf vfprintf vfscanf vprintf
        vscanf vsnprintf vsprintf vsscanf fgetc fgets fputc fputs getc getchar putc
        putchar puts ungetc fread fwrite fgetpos fseek fsetpos ftell rewind clearerr
        feof ferror perror size_t FILE fpos_t
    """.split()),
    'cstdlib': set("""
        abort atexit at_quick_exit exit _Exit quick_exit system aligned_alloc calloc
        free malloc realloc atof atoi atol atoll strtod strtof strtold strtol strtoll
        strtoul strtoull mblen mbtowc wctomb mbstowcs wcstombs bsearch qsort rand
        srand abs labs llabs div ldiv lldiv size_t div_t ldiv_t lldiv_t
    """.split()),
    'cstring': set("""
        memcpy memmove strcpy strncpy strcat strncat memcmp strcmp strcoll strncmp
        strxfrm memchr strchr strcspn strpbrk strrchr strspn strstr strtok memset
        strerror strlen size_t
    """.split()),
    'ctime': set("""
        size_t clock_t time_t timespec tm clock difftime mktime time timespec_get
        asctime ctime gmtime localtime strftime
    """.split()),
    'cuchar': set("""
        mbstate_t size_t mbrtoc8 c8rtomb mbrtoc16 c16rtomb mbrtoc32 c32rtomb
    """.split()),
    'cwchar': set("""
        fwprintf fwscanf swprintf swscanf vfwprintf vfwscanf vswprintf vswscanf
        vwprintf vwscanf wprintf wscanf fgetwc fgetws fputwc fputws fwide getwc
        getwchar putwc putwchar ungetwc wcstod wcstof wcstold wcstol wcstoll wcstoul
        wcstoull wcscpy wcsncpy wmemcpy wmemmove wcscat wcsncat wcscmp wcscoll wcsncmp
        wcsxfrm wmemcmp wcschr wcscspn wcspbrk wcsrchr wcsspn wcsstr wcstok wmemchr
        wcslen wmemset wcsftime btowc wctob mbsinit mbrlen mbrtowc wcrtomb mbsrtowcs
        wcsrtombs size_t mbstate_t wint_t
    """.split()),
    'cwctype': set("""
        iswalnum iswalpha iswblank iswcntrl iswdigit iswgraph iswlower iswprint
        iswpunct iswspace iswupper iswxdigit iswctype wctype towlower towupper
        towctrans wctrans wint_t wctrans_t wctype_t
    """.split()),
}
INVENTORIES.update(C_COMPAT)

# Explicit name sets from the C++23 synopses. These count selected public
# names, excluding operator spellings, members and specialization-only names.
# Check the names separately from the examples and the Greek alias generator.
TEXT_AND_TYPES = {
    'string': set("""
        char_traits basic_string string wstring u8string u16string u32string
        pmr::string pmr::wstring pmr::u8string pmr::u16string pmr::u32string
        getline stoi stol stoll stoul stoull stof stod stold to_string to_wstring
    """.split()),
    'string_view': set("""
        basic_string_view string_view wstring_view u8string_view u16string_view u32string_view
    """.split()),
    'charconv': {'from_chars', 'to_chars', 'chars_format', 'from_chars_result', 'to_chars_result'},
    'tuple': set("""
        tuple tuple_size tuple_size_v tuple_element tuple_element_t get ignore
        make_tuple forward_as_tuple tie tuple_cat apply make_from_tuple
    """.split()),
    'utility': set("""
        swap exchange move move_if_noexcept forward forward_like as_const declval
        cmp_equal cmp_not_equal cmp_less cmp_greater cmp_less_equal cmp_greater_equal
        in_range in_place in_place_t in_place_type in_place_type_t in_place_index
        in_place_index_t integer_sequence index_sequence make_integer_sequence
        make_index_sequence index_sequence_for pair make_pair get to_underlying
    """.split()),
    'typeinfo': {'type_info', 'bad_cast', 'bad_typeid'},
    'any': {'any', 'make_any', 'any_cast', 'bad_any_cast'},
    'optional': {'optional', 'nullopt', 'nullopt_t', 'make_optional', 'bad_optional_access'},
    'expected': {'expected', 'unexpected', 'unexpect', 'unexpect_t', 'bad_expected_access'},
    'variant': set("""
        variant monostate variant_size variant_size_v variant_alternative
        variant_alternative_t variant_npos bad_variant_access holds_alternative
        get get_if visit
    """.split()),
    'exception': set("""
        exception terminate terminate_handler get_terminate set_terminate
        uncaught_exceptions exception_ptr current_exception make_exception_ptr
        rethrow_exception nested_exception throw_with_nested rethrow_if_nested
    """.split()),
    'stdexcept': set("""
        logic_error domain_error invalid_argument length_error out_of_range
        runtime_error range_error overflow_error underflow_error
    """.split()),
    'system_error': set("""
        system_error error_code error_condition error_category generic_category
        system_category make_error_code make_error_condition errc is_error_code_enum
        is_error_condition_enum is_error_code_enum_v is_error_condition_enum_v
    """.split()),
    'concepts': set("""
        same_as derived_from convertible_to common_reference_with common_with
        integral signed_integral unsigned_integral floating_point assignable_from
        swappable swappable_with destructible constructible_from default_initializable
        move_constructible copy_constructible equality_comparable equality_comparable_with
        totally_ordered totally_ordered_with movable copyable semiregular regular
        invocable regular_invocable predicate relation equivalence_relation strict_weak_order
    """.split()),
    'compare': set("""
        strong_ordering weak_ordering partial_ordering is_eq is_neq is_lt is_lteq
        is_gt is_gteq common_comparison_category common_comparison_category_t
        three_way_comparable three_way_comparable_with compare_three_way
        compare_three_way_result compare_three_way_result_t strong_order weak_order
        partial_order compare_strong_order_fallback compare_weak_order_fallback
        compare_partial_order_fallback
    """.split()),
    'functional': set("""
        invoke invoke_r reference_wrapper ref cref plus minus multiplies divides
        modulus negate equal_to not_equal_to less greater less_equal greater_equal
        logical_and logical_or logical_not bit_and bit_or bit_xor bit_not identity
        not_fn bind bind_front bind_back mem_fn function move_only_function
        bad_function_call placeholders::_1 placeholders::_2 ranges::less ranges::greater
        ranges::less_equal ranges::greater_equal ranges::equal_to ranges::not_equal_to
    """.split()),
    'ios': set("""
        ios_base basic_ios ios wios streamsize streamoff streampos boolalpha noboolalpha
        showbase noshowbase showpoint noshowpoint showpos noshowpos skipws noskipws
        uppercase nouppercase unitbuf nounitbuf internal left right dec oct hex
        fixed scientific hexfloat defaultfloat
    """.split()),
    'iomanip': set("""
        resetiosflags setiosflags setbase setfill setprecision setw
        get_money put_money get_time put_time quoted
    """.split()),
    'iostream': {'cin', 'cout', 'cerr', 'clog', 'wcin', 'wcout', 'wcerr', 'wclog'},
    'istream': {'basic_istream', 'istream', 'wistream', 'basic_iostream', 'iostream', 'wiostream', 'ws'},
    'ostream': {'basic_ostream', 'ostream', 'wostream', 'endl', 'flush'},
    'streambuf': {'basic_streambuf', 'streambuf', 'wstreambuf'},
}
for header, storage, buffer in [('sstream', 'stringstream', 'stringbuf'),
                                ('fstream', 'fstream', 'filebuf'),
                                ('spanstream', 'spanstream', 'spanbuf')]:
    TEXT_AND_TYPES[header] = {
        prefix + name for prefix in ('basic_', '', 'w')
        for name in (storage, 'i' + storage, 'o' + storage, buffer)
    }
INVENTORIES.update(TEXT_AND_TYPES)

# Selected public names from the N4950 synopses. Count a function once per
# header, regardless of overload count. Conditional names (e.g. atomic_int8_t)
# still need a spelling even on platforms without the underlying type.
_ATOMIC_OPS = """
    store load exchange compare_exchange_weak compare_exchange_strong
    fetch_add fetch_sub fetch_and fetch_or fetch_xor wait
    flag_test flag_test_and_set flag_clear flag_wait
""".split()
INVENTORIES.update({
    'atomic': set("""
        atomic atomic_ref atomic_flag atomic_is_lock_free kill_dependency
        atomic_notify_one atomic_notify_all atomic_flag_notify_one atomic_flag_notify_all
        atomic_thread_fence atomic_signal_fence memory_order memory_order_relaxed
        memory_order_consume memory_order_acquire memory_order_release
        memory_order_acq_rel memory_order_seq_cst
    """.split()) | {
        'atomic_' + t for t in """
            bool char schar uchar short ushort int uint long ulong llong ullong
            char8_t char16_t char32_t wchar_t size_t ptrdiff_t intptr_t uintptr_t
            intmax_t uintmax_t signed_lock_free unsigned_lock_free
        """.split()
    } | {
        f'atomic_{sign}int{family}{bits}_t' for sign in ('', 'u')
        for family in ('', '_least', '_fast') for bits in (8, 16, 32, 64)
    } | {'atomic_' + op + suffix for op in _ATOMIC_OPS for suffix in ('', '_explicit')},
    'chrono': {'chrono::' + name for name in """
        duration duration_values duration_cast treat_as_floating_point
        treat_as_floating_point_v time_point time_point_cast is_clock is_clock_v
        ceil floor round abs nanoseconds microseconds milliseconds seconds
        minutes hours days weeks months years system_clock steady_clock
        high_resolution_clock sys_time sys_seconds sys_days utc_clock utc_time
        utc_seconds tai_clock tai_time tai_seconds gps_clock gps_time gps_seconds
        file_clock file_time local_t local_time local_seconds local_days
        clock_time_conversion clock_cast hh_mm_ss is_am is_pm make12 make24
        last_spec last day month year weekday weekday_indexed weekday_last
        month_day month_day_last month_weekday month_weekday_last year_month
        year_month_day year_month_day_last year_month_weekday year_month_weekday_last
        Sunday Monday Tuesday Wednesday Thursday Friday Saturday
        January February March April May June July August September October
        November December
    """.split()},
    'ratio': set("""
        ratio ratio_add ratio_subtract ratio_multiply ratio_divide
        atto femto pico nano micro milli centi deci deca hecto kilo mega giga tera peta exa
    """.split()) | {
        'ratio_' + op + suffix for suffix in ('', '_v')
        for op in ('equal', 'not_equal', 'less', 'less_equal', 'greater', 'greater_equal')
    },
    'filesystem': {'filesystem::' + name for name in """
        path swap hash_value filesystem_error directory_entry directory_iterator
        recursive_directory_iterator begin end file_status file_type copy_options
        directory_options perms perm_options space_info file_time_type absolute
        canonical copy copy_file copy_symlink create_directories create_directory
        create_directory_symlink create_hard_link create_symlink current_path
        equivalent exists file_size hard_link_count is_block_file is_character_file
        is_directory is_empty is_fifo is_other is_regular_file is_socket is_symlink
        last_write_time permissions proximate read_symlink relative remove remove_all
        rename resize_file space status status_known symlink_status temp_directory_path
        weakly_canonical
    """.split()},
    'mutex': set("""
        mutex recursive_mutex timed_mutex recursive_timed_mutex defer_lock_t
        try_to_lock_t adopt_lock_t defer_lock try_to_lock adopt_lock lock_guard
        scoped_lock unique_lock swap try_lock lock once_flag call_once
    """.split()),
    'shared_mutex': {'shared_mutex', 'shared_timed_mutex', 'shared_lock', 'swap'},
    'thread': {'thread', 'jthread', 'swap', 'this_thread::get_id', 'this_thread::yield',
               'this_thread::sleep_for', 'this_thread::sleep_until'},
    'future': set("""
        future_errc launch future_status make_error_code make_error_condition
        future_category future_error promise future shared_future packaged_task
        swap async
    """.split()),
    'execution': {'is_execution_policy', 'is_execution_policy_v'} | {
        'execution::' + name for name in """
            sequenced_policy parallel_policy parallel_unsequenced_policy
            unsequenced_policy seq par par_unseq unseq
        """.split()
    },
    'condition_variable': {'condition_variable', 'condition_variable_any', 'cv_status',
                           'notify_all_at_thread_exit'},
    'stop_token': {'stop_token', 'stop_source', 'stop_callback', 'nostopstate_t', 'nostopstate'},
    'semaphore': {'counting_semaphore', 'binary_semaphore'},
    'latch': {'latch'},
    'barrier': {'barrier'},
})



def c_counterparts(data):
    # Only match direct C compatibility declarations. For example,
    # std::time and time match, while std::chrono::day has no such link.
    targets = {e['c'][5:]:e for e in data['cpp']['entries'] if e.get('header')}
    pairs = {}
    for entry in data['entries']:
        name = entry['c']
        h = entry.get('header') or ''
        cpp = targets.get(name)
        if cpp and h.endswith('.h') and any(
                name in INVENTORIES.get(key, ()) for key in headers_for(cpp)
                if key in C_COMPAT or key == 'cstdint'):
            pairs[name] = (entry, cpp)
    return pairs


def name_audit(rows):
    results = {}
    for header, expected in INVENTORIES.items():
        found = {row['c'][5:] for row in rows
                 if header in headers_for(row)}
        missing = sorted(expected - found)
        if missing:
            raise ValueError(f'Missing C++ names in <{header}>: {missing}')
        results[header] = dict(mapped=len(expected & found), total=len(expected))
    return results
