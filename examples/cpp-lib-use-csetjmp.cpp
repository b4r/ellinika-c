#include <csetjmp>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::χώρ_αλμ env;
    αν (setjmp(env) == 0) τυπ::άλμ_επ(env, 1);
    τυπ::έξ_κ << (42) << '\n';
}
