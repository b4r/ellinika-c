#include <istream>
#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    std::wstringstream buf0(L"42");
    τυπ::ευ_εισρ& s0 = buf0;
    ακ n0{};
    s0 >> n0;
    τυπ::έξ_κ << (n0 == 42) << '\n';
}
