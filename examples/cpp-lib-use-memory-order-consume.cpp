#include <atomic>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ατομ_τιμ<ακ> n{42};
    ακ value = n.load(τυπ::εξαρ_μν);
    τυπ::έξ_κ << τυπ::δι_εξαρ(value) << '\n';
}
