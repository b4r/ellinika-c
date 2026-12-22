#include <variant>
#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Types = τυπ::εναλλ<ακ, μακ>;
    στ_βεβ(τυπ::πλ_τυπ_παρλ<Types>::value == τυπ::τ_πλ_τυπ_παρλ<Types>);
    χρήση Last = τυπ::τ_εναλ_παρλ<1, Types>;
    στ_βεβ(τυπ::ίδ_τύπ<Last, τυπ::γν_εναλ_παρλ<1, Types>::type>);
    τυπ::έξ_κ << τυπ::ίδ_τύπ<Last, μακ> << '\n';
}
