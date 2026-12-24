#include <filesystem>
#include <system_error>
#include <type_traits>
#include <cstdint>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ dest("target");
    τυπ::κωδ_σφαλ ec;
    χρήση Result = τύπ_εκφ(τυπ::ορ_δικαρ(dest, τυπ::δικ_σταρ::owner_read, τυπ::επιλ_δικ::add, ec));
    τυπ::έξ_κ << τυπ::ίδ_τύπ<Result, κενό> << '\n';
}
