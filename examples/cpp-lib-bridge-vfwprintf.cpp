#include <cwchar>
#include <cstdio>
#include <memory>
#include <cstdarg>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ pass_args(τυπ::β_τύπ_αρχ* file, σταθ εχαρ* fmt, ...) {
    τυπ::κατ_μετ_ορ args;
    va_start(args, fmt);
    ακ result = τυπ::β_ευ_λ_εμφ_ρ(file, fmt, args);
    va_end(args);
    επίστ result;
}

ακ κύρια() {
    τυπ::μον_δείκ<τυπ::β_τύπ_αρχ, ακ (*)(τυπ::β_τύπ_αρχ*)> file(τυπ::β_προσ_αρχ(), &τυπ::β_κλ_αρχ);
    αν (!file) επίστ 1;
    αυτ* f = file.get();
    αν (pass_args(f, L"%d", 42) != 2) επίστ 1;
    τυπ::β_αρχή_ρ(f);
    ακ n{};
    αν (τυπ::β_ευ_διάβ_ρ(f, L"%2d", &n) != 1) επίστ 1;
    τυπ::έξ_κ << n << '\n';
}
