#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ item; };

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_κλάσ<Box>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_κλάσ<ακ>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
