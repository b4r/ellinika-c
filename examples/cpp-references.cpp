#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

κενό increment(ακ& value) {
    ++value;
}

ακ κύρια() {
    ακ count = 41;
    increment(count);
    έξ_κ << count << '\n';
}
