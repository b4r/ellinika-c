#include <tuple>
#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Types = τυπ::πλειάδα<ακ, μακ>;
    στ_βεβ(τυπ::πλ_τυπ_πλδ<Types>::value == τυπ::τ_πλ_τυπ_πλδ<Types>);
    χρήση Last = τυπ::τ_στοιχ_πλδ<1, Types>;
    στ_βεβ(τυπ::ίδ_τύπ<Last, τυπ::γν_στοιχ_πλδ<1, Types>::type>);
    τυπ::έξ_κ << τυπ::ίδ_τύπ<Last, μακ> << '\n';
}
