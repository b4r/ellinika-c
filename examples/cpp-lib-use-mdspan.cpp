#include <mdspan>
#include <cstddef>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ cells[]{1, 2, 3, 42};
    χρήση Shape = τυπ::διαστ_όψ<τυπ::τύπ_μεγ_κ, 2, 2>;
    τυπ::πολ_όψ<ακ, Shape, τυπ::διάτ_γρ> m(cells);
    τυπ::έξ_κ << (m[1, 1]) << '\n';
}
