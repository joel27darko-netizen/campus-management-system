#pragma once
#include <string>
#include <optional>

// ====================== Input Validation Layer ======================
// Centralizes every "read a value from stdin and make sure it's sane" concern
// that used to be scattered as ad-hoc while-loops throughout the entity and
// engine classes. Nothing here changes what is ultimately accepted by those
// call sites (same ranges, same required fields) - it just guarantees the
// checks are applied consistently, that cin never ends up "stuck" in a fail
// state after bad input, and that stray whitespace can't masquerade as a
// valid or empty answer.
namespace InputValidator {

    // Removes leading/trailing whitespace. Pure string utility, no I/O.
    std::string trim(const std::string& s);

    // Reads a line and keeps prompting until it's non-empty (after trimming),
    // unless the field is explicitly allowed to be blank.
    std::string readNonEmptyLine(const std::string& prompt, bool allowBlank = false);

    // Reads an integer within [minVal, maxVal] inclusive, re-prompting on
    // non-numeric input or out-of-range values. Leaves the input buffer clean
    // for a following getline().
    int readIntInRange(const std::string& prompt, int minVal, int maxVal);

    // Reads an integer with only a lower bound (e.g. amounts, IDs, limits
    // that can legitimately be "as large as you like").
    int readIntMin(const std::string& prompt, int minVal);

    // Reads an integer with no bound at all, used for "-1 means skip" style
    // fields and free-form filters. Only guarantees it parses as an integer.
    int readInt(const std::string& prompt);

    // Reads a single character and lower-cases it, re-prompting until it
    // appears in the given set of accepted characters.
    char readCharFromSet(const std::string& prompt, const std::string& accepted);

    // Validates a date string against a plain YYYY-MM-DD shape and sane
    // calendar bounds (month 1-12, day 1-31). This is intentionally simple -
    // it does not check days-per-month/leap-year edge cases - but it stops
    // free-text or malformed dates from ever reaching the Attendance table.
    bool isValidDate(const std::string& date);

    // Reads a date via getline (so it composes with surrounding getline-based
    // forms) and re-prompts until isValidDate() accepts it.
    std::string readDate(const std::string& prompt);

    // Reads a name-like field (father/mother/username, etc.) that should not
    // contain digits, since letting numbers slip into a "name" field is a
    // common source of confusing downstream data.
    std::string readAlphaName(const std::string& prompt, bool allowBlank = false);

    // Validates a grade letter against the fixed A/B/C/D/F scale used by
    // GradeRepository. Case-insensitive on input, always returns uppercase.
    std::optional<std::string> normalizeGrade(const std::string& raw);
}
