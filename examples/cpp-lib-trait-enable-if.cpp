#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση First = τυπ::μτ_ενεργ_αν<αληθές, ακ>::type;
    χρήση Second = τυπ::τ_ενεργ_αν<αληθές, ακ>;
    στ_βεβ(τυπ::ίδ_τύπ<First, Second>);
    τυπ::έξ_κ << (τυπ::ίδ_τύπ<Second, ακ>) << '\n';
}
