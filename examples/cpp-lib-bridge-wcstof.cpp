#include <cwchar>
#include <cerrno>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ εχαρ text[] = L"4.5a";
    εχαρ* end = κεν_δ;
    errno = 0;
    αυτ n = τυπ::β_ευ_κσε_α(text, &end);
    αν (errno == ERANGE || end == text || *end != L'a') επίστ 1;
    τυπ::έξ_κ << n << '\n';
}
