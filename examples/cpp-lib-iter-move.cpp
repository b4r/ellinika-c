#include <iterator>
#include <memory>
#include <vector>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση Owner = τυπ::μον_δείκ<ακ>;
    Owner a[]{τυπ::φτ_μον<ακ>(42)};
    τυπ::επ_μετκ<Owner*> start = τυπ::φτ_επ_μετ(a);
    τυπ::διάν<Owner> v(start, τυπ::φτ_επ_μετ(a + 1));
    τυπ::έξ_κ << (a[0] ? 0 : *v[0]) << '\n';
}
