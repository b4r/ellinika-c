#include <cstdio>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ* f = τυπ::β_άν_αρχ(__FILE__, "r");
    αν (!f) επίστ 1;
    f = τυπ::β_ξαν_άν(__FILE__, "r", f);
    αν (!f) επίστ 1;
    τυπ::έξ_κ << (τυπ::β_κλ_αρχ(f) == 0) << '\n';
}
