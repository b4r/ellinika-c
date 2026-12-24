#include <future>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::υπόσχ<ακ> source;
    τυπ::κοιν_μελ<ακ> first = source.get_future().share();
    αυτ second = first;
    source.set_value(21);
    τυπ::έξ_κ << first.get() + second.get() << '\n';
}
