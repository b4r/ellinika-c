#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> n{40};
    ακ old = n.exchange(42, τυπ::αποκτ_δημ_μν);
    τυπ::έξ_κ << old << ' ' << n.load() << '\n';
}
