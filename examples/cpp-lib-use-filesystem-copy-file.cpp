#include <filesystem>
#include <system_error>
#include <type_traits>
#include <cstdint>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ source("sample");
    τυπ::διαδρ_αρχ dest("target");
    τυπ::κωδ_σφαλ ec;
    χρήση Result = τύπ_εκφ(τυπ::αντ_καναρ(source, dest, τυπ::επιλ_ανταρ::skip_existing, ec));
    τυπ::έξ_κ << τυπ::ίδ_τύπ<Result, λογικ> << '\n';
}
