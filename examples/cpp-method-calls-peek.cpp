#include <sstream>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ s("id:42\n");
    s.παρ_χρ(3, ':');
    αν (s.δες_χ() != '4') επίστ 1;
    χαρ digit{};
    αν (!s.πάρε_περ(digit) || !s.πίσω_χ(digit)) επίστ 1;
    αν (!s.πάρε_περ(digit) || !s.αναίρ_χ()) επίστ 1;
    χαρ line[3]{};
    αν (!s.αν_γρπ(line, 3)) επίστ 1;
    τυπ::έξ_κ << line << '\n';
}
