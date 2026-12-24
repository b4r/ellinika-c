#include <mutex>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αμ_αποκ a, b;
    τυπ::αποκλ_κλ<τυπ::αμ_αποκ> left(a, τυπ::ετ_αναβ_κλ);
    τυπ::αποκλ_κλ<τυπ::αμ_αποκ> right(b, τυπ::ετ_αναβ_κλ);
    αν (τυπ::δοκ_πολλά(left, right) != -1) τυπ::κλ_πολλά(left, right);
    τυπ::έξ_κ << (left.owns_lock() && right.owns_lock()) << '\n';
}
