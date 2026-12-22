#include <cstdlib>
#include <cstring>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    απρ χαρ zero[4]{};
    κενό* p = τυπ::β_μηδδέσμ(4, 1);
    αν (!p) επίστ 1;
    λογικ ok = τυπ::τυπ_συγκ_μν(p, zero, 4) == 0;
    τυπ::β_αποδ(p);
    τυπ::έξ_κ << ok << '\n';
}
