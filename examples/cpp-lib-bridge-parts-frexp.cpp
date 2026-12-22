#include <cmath>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ partf = 0;
    αν (τυπ::β_διάσπ_εκθ_α(8.0F, &partf) != 0.5 || partf != 4) επίστ 1;
    ακ partl = 0;
    αν (τυπ::β_διάσπ_εκθ_ε(8.0L, &partl) != 0.5 || partl != 4) επίστ 1;
    τυπ::έξ_κ << 1 << '\n';
}
