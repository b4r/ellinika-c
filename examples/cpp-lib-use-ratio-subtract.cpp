#include <ratio>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    χρήση R = τυπ::διαφ_λόγ<τυπ::στατ_λόγ<3>, τυπ::στατ_λόγ<2>>;
    τυπ::έξ_κ << R::num << '/' << R::den << '\n';
}
