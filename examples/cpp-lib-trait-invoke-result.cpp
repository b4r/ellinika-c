#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση First = τυπ::μτ_απ_κλ<μακ (*)(ακ), ακ>::type;
    χρήση Second = τυπ::τ_απ_κλ<μακ (*)(ακ), ακ>;
    στ_βεβ(τυπ::ίδ_τύπ<First, Second>);
    τυπ::έξ_κ << (τυπ::ίδ_τύπ<Second, μακ>) << '\n';
}
