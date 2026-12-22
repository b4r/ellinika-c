#include <string_view>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::όψ_σ_32 word = U"abc";
    τυπ::έξ_κ << (word.substr(1) == U"bc") << '\n';
}
