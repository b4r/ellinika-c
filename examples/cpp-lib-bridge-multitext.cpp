#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κατ_πολ_μετ read{}, write{};
    σταθ χαρ* src = "42";
    εχαρ wide[3]{};
    αν (τυπ::β_πβρ_ευκ(wide, &src, 3, &read) != 2 || src) επίστ 1;
    σταθ εχαρ* p = wide;
    χαρ text[3]{};
    αν (τυπ::β_ευκρ_πβ(text, &p, 3, &write) != 2 || p) επίστ 1;
    τυπ::έξ_κ << text << '\n';
}
