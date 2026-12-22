#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ item; };
δομή Twin { ακ other; };

ακ κύρια() {
    τυπ::έξ_κ << τυπ::αντίστ_μέλ(&Box::item, &Twin::other) << '\n';
}
