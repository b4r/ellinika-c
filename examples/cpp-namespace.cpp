#include <iostream>
#include <iterator>
#include <numeric>
#include <vector>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διάνυσμα<ακ> values{10, 12, 20};
    ακ sum = τυπ::συσσώρευσε(τυπ::αρχή_εύρους(values),
                             τυπ::τέλος_εύρους(values), 0);
    τυπ::ροή_εξόδου << sum << '\n';
}
