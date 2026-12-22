#include <version>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

#if defined(__cpp_lib_span) && __cpp_lib_span >= 202002L
σταθ ακ available = 1;
#else
σταθ ακ available = 0;
#endif

ακ κύρια() {
    τυπ::έξ_κ << (available) << '\n';
}
