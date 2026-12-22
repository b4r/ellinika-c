#include <stdexcept>
#include <exception>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    δοκ {
        ρίξε τυπ::σφ_υπο("underflow");
    } πιάσε (σταθ τυπ::σφ_εκτ& problem) {
        τυπ::έξ_κ << problem.what() << '\n';
    }
}
