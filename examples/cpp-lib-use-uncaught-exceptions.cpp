#include <exception>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Watch {
    ~Watch() { τυπ::έξ_κ << τυπ::πλ_εκκ_εξ() << ' '; }
};

ακ κύρια() {
    δοκ {
        Watch guard;
        ρίξε 42;
    } πιάσε (...) {
        τυπ::έξ_κ << τυπ::πλ_εκκ_εξ() << '\n';
    }
}
