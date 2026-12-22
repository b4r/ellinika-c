#include <type_traits>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

πρότ<κλ T> χρήση Identity = T;
πρότ<κλ A, κλ B>
ένν custom = απαιτ {
    ον_τύπ τυπ::β_κοιν_αν<A, B, Identity, Identity>::type;
};

ακ κύρια() {
    τυπ::έξ_κ << (custom<ακ, διπ>) << '\n';
}
