#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ανάγ_αρχ input;
    τυπ::εγγρ_αρχ output;
    αν (!input.is_open() && !output.is_open()) {
        τυπ::αμφ_ροή memory;
        memory << "answer 42";
        τυπ::συμβ label;
        ακ n;
        αν (memory >> label >> n) τυπ::έξ_κ << n << '\n';
    }
}
