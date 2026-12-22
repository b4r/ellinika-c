#include <flat_set>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::επ_σύν<ακ> s{4, 4};
    τυπ::επ_πολυσ<ακ> m{4, 4};
    τυπ::έξ_κ << (s.count(4) + m.count(4)) << '\n';
}
