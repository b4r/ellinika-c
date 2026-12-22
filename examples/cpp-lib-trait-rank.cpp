#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ αυτ n = τυπ::ιδ_πλ_δ<ακ[2][3]>::value;
    στ_βεβ(n == τυπ::τ_πλ_δ<ακ[2][3]>);
    τυπ::έξ_κ << (n == 2) << '\n';
}
