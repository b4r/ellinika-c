#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_ατ_σημ flag = ATOMIC_FLAG_INIT;
    λογικ a = τυπ::β_ατ_έλσ(&flag);
    λογικ b = τυπ::β_ατ_έλσ(&flag);
    τυπ::β_ατ_καθσ(&flag);
    τυπ::έξ_κ << a << ' ' << b << '\n';
}
