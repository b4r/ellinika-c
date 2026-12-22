#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{10, 20, 7, 5};
    τυπ::καταν<ακ> alloc;
    αυτ p = alloc.allocate(4);
    αυτ mid = τυπ::μετ_αρχχ(a, a + 2, p);
    τυπ::μετ_πλ_αρχχ(a + 2, 2, mid);
    ακ total = p[0] + p[1] + p[2] + p[3];
    τυπ::κατσ_εύρ(p, p + 4);
    alloc.deallocate(p, 4);
    τυπ::έξ_κ << total << '\n';
}
