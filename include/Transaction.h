#pragma once
#include <sqlite3.h>

// ====================== Transaction RAII Guard ======================
// Groups several writes into one atomic unit. If commit() is never called
// (e.g. an early return or exception happens first), the destructor rolls
// the transaction back automatically, so partial multi-table writes never
// linger in the database.
class Transaction {
private:
    sqlite3* db;
    bool active;

public:
    explicit Transaction(sqlite3* d) : db(d), active(true) {
        sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);
    }

    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

    ~Transaction() { if (active) rollback(); }

    void commit() {
        if (!active) return;
        sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);
        active = false;
    }

    void rollback() {
        if (!active) return;
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        active = false;
    }
};
