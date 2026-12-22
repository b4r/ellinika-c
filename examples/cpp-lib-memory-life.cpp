#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::καταν<ακ> alloc;
    αυτ p = alloc.allocate(1);
    αυτ q = τυπ::κατ_δι(τυπ::εξ_δι(p), 42);
    ακ x = *q;
    τυπ::κατσ_δι(q);
    alloc.deallocate(p, 1);
    τυπ::έξ_κ << x << '\n';
}
