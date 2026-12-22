#include <algorithm>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ a[]{1, 2, 2, 3};
    αυτ result = τυπ::πρ_βγ_τιμ(a, 2);
    τυπ::έξ_κ << (result.begin() - a) << '\n';
}
