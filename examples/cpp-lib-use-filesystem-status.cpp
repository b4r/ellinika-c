#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κωδ_σφαλ ec;
    αυτ target = τυπ::κατ_διαδρ(".", ec);
    αν (ec) επίστ 1;
    αυτ entry = τυπ::κατ_συνδ(".", ec);
    αν (ec) επίστ 1;
    τυπ::έξ_κ << (τυπ::είν_κατ(target) && target.type() == entry.type()) << '\n';
}
