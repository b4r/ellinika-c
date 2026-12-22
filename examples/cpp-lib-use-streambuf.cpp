#include <streambuf>
#include <sstream>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ text("42");
    τυπ::εντ_ροής* p = text.rdbuf();
    τυπ::έξ_κ << (στατ_μετ<χαρ>(p->sgetc())) << '\n';
}
