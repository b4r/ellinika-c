#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    δομή Item : τυπ::κοιν_εαυτ<Item> { ακ value = 42; };
    αυτ a = τυπ::κατ_κοιν<Item>(τυπ::καταν<Item>{});
    αυτ b = a->shared_from_this();
    τυπ::διάτ_ιδ<κενό> before;
    τυπ::έξ_κ << (!before(a, b) && !before(b, a) ? b->value : 0) << '\n';
}
