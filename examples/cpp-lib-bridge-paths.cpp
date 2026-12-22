#include <cstdio>
#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Status = τύπ_εκφ(τυπ::β_μετ_αρχ("old", "new"));
    χρήση Name = τύπ_εκφ(τυπ::β_προσ_όν(κεν_δ));
    τυπ::έξ_κ << (τυπ::ίδ_τύπ<Status, ακ> && τυπ::ίδ_τύπ<Name, χαρ*>) << '\n';
}
