#include <iosfwd>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::βασ_ροή_εις<χαρ>& source = τυπ::είσ_κ;
    τυπ::βασ_ροή_εξ<χαρ>& dest = τυπ::έξ_κ;
    τυπ::έξ_κ << (&source == &τυπ::είσ_κ && &dest == &τυπ::έξ_κ) << '\n';
}
