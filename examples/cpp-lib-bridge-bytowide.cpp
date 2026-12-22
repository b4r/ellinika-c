#include <cwchar>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ wc = τυπ::β_β_ευ('A');
    τυπ::έξ_κ << (wc != WEOF && τυπ::β_ευ_β(wc) == 'A') << '\n';
}
