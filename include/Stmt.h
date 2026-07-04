#pragma once
#include <string>
#include <memory>
#include <sqlite3.h>
#include "Exceptions.h"

// ====================== Prepared Statement RAII Wrapper ======================
// Every piece of user-supplied data passed to SQLite goes through this class.
// No SQL string is ever built by concatenating user input - all values are bound
// as parameters ('?'), which makes SQL injection structurally impossible here.
// The underlying sqlite3_stmt* is owned by a unique_ptr with a custom deleter,
// so it is always finalized exactly once, even if an exception unwinds the stack.
class Stmt {
private:
    struct StmtDeleter { void operator()(sqlite3_stmt* s) const { sqlite3_finalize(s); } };
    std::unique_ptr<sqlite3_stmt, StmtDeleter> stmt;
    bool ok = false;

public:
    // Throws DatabaseException if the SQL fails to prepare, instead of silently
    // leaving the statement unusable - callers no longer need to remember to
    // check isOk() themselves before use.
    Stmt(sqlite3* db, const std::string& sql) {
        sqlite3_stmt* raw = nullptr;
        ok = (sqlite3_prepare_v2(db, sql.c_str(), -1, &raw, nullptr) == SQLITE_OK);
        stmt.reset(raw);
        if (!ok) {
            std::string msg = std::string("SQL prepare error: ") + sqlite3_errmsg(db) + " (" + sql + ")";
            throw DatabaseException(msg);
        }
    }

    Stmt(const Stmt&) = delete;
    Stmt& operator=(const Stmt&) = delete;

    bool isOk() const { return ok; }

    Stmt& bind(int idx, int val) { sqlite3_bind_int(stmt.get(), idx, val); return *this; }
    Stmt& bind(int idx, const std::string& val) { sqlite3_bind_text(stmt.get(), idx, val.c_str(), -1, SQLITE_TRANSIENT); return *this; }

    // Advances one row; true while a row is available (for SELECT)
    bool step() { return sqlite3_step(stmt.get()) == SQLITE_ROW; }

    // Runs a non-SELECT statement (INSERT/UPDATE/DELETE) to completion
    bool execute() { return sqlite3_step(stmt.get()) == SQLITE_DONE; }

    int    getInt(int col)  { return sqlite3_column_int(stmt.get(), col); }
    std::string getText(int col) {
        const unsigned char* t = sqlite3_column_text(stmt.get(), col);
        return t ? reinterpret_cast<const char*>(t) : "";
    }
};
