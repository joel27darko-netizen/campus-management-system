# Campus Management System.

A role-based school administration system built in modern C++17 with a SQLite persistence layer — designed and refactored from a single-file prototype into a modular, multi-file architecture using CMake.

This project demonstrates practical application of object-oriented design, the Repository pattern, RAII-based resource management, and secure database access patterns in C++.

## Overview

Campus Management System is a console application that lets a school manage students, teachers, and staff through a single tool: records, attendance, grading, financial reporting, and a full audit trail — all backed by a local SQLite database with zero external dependencies beyond the compiler and SQLite itself.

It supports three distinct user roles (**Admin**, **Teacher**, **Staff**), each with a different set of permissions enforced at the application layer.

## Key Features

- **Full CRUD** on Student, Teacher, and Staff records, each with auto-generated IDs derived from class/section or department
- **Role-based access control** — admins have full control; teachers can manage grades and view records; staff can manage attendance and view records, with unauthorized actions rejected at the menu layer
- **Search & filtering** — exact-ID lookup, partial name/field search, and a multi-criteria advanced search (class, section, fee range, subject, experience, department, salary range)
- **Attendance tracking** with per-member history
- **Grading & GPA calculation** on a standard 4.0 scale
- **Financial dashboard** — aggregate fee revenue, payroll totals, and net operating balance
- **CSV export** of all record types for reporting outside the app
- **Audit logging** — every login, add, update, delete, and grade change is timestamped and attributed to a user, queryable from within the app
- **Transactional writes** — multi-table operations (e.g. deleting a student also removes their attendance and grades) are wrapped in SQL transactions with automatic rollback on failure
- **Centralized input validation** — a dedicated validation layer guarantees every value from stdin is range-checked, type-checked, and sanitized before it reaches business logic

## Engineering Highlights

This project was intentionally engineered to reflect practices used in production C++ codebases, not just "make it work" code:

| Concern | Approach |
|---|---|
| **SQL injection** | Every SQL statement uses bound parameters via a custom `Stmt` RAII wrapper — no string concatenation touches user input, anywhere |
| **Resource safety** | Database connections, prepared statements, and transactions are all managed with RAII (`unique_ptr` with custom deleters, scope-guard style transaction objects) — no manual `finalize`/`close` calls to forget |
| **Data integrity** | Multi-table writes are wrapped in explicit transactions that roll back automatically on exception, preventing partial/orphaned data |
| **Separation of concerns** | A **Repository pattern** isolates all SQL per entity type; entity classes hold only data and validation logic; a menu layer handles all I/O — none of these layers reach into each other's responsibilities |
| **Error handling** | A custom exception hierarchy (`DatabaseException`) distinguishes infrastructure failures from application logic, with try/catch boundaries at the menu layer so no single bad operation can crash the session |
| **Input hardening** | A dedicated `InputValidator` namespace centralizes every validation rule (ranges, non-empty checks, date format, grade format) so validation logic isn't duplicated or inconsistent across call sites |

## Tech Stack

- **Language:** C++17
- **Database:** SQLite3 (via the official C API, wrapped in custom RAII types)
- **Build System:** CMake 3.15+
- **Standard Library:** `<optional>`, `<memory>`, `<unordered_map>`, `<regex>`, structured bindings

## Architecture

The codebase is organized into clear, single-responsibility layers:

```
include/
├── Exceptions.h            # Custom exception types
├── Utils.h                 # Shared lookup tables, string helpers, password hashing
├── InputValidator.h        # Centralized, reusable stdin validation
├── Entities.h              # Domain models: Student, Teacher, Staff
├── Stmt.h                  # RAII wrapper for prepared SQLite statements
├── Transaction.h           # RAII wrapper for atomic multi-table writes
├── Repositories.h          # Data access layer — one repository per table
├── CampusDatabaseEngine.h  # Application layer: in-memory indexing + orchestration
└── Menu.h                  # Presentation layer: console UI

src/
└── (implementation files mirroring the headers above)
```

**Data flow:** the menu layer collects and validates user input → passes clean data to `CampusDatabaseEngine` → which delegates persistence to the appropriate `Repository` → which executes parameterized SQL via `Stmt`. Entities never talk to the database directly, and repositories never talk to the console. This keeps each layer independently testable and easy to reason about.

## Getting Started

### Prerequisites

- CMake 3.15+
- A C++17 compiler (GCC 8+, Clang, or MSVC)
- SQLite3 development headers and library (`libsqlite3-dev` on Debian/Ubuntu, `sqlite-devel` on Fedora, or via Homebrew/vcpkg)

### Build & Run

```bash
# Linux / macOS
sudo apt install cmake g++ libsqlite3-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/campus_system
```

```powershell
# Windows (MSYS2 / MinGW)
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-sqlite3

cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
.\build\campus_system.exe
```

### Default Accounts

| Username | Password | Role |
|---|---|---|
| admin | admin123 | ADMIN |
| teacher | teach123 | TEACHER |
| staff | staff123 | STAFF |

*(Demo credentials only — see Security Notes below.)*

## Security Notes

This is a portfolio/learning project, so it's worth being transparent about what would need to change for production use:

- Passwords are hashed with DJB2 for simplicity and speed; a production system would use a proper adaptive hash (bcrypt/Argon2) with salting
- All SQL is parameterized, eliminating injection risk — this part *is* production-appropriate
- No network exposure — the app is local-only by design, so there's no auth-over-the-wire concern to address

## Possible Extensions

Ideas for taking this further:
- REST API layer on top of `CampusDatabaseEngine` to expose it as a web service
- Swap DJB2 for a proper password hashing library
- Add unit tests around the Repository layer using GoogleTest with an in-memory SQLite database
- Leap-year/day-per-month aware date validation

## License

No license file included — feel free to treat this as a portfolio reference; open an issue if you'd like a specific license added.
