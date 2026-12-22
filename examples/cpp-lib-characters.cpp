#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    σταθ εχαρ wide[] = L"A";
    σταθ χαρ16 pair[] = u"\U0001F642";
    σταθ χαρ32 one[] = U"\U0001F642";
    τυπ::έξ_κ << μγθ wide / μγθ *wide - 1 << ' '
              << μγθ pair / μγθ *pair - 1 << ' '
              << μγθ one / μγθ *one - 1 << '\n';
}
