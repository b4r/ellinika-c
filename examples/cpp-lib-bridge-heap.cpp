#include <cstdlib>
#include <cstring>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    κενό* p = τυπ::β_δέσμ(2);
    αν (!p) επίστ 1;
    τυπ::τυπ_αντ_μν(p, "42", 2);
    κενό* bigger = τυπ::β_αναδέσμ(p, 4);
    αν (!bigger) { τυπ::β_αποδ(p); επίστ 1; }
    λογικ ok = τυπ::τυπ_συγκ_μν(bigger, "42", 2) == 0;
    τυπ::β_αποδ(bigger);
    τυπ::έξ_κ << ok << '\n';
}
