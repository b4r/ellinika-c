#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ_έκφρ αυτ n = τυπ::ιδ_ευθ_τ<ακ>::value;
    στ_βεβ(n == τυπ::τ_ευθ_τ<ακ>);
    τυπ::έξ_κ << (n == στοίχ_του(ακ)) << '\n';
}
