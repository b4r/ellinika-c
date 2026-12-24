#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> n{40};
    ακ expected = n.load();
    όσο (!τυπ::β_ατ_συναλ_ασθ(&n, &expected, expected + 2)) {}
    τυπ::έξ_κ << n.load() << '\n';
}
