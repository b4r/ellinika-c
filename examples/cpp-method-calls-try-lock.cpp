#include <mutex>
#include <chrono>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::χρ_αποκ m;
    αν (!m.δοκ_κλ() && !m.δοκ_κλ_γ(τυπ::χιλ_δευτ{1})
        && !m.δοκ_κλ_μ(τυπ::ρολ_μον::now()))
        m.κλείδ_αντ();
    ακ result = 42;
    m.ξεκλ_αντ();
    τυπ::έξ_κ << result << '\n';
}
