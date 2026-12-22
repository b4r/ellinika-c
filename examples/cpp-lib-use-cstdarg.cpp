#include <cstdarg>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ sum(ακ count, ...) {
    τυπ::κατ_μετ_ορ args;
    va_start(args, count);
    ακ total = 0;
    για (ακ i = 0; i < count; ++i) total += va_arg(args, ακ);
    va_end(args);
    επίστ total;
}

ακ κύρια() {
    τυπ::έξ_κ << (sum(2, 40, 2)) << '\n';
}
