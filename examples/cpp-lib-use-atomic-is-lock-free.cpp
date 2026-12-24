#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> n{42};
    τυπ::έξ_κ << (τυπ::β_ατ_άκλ(&n) == n.is_lock_free()) << '\n';
}
