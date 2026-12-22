#include <utility>
#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ n = 42;
    αυτ&& ref = τυπ::προωθ_ως<σταθ ακ&>(n);
    στ_βεβ(τυπ::ίδ_τύπ<τύπ_εκφ(ref), σταθ ακ&>);
    τυπ::έξ_κ << ref << '\n';
}
