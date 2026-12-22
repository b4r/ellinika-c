#include <cwchar>
#include <cstdarg>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ pass_args(σταθ εχαρ* text, σταθ εχαρ* fmt, ...) {
    τυπ::κατ_μετ_ορ args;
    va_start(args, fmt);
    ακ result = τυπ::β_ευ_λ_διάβ_κ(text, fmt, args);
    va_end(args);
    επίστ result;
}

ακ κύρια() {
    σταθ εχαρ text[] = L"42";
    ακ n{};
    αν (pass_args(text, L"%2d", &n) != 1) επίστ 1;
    τυπ::έξ_κ << n << '\n';
}
