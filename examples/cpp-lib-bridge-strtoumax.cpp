#include <cinttypes>
#include <cerrno>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ χαρ text[] = "2Az";
    χαρ* end = κεν_δ;
    errno = 0;
    αυτ n = τυπ::β_κσε_αμεγ(text, &end, 16);
    αν (errno == ERANGE || end == text || *end != 'z') επίστ 1;
    τυπ::έξ_κ << n << '\n';
}
