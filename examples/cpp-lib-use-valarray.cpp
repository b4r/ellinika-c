#include <valarray>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αρ_πίν<ακ> values{10, 9, 11};
    values *= 2;
    τυπ::αρ_πίν<ακ> picked = values[τυπ::τομ_πίν(0, 2, 2)];
    τυπ::έξ_κ << (picked.sum()) << '\n';
}
