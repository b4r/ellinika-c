#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> n{40};
    ακ old = τυπ::β_ατ_αποκλ(&n, 10);
    τυπ::έξ_κ << old << ' ' << n.load() << '\n';
}
