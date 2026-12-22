#include <expected>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::τ_ετ_απ failure = τυπ::ετ_απ;
    τυπ::αποτ_σφ<ακ, ακ> item(failure, 42);
    δοκ {
        (κενό)item.value();
    } πιάσε (σταθ τυπ::ακ_αναμ<ακ>& problem) {
        τυπ::έξ_κ << problem.error() << '\n';
    }
}
