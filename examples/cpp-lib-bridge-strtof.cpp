#include <cstdlib>
#include <cerrno>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ χαρ text[] = "4.5a";
    χαρ* end = κεν_δ;
    errno = 0;
    αυτ n = τυπ::β_κσε_α(text, &end);
    αν (errno == ERANGE || end == text || *end != 'a') επίστ 1;
    τυπ::έξ_κ << n << '\n';
}
