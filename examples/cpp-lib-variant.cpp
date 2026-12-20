#include <iostream>
#include <string>
#include <variant>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::εναλλ<ακ, τυπ::συμβ> value = 42;
    αν (αυτ p = τυπ::πάρε_αν<ακ>(&value)) {
        τυπ::έξ_κ << *p << ' ';
    }
    value = τυπ::συμβ("text");
    αν (τυπ::έχει_τύπ<τυπ::συμβ>(value)) {
        τυπ::επίσκ([](σταθ αυτ& item) {
            τυπ::έξ_κ << item << '\n';
        }, value);
    }
}
