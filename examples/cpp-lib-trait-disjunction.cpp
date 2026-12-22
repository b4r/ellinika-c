#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_διάζ<τυπ::τ_ψευδ, τυπ::τ_αληθ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_διάζ<τυπ::τ_ψευδ, τυπ::τ_ψευδ>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
