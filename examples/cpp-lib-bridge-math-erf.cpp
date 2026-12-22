#include <cmath>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::έξ_κ << (τυπ::β_σφ(0.0) == 0 &&
            τυπ::β_σφ_α(0.0F) == 0 &&
            τυπ::β_σφ_ε(0.0L) == 0) << '\n';
}
