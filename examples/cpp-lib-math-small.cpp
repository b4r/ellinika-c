#include <cmath>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    διπ x = 1e-12;
    τυπ::έξ_κ << (τυπ::τυπ_απολ_π(τυπ::τυπ_εκθ_μ1(τυπ::τυπ_λογ1σ(x)) - x) < 1e-22) << '\n';
}
