#include <variant>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    δοκ {
        τυπ::εναλλ<ακ, διπ> item = 42;
        (κενό)τυπ::στ_πλδ<διπ>(item);
    } πιάσε (σταθ τυπ::ακ_παραλ&) {
        τυπ::έξ_κ << "caught" << '\n';
    }
}
