#include <cfenv>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ mode = τυπ::διαβ_στρογ();
    αν (mode < 0) επίστ 1;
    τυπ::έξ_κ << (τυπ::β_κδ_θστρ(mode) == 0) << '\n';
}
