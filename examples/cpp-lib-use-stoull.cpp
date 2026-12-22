#include <string>
#include <cstddef>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::τύπ_μεγ_κ pos = 0;
    σταθ τυπ::συμβ input = "2A!";
    αυτ number = τυπ::κείμ_απμακ(input, &pos, 16);
    τυπ::έξ_κ << number << ' ' << input.substr(pos) << '\n';
}
