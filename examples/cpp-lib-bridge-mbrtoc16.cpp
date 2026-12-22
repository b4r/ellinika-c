#include <cuchar>
#include <climits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κατ_πολ_μετ in{}, out{};
    χαρ16 unit{};
    χαρ bytes[MB_LEN_MAX]{};
    αν (τυπ::β_πβ_χ16(&unit, "A", 1, &in) != 1) επίστ 1;
    τυπ::έξ_κ << (τυπ::β_χ16_πβ(bytes, unit, &out) == 1 && bytes[0] == 'A') << '\n';
}
