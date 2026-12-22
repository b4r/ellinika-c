#include <cstdio>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ buf[3]{};
    αν (τυπ::β_μορφ_κ(buf, "%d", 42) != 2) επίστ 1;
    τυπ::έξ_κ << buf << '\n';
}
