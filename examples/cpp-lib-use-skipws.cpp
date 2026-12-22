#include <ios>
#include <sstream>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ input("  A");
    χαρ first{}, next{};
    αν (!(input >> τυπ::κρατ_κεν >> first >> τυπ::παρ_κεν >> next)) επίστ 1;
    τυπ::έξ_κ << '[' << first << ']' << next << '\n';
}
