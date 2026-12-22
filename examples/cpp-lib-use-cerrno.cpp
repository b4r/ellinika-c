#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    errno = 0;
    (κενό)std::strtod("1e999999999", nullptr);
    σταθ λογικ range_error = errno == ERANGE;
    τυπ::έξ_κ << (range_error) << '\n';
}
