#include <spanstream>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ buf[8]{};
    τυπ::ροή_εξ_όψ out(buf);
    out << 42;
    τυπ::ροή_εις_όψ in(out.span());
    ακ n = 0;
    αν (!(in >> n)) επίστ 1;
    τυπ::έξ_κ << (n) << '\n';
}
