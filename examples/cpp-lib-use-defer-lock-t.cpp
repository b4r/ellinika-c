#include <mutex>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αμ_αποκ gate;
    τυπ::τ_ετ_αναβ_κλ tag = τυπ::ετ_αναβ_κλ;
    τυπ::αποκλ_κλ<τυπ::αμ_αποκ> guard(gate, tag);
    αν (guard.owns_lock()) επίστ 1;
    guard.lock();
    τυπ::έξ_κ << guard.owns_lock() << '\n';
}
