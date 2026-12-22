#include <iostream>
#include <utility>
#include <ellinika-c/ελληνικά.hpp>

πρότ<ον_τύπ T>
ακ change(ακ& value, T&& next) {
    επίστ τυπ::αντ_δώσ(value, τυπ::προώθ<T>(next));
}

ακ κύρια() {
    ακ value = 40;
    ακ old = change(value, 42);
    τυπ::έξ_κ << old << ' ' << value << '\n';
}
