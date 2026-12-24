#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Clock = τυπ::ρολ_συσ;
    τυπ::δευτ_συσ start{τυπ::δευτ_χρ{42}};
    αυτ a = τυπ::μετ_ρολ<Clock>(start);
    αυτ b = τυπ::καν_μετρ<Clock, Clock>{}(start);
    τυπ::έξ_κ << (a == b && b == start) << '\n';
}
