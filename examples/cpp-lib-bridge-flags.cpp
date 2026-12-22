#include <cfenv>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_εξ_κιν flags{};
    αν (τυπ::β_κδ_καθεξ(FE_ALL_EXCEPT)) επίστ 1;
    αν (τυπ::β_κδ_σημ(&flags, FE_ALL_EXCEPT)) επίστ 1;
    αν (τυπ::β_κδ_θσημ(&flags, FE_ALL_EXCEPT)) επίστ 1;
    τυπ::έξ_κ << (τυπ::β_κδ_έλεξ(FE_ALL_EXCEPT) == 0) << '\n';
}
