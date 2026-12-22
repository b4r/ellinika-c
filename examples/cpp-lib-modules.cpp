#ifdef BUILD_INTERFACE
module;
#endif
#include <iostream>
#include <ellinika-c/ellinika.hpp>

#ifdef BUILD_INTERFACE
export module answer;
εξ_ον
#endif
ακ value() { επίστ 42; }

#ifndef BUILD_INTERFACE
ακ κύρια() { τυπ::έξ_κ << value() << '\n'; }
#endif
