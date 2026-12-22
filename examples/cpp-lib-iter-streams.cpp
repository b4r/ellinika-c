#include <iterator>
#include <sstream>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ input("42");
    τυπ::επ_εισ<ακ> current(input), last;
    τυπ::επ_εξ<ακ> dest(τυπ::έξ_κ);
    αν (current != last) *dest = *current;
    τυπ::έξ_κ << '\n';
}
