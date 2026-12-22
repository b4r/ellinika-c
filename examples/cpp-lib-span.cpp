#include <array>
#include <iostream>
#include <iterator>
#include <span>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    αυτ values = τυπ::σε_πίν({10, 40, 30});
    τυπ::όψη_περ<ακ> view{values};
    αυτ tail = view.subspan(1);
    tail[0] += 2;
    τυπ::έξ_κ << τυπ::προσ_πλ(view) << ' ' << values[1] << '\n';
}
