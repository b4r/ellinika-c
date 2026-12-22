#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ* owner = νέο ακ{41};
    σταθ ακ* view = owner;
    ++*μετ_σταθ<ακ*>(view);
    αυτ bytes = μετ_ερμ<απρ χαρ*>(owner);
    ακ result = *μετ_ερμ<ακ*>(bytes);
    διαγρ owner;
    τυπ::έξ_κ << result << '\n';
}
