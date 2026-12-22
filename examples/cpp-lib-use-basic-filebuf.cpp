#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::γ_εντ_αρ<χαρ> s0;
    τυπ::ευ_εντ_αρ s1;
    τυπ::στ_εντ_αρ s2;
    τυπ::έξ_κ << (!s0.is_open() && !s1.is_open() && !s2.is_open()) << '\n';
}
