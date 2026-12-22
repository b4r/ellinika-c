#include <ctime>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ανάλ_ημ day{};
    day.tm_year = 124;
    day.tm_mon = 1;
    day.tm_mday = 29;
    χαρ s[20];
    αν (!τυπ::τυπ_μορφ_χρ(s, μγθ s, "%Y-%m-%d", &day)) επίστ 1;
    τυπ::έξ_κ << (s) << '\n';
}
