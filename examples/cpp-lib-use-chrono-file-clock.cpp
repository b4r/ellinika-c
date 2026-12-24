#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Clock = τυπ::ρολ_αρχ;
    τυπ::χρ_στιγ<Clock, τυπ::δευτ_χρ> start{};
    τυπ::στιγ_αρχ<τυπ::δευτ_χρ> first = start;
    αυτ later = first + τυπ::δευτ_χρ{42};
    τυπ::έξ_κ << (later - first).count() << '\n';
}
