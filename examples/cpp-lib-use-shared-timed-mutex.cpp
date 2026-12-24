#include <shared_mutex>
#include <mutex>
#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Gate = τυπ::χρ_κοιν_απ;
    Gate gate;
    τυπ::κοιν_προσβ<Gate> guard(gate, τυπ::χιλ_δευτ{1});
    αν (!guard.owns_lock()) guard.lock();
    τυπ::έξ_κ << guard.owns_lock() << '\n';
}
