#include <stop_token>
#include <iostream>
#include <ellinika-c/ellinika_members.hpp>

ακ κύρια() {
    τυπ::πηγ_διακ source;
    αυτ token = source.πάρε_δδ();
    λογικ possible = token.δυν_δκ();
    λογικ first = source.ζήτ_δκ();
    λογικ again = source.ζήτ_δκ();
    τυπ::έξ_κ << possible << ' ' << first << ' ' << again << ' ' << token.αίτ_δκ() << '\n';
}
