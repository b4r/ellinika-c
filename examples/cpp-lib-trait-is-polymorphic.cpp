#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Box { ακ item; };
δομή Poly { εικ ~Poly() = default; };

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_πολυμ<Poly>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_πολυμ<Box>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
