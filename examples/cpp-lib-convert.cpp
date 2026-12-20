#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::συμβ text = "21";
    δοκ {
        τυπ::τύπ_μεγ_κ used = 0;
        ακ n = τυπ::κείμ_ακ(text, &used);
        αν (used != text.size()) {
            ρίξε τυπ::άκ_όρ("Extra character");
        }
        τυπ::έξ_κ << "ID " + τυπ::σε_κείμ(n) << '\n';
    } πιάσε (σταθ τυπ::βασ_εξ& error) {
        τυπ::σφ_κ << error.what() << '\n';
        επίστ 1;
    }
}
