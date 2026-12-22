#include <bit>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ result = τυπ::διάτ_οκτ::native;
    αυτ wire = τυπ::διάτ_οκτ::big;
    λογικ same = result == wire;
    λογικ different = result != wire;
    τυπ::έξ_κ << (same != different) << '\n';
}
