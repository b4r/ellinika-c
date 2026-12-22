#include <new>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ τυπ::τύπ_χωρ_εξ& tag = τυπ::χωρ_εξ_μν;
    ακ* p = new (tag) ακ(42);
    αν (!p) επίστ 1;
    ακ n = *p;
    delete p;
    τυπ::έξ_κ << (n) << '\n';
}
