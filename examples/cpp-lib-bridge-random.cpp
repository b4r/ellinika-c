#include <cstdlib>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::β_σπ_τυχ(42);
    ακ first = τυπ::β_τυχ();
    τυπ::β_σπ_τυχ(42);
    τυπ::έξ_κ << (first == τυπ::β_τυχ()) << '\n';
}
