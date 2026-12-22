#include <regex>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::συμβ s = "id=42";
    τυπ::καν_έκφρ pattern("id=([0-9]+)");
    τυπ::αντιστ_κειμ m;
    αν (!τυπ::πλήρ_αντ(s, m, pattern)) επίστ 1;
    αν (!τυπ::αναζ_εκφρ(s, pattern)) επίστ 1;
    τυπ::έξ_κ << (τυπ::αντ_εκφρ(s, pattern, "$1")) << '\n';
}
