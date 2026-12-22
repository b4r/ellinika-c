#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_άρν<τυπ::τ_ψευδ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_άρν<τυπ::τ_αληθ>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
