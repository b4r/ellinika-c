#include <mutex>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::αμ_αποκ a, b;
    τυπ::σημ_άπαξ flag;
    ακ n = 0;
    { τυπ::κλ_εμβ both(a, b); n = 41; }
    τυπ::αποκλ_κλ hold(a);
    για (ακ i = 0; i < 2; ++i) τυπ::καλ_άπαξ(flag, [&]{ ++n; });
    hold.unlock();
    τυπ::έξ_κ << (n) << '\n';
}
