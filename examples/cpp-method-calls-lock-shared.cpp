#include <shared_mutex>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::κοιν_κλ m;
    ακ value = 42;
    αν (!m.δοκ_κλ_αν()) m.κλ_αν();
    ακ result = value;
    m.ξεκ_αν();
    τυπ::έξ_κ << result << '\n';
}
