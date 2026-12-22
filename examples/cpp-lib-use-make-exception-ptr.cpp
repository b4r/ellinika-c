#include <exception>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ saved = τυπ::δημ_δκ_εξ(42);
    δοκ {
        τυπ::επ_εξαίρ(saved);
    } πιάσε (ακ n) {
        τυπ::έξ_κ << n << '\n';
    }
}
