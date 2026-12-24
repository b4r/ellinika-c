#include <mutex>
#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Gate = τυπ::χρ_ανδ_απ;
    Gate gate;
    τυπ::φρ_κλ<Gate> outer(gate);
    τυπ::αποκλ_κλ<Gate> guard(gate, τυπ::χιλ_δευτ{1});
    αν (!guard.owns_lock()) guard.lock();
    τυπ::έξ_κ << guard.owns_lock() << '\n';
}
