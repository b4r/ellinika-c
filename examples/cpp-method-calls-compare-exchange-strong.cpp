#include <atomic>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> n{40};
    ακ expected = 0;
    λογικ changed = n.συγ_αλ_ισχ(expected, 99);
    όσο (!n.συγ_αλ_ασθ(expected, expected + 2)) {}
    τυπ::έξ_κ << changed << ' ' << n.αν_ατ() << '\n';
}
