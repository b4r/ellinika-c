#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κωδ_σφαλ code = τυπ::δημ_κσ(τυπ::γεν_σφ::invalid_argument);
    τυπ::συν_σφ condition = τυπ::δημ_σσ(τυπ::γεν_σφ::invalid_argument);
    τυπ::έξ_κ << (code == condition) << '\n';
}
