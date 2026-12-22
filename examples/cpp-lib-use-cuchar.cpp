#include <cuchar>
#include <cwchar>
#include <climits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    std::mbstate_t state{};
    char32_t c{};
    αν (τυπ::αποκ_χαρ32(&c, "A", 1, &state) != 1) επίστ 1;
    χαρ buf[MB_LEN_MAX];
    αν (τυπ::κωδ_χαρ32(buf, c, &state) != 1) επίστ 1;
    τυπ::έξ_κ << (buf[0]) << '\n';
}
