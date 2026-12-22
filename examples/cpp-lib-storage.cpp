#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

χωρ_ον demo {
    εξωτ ακ start;
    ακ start = 40;
    τοπ_νημ ακ current = 0;
    ενσωμ κενό step() {
        στατ ακ increment = 1;
        current += increment;
    }
}
ακ κύρια() {
    demo::step();
    demo::step();
    ευμετ ακ snapshot = demo::start + demo::current;
    τυπ::έξ_κ << snapshot << '\n';
}
