#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> n{40};
    ακ expected = 0;
    αν (τυπ::β_ατ_συναλ_ισχ(&n, &expected, expected + 2)) επίστ 1;
    αν (!τυπ::β_ατ_συναλ_ισχ(&n, &expected, expected + 2)) επίστ 1;
    τυπ::έξ_κ << n.load() << '\n';
}
