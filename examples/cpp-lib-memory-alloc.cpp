#include <memory>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::καταν<ακ> alloc;
    χρήση Traits = τυπ::ιδ_καταν<τύπ_εκφ(alloc)>;
    ακ* p = Traits::allocate(alloc, 1);
    Traits::construct(alloc, p, 42);
    αυτ q = τυπ::ιδ_δείκτη<ακ*>::pointer_to(*p);
    ακ x = *τυπ::πραγ_δι(*q);
    Traits::destroy(alloc, p);
    Traits::deallocate(alloc, p, 1);
    τυπ::έξ_κ << x << '\n';
}
