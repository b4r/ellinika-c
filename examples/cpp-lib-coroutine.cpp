#include <iostream>
#include <coroutine>
#include <exception>
#include <ellinika-c/ελληνικά.hpp>

δομή Task {
    δομή promise_type {
        Task get_return_object() { επίστ {}; }
        τυπ::χωρ_αναστ initial_suspend() χωρ_εξ { επίστ {}; }
        τυπ::χωρ_αναστ final_suspend() χωρ_εξ { επίστ {}; }
        τυπ::χωρ_αναστ yield_value(ακ n) {
            τυπ::έξ_κ << n << '\n';
            επίστ {};
        }
        κενό return_void() {}
        κενό unhandled_exception() { τυπ::τερμ_εξ(); }
    };
};
Task produce() {
    συν_αναμ τυπ::χωρ_αναστ{};
    συν_απόδ 42;
    συν_επισ;
}
ακ κύρια() { produce(); }
