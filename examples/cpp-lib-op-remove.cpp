#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 2, 3};
    αυτ result = τυπ::βγ_τιμ(a, a + 4, 2);
    τυπ::έξ_κ << (result - a) << '\n';
}
