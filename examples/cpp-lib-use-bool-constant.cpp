#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Flag = τυπ::σταθ_λογτ<(2 < 3)>;
    στ_βεβ(τυπ::ίδ_τύπ<Flag, τυπ::τ_αληθ>);
    τυπ::έξ_κ << Flag::value << ' ' << τυπ::τ_ψευδ::value << '\n';
}
