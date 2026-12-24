#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κωδ_σφαλ ec;
    τυπ::τύπ_χραρ stamp = τυπ::τελ_εγγρ(".", ec);
    τυπ::έξ_κ << (!ec && stamp != τυπ::τύπ_χραρ::min()) << '\n';
}
