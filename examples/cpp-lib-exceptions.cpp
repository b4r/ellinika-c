#include <iostream>
#include <stdexcept>
#include <exception>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    δοκ {
        ακ position = 3;
        αν (position >= 3) ρίξε τυπ::εκτ_ευρ("outside");
    } πιάσε (σταθ τυπ::σφ_λογ& error) {
        τυπ::έξ_κ << error.what() << '\n';
    } πιάσε (...) {
        τυπ::τερμ_εξ();
    }
}
