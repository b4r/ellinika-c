#include <locale>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ loc = τυπ::τοπ_ρυθμ_κ::classic();
    σταθ αυτ& facet = τυπ::χρησ_τοπ<τυπ::αρ_στιξ<χαρ>>(loc);
    τυπ::έξ_κ << (facet.decimal_point()) << '\n';
}
