#include <type_traits>
#include <functional>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση First = τυπ::μτ_αποσ_αν<τυπ::περ_αναφ<ακ>>::type;
    χρήση Second = τυπ::τ_αποσ_αν<τυπ::περ_αναφ<ακ>>;
    στ_βεβ(τυπ::ίδ_τύπ<First, Second>);
    τυπ::έξ_κ << (τυπ::ίδ_τύπ<Second, ακ&>) << '\n';
}
