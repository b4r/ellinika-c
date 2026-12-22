#include <optional>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    δοκ {
        τυπ::προαιρ<ακ> item;
        (κενό)item.value();
    } πιάσε (σταθ τυπ::ακ_προαιρ&) {
        τυπ::έξ_κ << "caught" << '\n';
    }
}
