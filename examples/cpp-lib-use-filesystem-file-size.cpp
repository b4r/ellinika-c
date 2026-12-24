#include <filesystem>
#include <system_error>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διαδρ_αρχ source(__FILE__);
    αυτ bytes = τυπ::μεγ_αρχβ(source);
    αυτ links = τυπ::πλ_συνδ(source);
    τυπ::έξ_κ << (bytes > 0 && links > 0 && !τυπ::κεν_αρκατ(source)) << '\n';
}
