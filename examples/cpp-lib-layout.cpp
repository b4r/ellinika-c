#include <iostream>
#include <cstddef>
#include <ellinika-c/ελληνικά.hpp>

δομή στοίχ_ως(διπ) Block {
    τυπ::μον_απ bytes[μγθ(διπ)];
};
ένωση Value { ακ n; διπ d; };

ακ κύρια() {
    στ_βεβ(στοίχ_του(Block) >= στοίχ_του(διπ));
    Value v{42};
    Block b{};
    b.bytes[0] = τυπ::μον_απ{1};
    τυπ::έξ_κ << v.n << ' ' << τυπ::ακ_μον<ακ>(b.bytes[0]) << '\n';
}
