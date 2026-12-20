#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ input("Καλή μέρα\n");
    τυπ::συμβ line;
    αν (!τυπ::διάβ_ροή(input, line)) επίστ 1;
    τυπ::κείμ_εξ result;
    result << τυπ::εισαγ_κ(line);
    τυπ::έξ_κ << result.str() << '\n';
}
