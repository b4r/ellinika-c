#include <ios>
#include <sstream>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εξ out;
    std::wostringstream wide;
    τυπ::κατ_ροή& state = out;
    τυπ::κατ_ευρ& other = wide;
    τυπ::βκ_ροή<χαρ>& same = state;
    same.setf(τυπ::βκ_ροών::showpos);
    τυπ::έξ_κ << ((state.flags() & τυπ::βκ_ροών::showpos) != 0 && other.good()) << '\n';
}
