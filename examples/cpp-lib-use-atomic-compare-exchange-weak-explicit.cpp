#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> n{40};
    ακ expected = n.load();
    όσο (!τυπ::β_ατ_συναλ_ασθ_ρ(&n, &expected, expected + 2, τυπ::χαλαρ_μν, τυπ::χαλαρ_μν)) {}
    τυπ::έξ_κ << n.load() << '\n';
}
