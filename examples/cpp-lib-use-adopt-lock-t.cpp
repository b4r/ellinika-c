#include <mutex>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αμ_αποκ gate;
    gate.lock();
    τυπ::τ_ετ_ανάληψ_κλ tag = τυπ::ετ_ανάληψ_κλ;
    τυπ::αποκλ_κλ<τυπ::αμ_αποκ> guard(gate, tag);
    τυπ::έξ_κ << guard.owns_lock() << '\n';
}
