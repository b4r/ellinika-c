#include <format>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ s = τυπ::μορφ_κειμ("{:04d}", 42);
    αν (τυπ::μέγ_μορφ("{:04d}", 42) != s.size()) επίστ 1;
    χαρ text[5]{};
    τυπ::μορφ_προς(text, "{:04d}", 42);
    τυπ::έξ_κ << (text) << '\n';
}
