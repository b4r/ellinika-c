#include <random>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::γεν_μερ engine(42);
    τυπ::ομ_κατ_ακ<ακ> dice(1, 6);
    τυπ::ομ_κατ_πρ<διπ> unit(0.0, 1.0);
    ακ n = dice(engine);
    διπ x = unit(engine);
    τυπ::έξ_κ << (n >= 1 && n <= 6 && x >= 0 && x < 1) << '\n';
}
