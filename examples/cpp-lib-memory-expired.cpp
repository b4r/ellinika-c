#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ασθ_δείκ<ακ> weak;
    δοκ {
        τυπ::κοιν_δείκ<ακ> p(weak);
    } πιάσε (σταθ τυπ::ληγ_ασθ&) {
        τυπ::έξ_κ << weak.expired() << '\n';
    }
}
