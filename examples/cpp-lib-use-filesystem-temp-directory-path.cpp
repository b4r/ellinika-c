#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κωδ_σφαλ ec;
    αυτ tmp = τυπ::διαδρ_προσ(ec);
    αν (ec) επίστ 1;
    τυπ::έξ_κ << τυπ::είν_κατ(tmp) << '\n';
}
