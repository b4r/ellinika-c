#include <sstream>
#include <string>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::κείμ_εισ s("42");
    τυπ::κείμ_εξ out;
    χαρ buf[4]{};
    s.αν_μπλ(buf, 4);
    αν (s.βλάβ_ρ() || !s.απ_ροής() || !s.τέλ_εισρ()) επίστ 1;
    out.γρ_μπλ(buf, s.πλ_ανρ());
    out.εκκ_ροή();
    τυπ::έξ_κ << out.κείμ_ρ() << '\n';
}
