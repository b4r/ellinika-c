#include <expected>
#include <iostream>
#include <string_view>
#include <ellinika-c/ελληνικά.hpp>

τυπ::αποτ_σφ<απρ, τυπ::όψη_συμβ> divide(απρ a, απρ b) {
    αν (b == 0) επίστ τυπ::απρ_σφ(τυπ::όψη_συμβ{"division by zero"});
    επίστ a / b;
}

ακ κύρια() {
    αυτ good = divide(84, 2);
    αυτ bad = divide(84, 0);
    αν (good && !bad) τυπ::έξ_κ << *good << ' ' << bad.error() << '\n';
}
