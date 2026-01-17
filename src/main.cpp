#include "../include/authen_db.h"
#include "../include/user_db.h"
#include <iostream>

int main() {
    std::cout << "=== Database test start ===\n";

    // Create / open databases
    authen_db auth_db;
    user_db usr_db;

    std::cout << "[+] Databases initialized\n";

    // Insert authorized universities
    std::cout << "[+] Inserting authorized universities\n";
    auth_db.authen_add("University of Test", "edu");
    auth_db.authen_add("INSAT", "ac.tn");
    auth_db.authen_add("Sorbonne", "fr");

    // Test emails
    const char* emails[] = {
        "alice@test.edu",        // valid
        "bob@insat.ac.tn",        // valid
        "charlie@sorbonne.fr",    // valid
        "eve@gmail.com",          // invalid (not authorized)
        "invalidemail",           // invalid format
        "no.domain@nodot",        // invalid format
        "talel.zighni@ac.tn"
    };

    std::cout << "\n=== Adding users ===\n";
    for (const auto& e : emails) {
        std::cout << "Trying to add user with email: " << e << '\n';
        usr_db.user_add("test_user",e ,auth_db.get_db());
    }

    std::cout << "\n=== Manual checks ===\n";
    std::cout << "Open sqlite3 and run:\n";
    std::cout << "  sqlite3 user.db\n";
    std::cout << "  SELECT * FROM User;\n";

    std::cout << "\n=== Database test end ===\n";
    return 0;
}

