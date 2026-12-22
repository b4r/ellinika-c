#include <codecvt>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μετατρ_κωδ8<char32_t> converter;
    τυπ::έξ_κ << (converter.max_length() > 0) << '\n';
}
