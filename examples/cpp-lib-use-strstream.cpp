#include <strstream>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::παλ_ροή_εις input("42");
    ακ n = 0;
    αν (!(input >> n)) επίστ 1;
    τυπ::έξ_κ << (n) << '\n';
}
