#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ item; };
δομή Poly { εικ ~Poly() = default; };

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_τύπ_αντ<Box>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_τύπ_αντ<Poly>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
