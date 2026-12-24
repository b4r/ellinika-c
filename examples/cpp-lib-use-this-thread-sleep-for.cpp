#include <thread>
#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Clock = τυπ::ρολ_μον;
    αυτ deadline = Clock::now() + τυπ::χιλ_δευτ{2};
    τυπ::διάλ_νημ(τυπ::χιλ_δευτ{1});
    τυπ::έως_νημ(deadline);
    τυπ::έξ_κ << (Clock::now() >= deadline) << '\n';
}
