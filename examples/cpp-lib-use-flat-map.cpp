#include <flat_map>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::επ_χάρτ<ακ, ακ> m{{1, 40}};
    τυπ::επ_πολυχ<ακ, ακ> many{{1, 4}, {1, 8}};
    τυπ::έξ_κ << (m.at(1) + many.count(1)) << '\n';
}
