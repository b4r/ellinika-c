#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ χαρ grade = 'A';
    προσ βρ offset = -2;
    απρ μακ count = 44;
    πραγ half = 0.5f;
    διπ score = στατ_μετ<διπ>(count) + offset;
    λογικ pass = score > 0 ? αληθές : ψευδές;
    τυπ::έξ_κ << grade << ' ' << score * half << ' ' << pass << '\n';
    επίστ 0;
}
