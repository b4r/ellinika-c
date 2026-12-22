#include <cstdio>
#include <cstddef>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χαρ buf[8];
    ακ n = τυπ::τυπ_εγ_ορ(buf, μγθ buf, "%d", 42);
    αν (n < 0 || στατ_μετ<τυπ::τύπ_μεγ_κ>(n) >= μγθ buf) επίστ 1;
    ακ value = 0;
    αν (τυπ::τυπ_αν_κειμ(buf, "%d", &value) != 1) επίστ 1;
    τυπ::έξ_κ << (value) << '\n';
}
