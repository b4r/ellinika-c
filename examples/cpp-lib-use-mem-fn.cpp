#include <functional>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    δομή Item { ακ count; };
    αυτ read = τυπ::συν_μέλ(&Item::count);
    τυπ::έξ_κ << read(Item{42}) << '\n';
}
