#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ λογικ first = τυπ::ιδ_σύζ<τυπ::τ_αληθ, τυπ::τ_αληθ>::value;
    σταθ_έκφρ λογικ second = τυπ::ε_σύζ<τυπ::τ_αληθ, τυπ::τ_ψευδ>;
    στ_βεβ(first && !second);
    τυπ::έξ_κ << first << ' ' << second << '\n';
}
