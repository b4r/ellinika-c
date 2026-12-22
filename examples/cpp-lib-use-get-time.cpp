#include <iomanip>
#include <sstream>
#include <ctime>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ανάλ_ημ t{};
    τυπ::κείμ_εισ in("09:42");
    αν (!(in >> τυπ::αν_ώρα(&t, "%H:%M"))) επίστ 1;
    τυπ::έξ_κ << τυπ::γρ_ώρα(&t, "%H.%M") << '\n';
}
