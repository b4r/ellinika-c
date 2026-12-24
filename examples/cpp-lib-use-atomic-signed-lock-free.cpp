#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατμ_πρ_χωρκ a{40};
    τυπ::ατμ_απ_χωρκ b{2};
    στ_βεβ(τύπ_εκφ(a)::is_always_lock_free && τύπ_εκφ(b)::is_always_lock_free);
    τυπ::έξ_κ << a.load() + b.load() << '\n';
}
