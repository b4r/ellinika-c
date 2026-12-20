#include <iostream>
#include <optional>
#include <string_view>
#include <ellinika-c/ελληνικά.hpp>

τυπ::προαιρ<ακ> digit(τυπ::όψη_συμβ text) {
    αν (text == "0") επίστ 0;
    επίστ τυπ::απ_τιμ;
}

ακ κύρια() {
    τυπ::έξ_κ << digit("0").value_or(9) << ' '
              << digit("?").value_or(9) << '\n';
}
