#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::χρ_στιγ<τυπ::ετ_τοπχ, τυπ::ημ_χρ> start{};
    τυπ::τοπ_ημ day = start;
    τυπ::τοπ_στιγ<τυπ::δευτ_χρ> t = day;
    τυπ::τοπ_δευτ later = t + τυπ::δευτ_χρ{42};
    τυπ::έξ_κ << (later - t).count() << '\n';
}
