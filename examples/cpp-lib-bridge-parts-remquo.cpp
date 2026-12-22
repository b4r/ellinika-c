#include <cmath>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ part = 0;
    αν (τυπ::β_υπολ_πηλ(7.0, 4.0, &part) != -1 || part != 2) επίστ 1;
    ακ partf = 0;
    αν (τυπ::β_υπολ_πηλ_α(7.0F, 4.0F, &partf) != -1 || partf != 2) επίστ 1;
    ακ partl = 0;
    αν (τυπ::β_υπολ_πηλ_ε(7.0L, 4.0L, &partl) != -1 || partl != 2) επίστ 1;
    τυπ::έξ_κ << 1 << '\n';
}
