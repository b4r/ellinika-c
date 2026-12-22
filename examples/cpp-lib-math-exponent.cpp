#include <cmath>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ exponent = 0;
    διπ f = τυπ::τυπ_διάσπ_εκθ(42.0, &exponent);
    τυπ::έξ_κ << (τυπ::τυπ_σύνθ_εκθ(f, exponent)) << '\n';
}
