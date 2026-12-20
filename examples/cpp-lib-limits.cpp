#include <iostream>
#include <limits>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ ακ limit = τυπ::αρ_όρ<ακ>::max();
    ακ value = limit - 1;
    ακ step = 2;
    αν (value > limit - step) {
        τυπ::έξ_κ << "overflow\n";
    } αλλ {
        τυπ::έξ_κ << value + step << '\n';
    }
}
