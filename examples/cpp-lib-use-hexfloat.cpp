#include <ios>
#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εξ out;
    out << τυπ::δεξ_γραφ << 42.0;
    τυπ::έξ_κ << (out.str().substr(0, 2) == "0x") << '\n';
}
