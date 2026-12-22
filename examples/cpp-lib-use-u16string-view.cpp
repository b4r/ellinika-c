#include <string_view>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::όψ_σ_16 word = u"abc";
    τυπ::έξ_κ << (word.substr(1) == u"bc") << '\n';
}
