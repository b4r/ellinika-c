#include <chrono>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::ώλδ t{τυπ::δευτ_χρ{3661}};
    τυπ::έξ_κ << t.hours().count() << ' ' << t.minutes().count() << ' ' << t.seconds().count() << '\n';
}
