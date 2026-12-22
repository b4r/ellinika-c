#include <ctime>
#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_ρολ tick = τυπ::β_ρολ_επ();
    αν (tick == στατ_μετ<τυπ::β_ρολ>(-1)) επίστ 1;
    τυπ::έξ_κ << τυπ::είν_αριθ<τύπ_εκφ(tick)> << '\n';
}
