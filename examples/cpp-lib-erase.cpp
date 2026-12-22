#include <iostream>
#include <vector>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διάν<ακ> values{0, -1, 42, 0};
    αυτ zeros = τυπ::διαγρ_τιμ(values, 0);
    αυτ negatives = τυπ::διαγρ_αν(values, [](ακ n) { επίστ n < 0; });
    τυπ::έξ_κ << zeros << ' ' << negatives << ' ' << values.front() << '\n';
}
