#include <optional>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::τ_κενεπ empty = τυπ::απ_τιμ;
    αυτ item = τυπ::δημ_προαιρ(42);
    τυπ::έξ_κ << item.value_or(0) << ' ';
    item = empty;
    τυπ::έξ_κ << item.value_or(0) << '\n';
}
