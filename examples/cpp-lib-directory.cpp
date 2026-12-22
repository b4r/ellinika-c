#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    std::error_code ec;
    αυτ p = τυπ::τρέχ_διαδρ(ec);
    αν (ec) επίστ 1;
    τυπ::έξ_κ << (τυπ::υπ_διαδρ(p, ec) && τυπ::είν_κατ(p, ec)) << '\n';
}
