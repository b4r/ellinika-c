#include <chrono>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    χρήση Point = τυπ::χρ_στιγ<τυπ::ρολ_συσ, τυπ::δευτ_χρ>;
    Point t{τυπ::δευτ_χρ{42}};
    αυτ n = t.από_αρχ_ρ();
    τυπ::έξ_κ << n.μετρ_κλ() << '\n';
}
