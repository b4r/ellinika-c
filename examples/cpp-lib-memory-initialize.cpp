#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::καταν<ακ> alloc;
    ακ* p = alloc.allocate(4);
    τυπ::προκ_εύρ(p, p + 1);
    τυπ::προκ_πλ(p + 1, 1);
    τυπ::κατ_ευ_τ(p + 2, p + 3);
    τυπ::κατ_πλ_τ(p + 3, 1);
    p[0] = 40;
    p[1] = 2;
    ακ total = p[0] + p[1] + p[2] + p[3];
    τυπ::κατσ_εύρ(p, p + 4);
    alloc.deallocate(p, 4);
    τυπ::έξ_κ << total << '\n';
}
