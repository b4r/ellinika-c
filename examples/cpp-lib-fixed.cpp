#include <iostream>
#include <cstdint>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::τυπ_απ16 first = 40;
    τυπ::τυπ_ακ32 delta = 2;
    τυπ::τυπ_ακ64 result = στατ_μετ<τυπ::τυπ_ακ64>(first) + delta;
    τυπ::έξ_κ << result << '\n';
}
