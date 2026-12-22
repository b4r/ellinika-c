#include <string_view>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::όψ_σ_ευ word = L"abc";
    τυπ::έξ_κ << (word.substr(1) == L"bc") << '\n';
}
