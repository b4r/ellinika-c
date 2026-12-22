#include <exception>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::δκ_εξαίρ saved;
    δοκ {
        ρίξε 42;
    } πιάσε (...) {
        saved = τυπ::τρ_εξαίρ();
    }
    αν (!saved) επίστ 1;
    δοκ {
        τυπ::επ_εξαίρ(saved);
    } πιάσε (ακ n) {
        τυπ::έξ_κ << n << '\n';
    }
}
