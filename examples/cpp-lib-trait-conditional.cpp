#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση First = τυπ::μτ_επιλογ<ψευδές, ακ, διπ>::type;
    χρήση Second = τυπ::τ_επιλογ<ψευδές, ακ, διπ>;
    στ_βεβ(τυπ::ίδ_τύπ<First, Second>);
    τυπ::έξ_κ << (τυπ::ίδ_τύπ<Second, διπ>) << '\n';
}
