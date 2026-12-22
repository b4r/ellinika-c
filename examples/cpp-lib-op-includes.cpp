#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 3};
    ακ b[]{2, 2};
    αυτ result = τυπ::περ_υποσ(a, a + 3, b, b + 2);
    τυπ::έξ_κ << (result) << '\n';
}
