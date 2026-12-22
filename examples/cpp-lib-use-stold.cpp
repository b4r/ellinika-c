#include <string>
#include <stdexcept>
#include <cstddef>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    για (σταθ χαρ* input : {"4.2e1", "3kg", ""}) {
        δοκ {
            τυπ::τύπ_μεγ_κ end = 0;
            τυπ::συμβ text(input);
            αυτ n = τυπ::κείμ_εκτ(text, &end);
            αν (end == text.size()) τυπ::έξ_κ << n << '\n';
            αλλ τυπ::έξ_κ << "suffix\n";
        } πιάσε (σταθ τυπ::άκ_όρ&) {
            τυπ::έξ_κ << "invalid\n";
        } πιάσε (σταθ τυπ::εκτ_ευρ&) {
            τυπ::έξ_κ << "range\n";
        }
    }
}
