#include <iostream>
#include <ellinika-c/ελληνικά.hpp>

ακ κύρια() {
    ακ value;
    αν (!(τυπ::ευρ_είσ >> value)) {
        τυπ::ευρ_σφ << L"Invalid input\n";
        επίστ 1;
    }
    τυπ::ευρ_κατ << L"Read OK\n";
    τυπ::ευρ_έξ << value << L"\n";
}
