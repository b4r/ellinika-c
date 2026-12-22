#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 3, 3};
    αυτ result = τυπ::πρ_άκρα_εύρ(a);
    τυπ::έξ_κ << (result.max - a) << '\n';
}
