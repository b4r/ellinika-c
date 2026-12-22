#include <filesystem>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ p = "data";
    p /= "answer.txt";
    τυπ::έξ_κ << (p.filename().string()) << '\n';
}
