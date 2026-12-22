#include <ios>
#include <sstream>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ in("42kg");
    τυπ::θ_χαρρ start = in.tellg();
    τυπ::πλ_χαρρ length = 2;
    χαρ buf[2];
    αν (!in.read(buf, length)) επίστ 1;
    τυπ::μετατ_ροής moved = in.tellg() - start;
    τυπ::έξ_κ << moved << '\n';
}
