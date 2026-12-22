#include <cmath>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    διπ part = 0;
    αν (τυπ::β_διάσπ_π(3.5, &part) != 0.5 || part != 3) επίστ 1;
    πραγ partf = 0;
    αν (τυπ::β_διάσπ_π_α(3.5F, &partf) != 0.5 || partf != 3) επίστ 1;
    μακ διπ partl = 0;
    αν (τυπ::β_διάσπ_π_ε(3.5L, &partl) != 0.5 || partl != 3) επίστ 1;
    τυπ::έξ_κ << 1 << '\n';
}
