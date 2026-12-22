#include <exception>
#include <stdexcept>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    δοκ {
        δοκ {
            ρίξε 42;
        } πιάσε (...) {
            τυπ::ρίξε_αιτ(τυπ::σφ_εκτ("input"));
        }
    } πιάσε (σταθ τυπ::εμφ_εξ& outer) {
        αν (!outer.nested_ptr()) επίστ 1;
        δοκ {
            τυπ::επ_εμφ(outer);
        } πιάσε (ακ n) {
            τυπ::έξ_κ << n << '\n';
        }
    }
}
