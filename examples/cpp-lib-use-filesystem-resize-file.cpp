#include <filesystem>
#include <system_error>
#include <type_traits>
#include <cstdint>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ dest("target");
    τυπ::κωδ_σφαλ ec;
    χρήση Result = τύπ_εκφ(τυπ::αλλ_μήκαρ(dest, 42, ec));
    τυπ::έξ_κ << τυπ::ίδ_τύπ<Result, κενό> << '\n';
}
