#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ x, y; };

ακ κύρια() {
    αυτ x = τυπ::δκ_κλάσ(&Box::x);
    αυτ y = τυπ::δκ_κλάσ(&Box::y);
    τυπ::έξ_κ << x << ' ' << y << '\n';
}
