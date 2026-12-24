#include <chrono>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    αυτ d = τυπ::ημ_έτος{2000} / 2 / 29;
    αυτ y = d.έτ_ημ();
    αυτ bad = τυπ::ημ_έτος{1900} / d.μήν_ημερ() / d.ημέρ_ημ();
    τυπ::έξ_κ << y.δίσ_έτ() << ' ' << d.εγκ_ημ() << ' ' << bad.εγκ_ημ() << '\n';
}
