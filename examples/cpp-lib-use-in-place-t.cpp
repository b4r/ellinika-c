#include <utility>
#include <optional>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::τ_ετ_επιτ tag = τυπ::ετ_επιτ;
    τυπ::προαιρ<ακ> item(tag, 42);
    τυπ::έξ_κ << *item << '\n';
}
