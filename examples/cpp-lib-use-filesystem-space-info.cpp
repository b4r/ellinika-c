#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κωδ_σφαλ ec;
    τυπ::πληρ_χώρ info = τυπ::χώρ_δίσκ(".", ec);
    αν (ec) επίστ 1;
    τυπ::έξ_κ << (info.available <= info.free) << '\n';
}
