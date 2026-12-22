#include <iterator>
#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση P = σταθ ακ*;
    χρήση Value = τυπ::τ_τιμ_επ<P>;
    χρήση Ref = τυπ::τ_αν_επ<P>;
    χρήση Moved = τυπ::τ_δε_επ<P>;
    χρήση Traits = τυπ::ιδ_επ<P>;
    στ_βεβ(τυπ::ίδ_τύπ<Moved, σταθ ακ&&>);
    στ_βεβ(τυπ::ίδ_τύπ<Traits::value_type, Value>);
    ακ a[]{40, 2};
    τυπ::τ_απ_επ<P> i = 1;
    Ref x = a[i];
    Value y = a[0];
    τυπ::έξ_κ << x + y << '\n';
}
