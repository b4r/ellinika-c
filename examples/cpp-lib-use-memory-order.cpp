#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διάτ_ατμ order = τυπ::σειρ_συν_μν;
    τυπ::ατομ_τιμ<ακ> n{0};
    n.store(42, order);
    τυπ::έξ_κ << n.load(order) << '\n';
}
