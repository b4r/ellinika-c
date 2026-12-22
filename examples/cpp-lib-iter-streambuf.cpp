#include <iterator>
#include <sstream>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ input("42");
    τυπ::επ_ενδ_εισ<χαρ> pos(input), last;
    τυπ::επ_ενδ_εξ<χαρ> dest(τυπ::έξ_κ);
    όσο (pos != last) *dest++ = *pos++;
    τυπ::έξ_κ << '\n';
}
