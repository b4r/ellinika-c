#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

δομή Poly { εικ ~Poly() = default; };

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_μον_αναπ<απρ χαρ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_μον_αναπ<Poly>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
