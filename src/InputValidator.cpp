#include "InputValidator.h"
#include "Utils.h"
#include <iostream>
#include <regex>
#include <algorithm>
#include <cctype>

using namespace std;

namespace InputValidator {

    string trim(const string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == string::npos) return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    string readNonEmptyLine(const string& prompt, bool allowBlank) {
        string line;
        while (true) {
            cout << prompt;
            getline(cin, line);
            line = trim(line);
            if (!line.empty() || allowBlank) return line;
            cout << "This field cannot be blank.\n";
        }
    }

    int readIntInRange(const string& prompt, int minVal, int maxVal) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= minVal && value <= maxVal) {
                clearInputBuffer();
                return value;
            }
            cout << "Invalid input. Enter a number between " << minVal << " and " << maxVal << ".\n";
            clearInputBuffer();
        }
    }

    int readIntMin(const string& prompt, int minVal) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= minVal) {
                clearInputBuffer();
                return value;
            }
            cout << "Invalid input. Enter a number >= " << minVal << ".\n";
            clearInputBuffer();
        }
    }

    int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                clearInputBuffer();
                return value;
            }
            cout << "Invalid input. Please enter a whole number.\n";
            clearInputBuffer();
        }
    }

    char readCharFromSet(const string& prompt, const string& accepted) {
        char c;
        while (true) {
            cout << prompt;
            if (cin >> c) {
                c = static_cast<char>(tolower(c));
                if (accepted.find(c) != string::npos) {
                    clearInputBuffer();
                    return c;
                }
            }
            cout << "Invalid choice. Accepted: " << accepted << "\n";
            clearInputBuffer();
        }
    }

    bool isValidDate(const string& date) {
        static const regex dateRegex(R"(^\d{4}-\d{2}-\d{2}$)");
        if (!regex_match(date, dateRegex)) return false;
        int month = stoi(date.substr(5, 2));
        int day   = stoi(date.substr(8, 2));
        return month >= 1 && month <= 12 && day >= 1 && day <= 31;
    }

    string readDate(const string& prompt) {
        string date;
        while (true) {
            cout << prompt;
            getline(cin, date);
            date = trim(date);
            if (isValidDate(date)) return date;
            cout << "Invalid date. Use the format YYYY-MM-DD (e.g. 2026-07-03).\n";
        }
    }

    string readAlphaName(const string& prompt, bool allowBlank) {
        string line;
        while (true) {
            line = readNonEmptyLine(prompt, allowBlank);
            if (line.empty() && allowBlank) return line;
            bool hasDigit = any_of(line.begin(), line.end(), [](unsigned char c) { return isdigit(c); });
            if (!hasDigit) return line;
            cout << "Names should not contain digits.\n";
        }
    }

    optional<string> normalizeGrade(const string& raw) {
        string g = toUpperCase(trim(raw));
        if (g == "A" || g == "B" || g == "C" || g == "D" || g == "F") return g;
        return nullopt;
    }
}
