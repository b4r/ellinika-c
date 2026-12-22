#include <cinttypes>
#include <cerrno>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ εχαρ text[] = L"2Az";
    εχαρ* end = κεν_δ;
    errno = 0;
    αυτ n = τυπ::β_ευ_κσε_αμεγ(text, &end, 16);
    αν (errno == ERANGE || end == text || *end != L'z') επίστ 1;
    τυπ::έξ_κ << n << '\n';
}
