#include <mutex>
#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Gate = τυπ::ανδ_αποκ;
    Gate gate;
    τυπ::φρ_κλ<Gate> outer(gate);
    τυπ::αποκλ_κλ<Gate> guard(gate);
    τυπ::έξ_κ << guard.owns_lock() << '\n';
}
