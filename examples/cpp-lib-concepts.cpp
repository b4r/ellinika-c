#include <concepts>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

πρότ<ον_τύπ T>
ένν Number = τυπ::ακ_τύπ<T> || τυπ::τύπ_κυ<T>;

πρότ<ον_τύπ T> απαιτ Number<T>
αυτ twice(T x) { επίστ x + x; }

άμ_συν ακ seed() { επίστ 21; }
σταθ_αρχ ακ initial = seed();

ακ κύρια() {
    τυπ::έξ_κ << twice(initial) << ' ' << twice(1.25) << '\n';
}
