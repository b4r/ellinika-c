#include <cstdlib>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    εχαρ wide[3]{};
    χαρ bytes[3]{};
    αν (τυπ::β_πβ_ευκ(wide, "42", 3) != 2) επίστ 1;
    αν (τυπ::β_ευκ_πβ(bytes, wide, 3) != 2) επίστ 1;
    τυπ::έξ_κ << bytes << '\n';
}
