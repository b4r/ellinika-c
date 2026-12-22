#include <cstdio>
#include <cstdarg>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ pass_args(χαρ* text, σταθ χαρ* fmt, ...) {
    τυπ::κατ_μετ_ορ args;
    va_start(args, fmt);
    ακ result = τυπ::β_λ_μορφ_ν(text, 2, fmt, args);
    va_end(args);
    επίστ result;
}

ακ κύρια() {
    χαρ text[2]{};
    ακ n = pass_args(text, "%d", 42);
    αν (n < 0) επίστ 1;
    τυπ::έξ_κ << n << ' ' << text << '\n';
}
