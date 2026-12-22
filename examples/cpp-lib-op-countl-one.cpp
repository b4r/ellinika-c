#include <bit>
#include <limits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    απρ value = ~8u;
    αυτ result = τυπ::αρχ_μον(value);
    τυπ::έξ_κ << (result == τυπ::αρ_όρ<απρ>::digits - 4) << '\n';
}
