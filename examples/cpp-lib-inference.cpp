#include <iostream>
#include <type_traits>
#include <ellinika-c/ελληνικά.hpp>

ορ_τυπ ακ Number;
χρήση Result = μακ;
πρότ<ον_τύπ T>
σταθ_έκφρ Result twice(T x) { επίστ στατ_μετ<Result>(x) * 2; }

ακ κύρια() {
    Number n = 21;
    αυτ answer = twice(n);
    στ_βεβ(τυπ::ίδ_τύπ<τύπ_εκφ(answer), Result>);
    τυπ::έξ_κ << answer << '\n';
}
