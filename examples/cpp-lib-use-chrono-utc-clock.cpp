#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Clock = τυπ::ρολ_παγκ;
    τυπ::χρ_στιγ<Clock, τυπ::δευτ_χρ> start{};
    τυπ::στιγ_παγκ<τυπ::δευτ_χρ> first = start;
    τυπ::δευτ_παγκ later = first + τυπ::δευτ_χρ{42};
    τυπ::έξ_κ << (later - first).count() << '\n';
}
