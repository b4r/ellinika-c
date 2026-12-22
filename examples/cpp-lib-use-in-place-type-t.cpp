#include <utility>
#include <variant>
#include <tuple>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::τ_ετ_επιτ_τ<ακ> tag = τυπ::ετ_επιτ_τ<ακ>;
    τυπ::εναλλ<ακ, μακ> item(tag, 42);
    τυπ::έξ_κ << τυπ::στ_πλδ<ακ>(item) << '\n';
}
