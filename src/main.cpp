#include "CampusDatabaseEngine.h"
#include "Menu.h"
#include "Exceptions.h"
#include <iostream>

using namespace std;

// ====================== Entry Point ======================
int main() {
    try {
        CampusDatabaseEngine db;

        while (true) {
            while (!db.login()) {
                cout << "Please try again.\n";
            }
            while (homeScreen(db)) {}
        }
    } catch (const DatabaseException& e) {
        cerr << "\nFatal database error: " << e.what() << "\nThe application cannot continue.\n";
        return 1;
    } catch (const exception& e) {
        cerr << "\nFatal error: " << e.what() << "\nThe application cannot continue.\n";
        return 1;
    } catch (...) {
        cerr << "\nAn unknown fatal error occurred. The application cannot continue.\n";
        return 1;
    }

    return 0;
}
