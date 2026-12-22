#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ item; };
δομή Twin { ακ other; };

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_συμβ_διάτ<Box, Twin>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_συμβ_διάτ<Box, ακ>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
