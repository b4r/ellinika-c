#include <functional>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ total = 40;
    σταθ ακ step = 2;
    τυπ::περ_συν<κενό(ακ&, σταθ ακ&)> add =
        [](ακ& n, σταθ ακ& k) { n += k; };
    τυπ::κάλ_συν(add, τυπ::αναφ_αντ(total), τυπ::σταθ_αναφ(step));
    τυπ::έξ_κ << total << '\n';
}
