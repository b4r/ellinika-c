#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ item; };
δομή Last τελ {};

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_τελ_κλ<Last>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_τελ_κλ<Box>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
