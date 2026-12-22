#include <tuple>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ data = τυπ::συν_πλδ(τυπ::φτ_πλδ(40, 100), τυπ::φτ_πλδ(2));
    ακ a = 0, b = 0;
    τυπ::σύνδ_αν(a, τυπ::αγν_στ, b) = data;
    τυπ::έξ_κ << a + b << '\n';
}
