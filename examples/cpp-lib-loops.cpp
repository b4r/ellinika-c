#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ n = 0;
    όσο (n > 0) --n;
    κάνε { ++n; } όσο (n < 3);
    αν (n == 3) πήγ done;
    n = 0;
done:
    τυπ::έξ_κ << n << '\n';
}
