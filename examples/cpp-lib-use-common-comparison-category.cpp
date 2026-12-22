#include <compare>
#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση A = τυπ::ισχ_διάτ;
    χρήση B = τυπ::μερ_διάτ;
    χρήση C = τυπ::τ_κοιν_κατσ<A, B>;
    στ_βεβ(τυπ::ίδ_τύπ<C, τυπ::κοιν_κατσ<A, B>::type>);
    τυπ::έξ_κ << τυπ::ίδ_τύπ<C, B> << '\n';
}
