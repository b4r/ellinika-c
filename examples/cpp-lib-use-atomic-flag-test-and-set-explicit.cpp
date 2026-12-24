#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_ατ_σημ flag = ATOMIC_FLAG_INIT;
    λογικ a = τυπ::β_ατ_έλσ_ρ(&flag, τυπ::χαλαρ_μν);
    λογικ b = τυπ::β_ατ_έλσ_ρ(&flag, τυπ::χαλαρ_μν);
    τυπ::β_ατ_καθσ_ρ(&flag, τυπ::χαλαρ_μν);
    τυπ::έξ_κ << a << ' ' << b << '\n';
}
