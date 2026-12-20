#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    τυπ::διάν<ακ> input{1, 2, 3, 4};
    τυπ::διάν<ακ> values, result;
    τυπ::αντ_εύρ(input.begin(), input.end(), τυπ::εισ_τέλ(values));
    τυπ::αντ_αν(values.begin(), values.end(),
                 τυπ::εισ_τέλ(result),
                 [](ακ n) { επίστ n % 2 == 0; });
    αυτ a = result.begin();
    αυτ b = result.end();
    τυπ::μετασχ_εύρ(a, b, a, [](ακ n) { επίστ n * n; });
    τυπ::αντστρ_εύρ(a, b);
    για (ακ n : result) τυπ::έξ_κ << n << (n == 4 ? '\n' : ' ');
}
