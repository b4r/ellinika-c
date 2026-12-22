#include <cstdlib>
#include <climits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    εχαρ wc{};
    χαρ bytes[MB_LEN_MAX]{};
    αν (τυπ::β_μήκ_πβ("A", 1) != 1) επίστ 1;
    αν (τυπ::β_πβ_ευ(&wc, "A", 1) != 1) επίστ 1;
    τυπ::έξ_κ << (τυπ::β_ευ_πβ(bytes, wc) == 1 && bytes[0] == 'A') << '\n';
}
