#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ αυτ n = τυπ::ιδ_μήκ_δ<ακ[2][3], 1>::value;
    στ_βεβ(n == τυπ::τ_μήκ_δ<ακ[2][3], 1>);
    τυπ::έξ_κ << (n == 3) << '\n';
}
