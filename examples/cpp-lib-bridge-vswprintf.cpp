#include <cwchar>
#include <cstdarg>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ pass_args(εχαρ* text, σταθ εχαρ* fmt, ...) {
    τυπ::κατ_μετ_ορ args;
    va_start(args, fmt);
    ακ result = τυπ::β_ευ_λ_μορφ_κ(text, 3, fmt, args);
    va_end(args);
    επίστ result;
}

ακ κύρια() {
    εχαρ text[3]{};
    αν (pass_args(text, L"%d", 42) != 2) επίστ 1;
    τυπ::ευρ_έξ << text << L'\n';
}
