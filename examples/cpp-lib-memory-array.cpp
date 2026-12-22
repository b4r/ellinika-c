#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::καταν<ακ> alloc;
    ακ* p = alloc.allocate(4);
    τυπ::αρχ_τιμ(p, p + 2, 20);
    αυτ last = τυπ::αρχ_πλ_τιμ(p + 2, 2, 1);
    ακ sum = p[0] + p[1] + p[2] + p[3];
    αυτ mid = τυπ::κατσ_πλ(p, 2);
    τυπ::κατσ_εύρ(mid, last);
    alloc.deallocate(p, 4);
    τυπ::έξ_κ << sum << '\n';
}
