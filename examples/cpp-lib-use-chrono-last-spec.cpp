#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::τ_τελ_ημ end = τυπ::τελ_ημ;
    τυπ::τελ_ημ_μ feb = τυπ::φεβ / end;
    για (ακ n : {2024, 2025}) {
        τυπ::τελ_ημ_με date = τυπ::ημ_έτος{n} / feb;
        τυπ::έξ_κ << στατ_μετ<απρ>(date.day()) << '\n';
    }
}
