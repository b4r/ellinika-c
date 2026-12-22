#include <string_view>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    για (τυπ::όψη_συμβ v : {" 42  ", "   "}) {
        αυτ first = v.πρ_εκτ(" ");
        αν (first == τυπ::όψη_συμβ::npos) {
            τυπ::έξ_κ << "empty\n";
            συνέχ;
        }
        αυτ last = v.τελ_εκτ(" ");
        v.αφ_επίθ(v.πλήθ_δοχ() - last - 1);
        v.αφ_πρόθ(first);
        τυπ::έξ_κ << v << '\n';
    }
}
