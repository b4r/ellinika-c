#include <istream>
#include <sstream>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ text("  42");
    τυπ::ροή_εις_χ& input = text;
    ακ n = 0;
    αν (!(input >> τυπ::παράλ_λευκ >> n)) επίστ 1;
    τυπ::έξ_κ << (n) << '\n';
}
