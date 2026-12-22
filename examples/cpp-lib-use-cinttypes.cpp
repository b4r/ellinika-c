#include <cinttypes>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ* end = nullptr;
    αυτ n = τυπ::κειμ_μεγ_ακ("-84", &end, 10);
    αν (*end != 0) επίστ 1;
    τυπ::αποτ_μεγ_διαίρ parts = τυπ::διαίρ_μεγ_ακ(τυπ::απ_μεγ_ακ(n), 2);
    τυπ::έξ_κ << (parts.quot) << '\n';
}
