#include <filesystem>
#include <system_error>
#include <type_traits>
#include <cstdint>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ dest("target");
    τυπ::κωδ_σφαλ ec;
    χρήση Result = τύπ_εκφ(τυπ::αν_συσ(dest, ec));
    τυπ::έξ_κ << τυπ::ίδ_τύπ<Result, τυπ::διαδρ_αρχ> << '\n';
}
