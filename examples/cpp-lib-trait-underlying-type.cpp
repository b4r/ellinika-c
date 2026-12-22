#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

απαριθ κλ Color : ακ { red, blue };

ακ κύρια() {
    χρήση First = τυπ::μτ_υποκ<Color>::type;
    χρήση Second = τυπ::τ_υποκ<Color>;
    στ_βεβ(τυπ::ίδ_τύπ<First, Second>);
    τυπ::έξ_κ << (τυπ::ίδ_τύπ<Second, ακ>) << '\n';
}
