#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::μήν_ημ leap = τυπ::φεβ / 29;
    τυπ::έτ_μήν month = τυπ::ημ_έτος{2025} / leap.month();
    αυτ date = month / leap.day();
    τυπ::έξ_κ << leap.ok() << ' ' << date.ok() << '\n';
}
