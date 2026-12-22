#include <cwchar>
#include <cstdarg>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ pass_args(σταθ εχαρ* fmt, ...) {
    τυπ::κατ_μετ_ορ args;
    va_start(args, fmt);
    ακ result = τυπ::β_ευ_λ_εμφ(fmt, args);
    va_end(args);
    επίστ result;
}

ακ κύρια() {
    αν (pass_args(L"%d\n", 42) < 0) επίστ 1;
}
