#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ input("ένα δύο ένα");
    τυπ::χάρτης<τυπ::συμβ, ακ> counts;
    τυπ::συμβ word;
    όσο (input >> word) {
        ++counts[word];
    }
    τυπ::έξ_κ << counts["ένα"] << '\n';
}
