#include <cstdint>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ x = 42;
    κενό* p = &x;
    αυτ address = μετ_ερμ<τυπ::τυπ_ακ_δκ>(p);
    τυπ::έξ_κ << (μετ_ερμ<κενό*>(address) == p) << '\n';
}
