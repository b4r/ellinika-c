#include <any>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    δοκ {
        τυπ::οποιαδ item = 42;
        (κενό)τυπ::ανάκ_γεν<διπ>(item);
    } πιάσε (σταθ τυπ::απ_οποι&) {
        τυπ::έξ_κ << "caught" << '\n';
    }
}
