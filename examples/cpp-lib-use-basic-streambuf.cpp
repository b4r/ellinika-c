#include <streambuf>
#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::γ_εντ_ρ<χαρ>* s0 = τυπ::έξ_κ.rdbuf();
    τυπ::ευ_εντ_ρ* s1 = τυπ::ευρ_έξ.rdbuf();
    τυπ::έξ_κ << (s0 != κεν_δ && s1 != κεν_δ) << '\n';
}
