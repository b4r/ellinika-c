#include <ctime>
#include <string>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ now = τυπ::β_χρν(κεν_δ);
    αν (now == στατ_μετ<τυπ::β_χρ>(-1)) επίστ 1;
    αυτ* local = τυπ::β_τοπ_χρ(&now);
    αν (!local) επίστ 1;
    αυτ* first = τυπ::β_ημ_κ(local);
    αν (!first) επίστ 1;
    τυπ::συμβ copy(first);
    αυτ* second = τυπ::β_χρ_κ(&now);
    τυπ::έξ_κ << (second && copy == second) << '\n';
}
