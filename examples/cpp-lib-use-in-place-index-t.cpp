#include <utility>
#include <variant>
#include <tuple>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::τ_ετ_επιτ_θ<1> tag = τυπ::ετ_επιτ_θ<1>;
    τυπ::εναλλ<ακ, ακ> item(tag, 42);
    τυπ::έξ_κ << τυπ::στ_πλδ<1>(item) << '\n';
}
