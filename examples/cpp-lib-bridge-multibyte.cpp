#include <cwchar>
#include <climits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κατ_πολ_μετ size{}, read{}, write{};
    εχαρ wc{};
    χαρ bytes[MB_LEN_MAX]{};
    αν (τυπ::β_μήκ_πβρ("A", 1, &size) != 1) επίστ 1;
    αν (τυπ::β_πβρ_ευ(&wc, "A", 1, &read) != 1) επίστ 1;
    τυπ::έξ_κ << (τυπ::β_ευρ_πβ(bytes, wc, &write) == 1 && bytes[0] == 'A') << '\n';
}
