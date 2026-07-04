# Campus Management System

## Layout

```
campus_system/
├── CMakeLists.txt
├── include/
│   ├── Exceptions.h          # DatabaseException
│   ├── Utils.h                # lookup tables, string/hash helpers
│   ├── InputValidator.h       # centralized stdin validation
│   ├── Entities.h             # SchoolMember, Employee, Student, Teacher, Staff
│   ├── Stmt.h                 # RAII prepared-statement wrapper (header-only)
│   ├── Transaction.h          # RAII transaction guard (header-only)
│   ├── Repositories.h         # one repository class per table
│   ├── CampusDatabaseEngine.h # in-memory index + orchestration layer
│   └── Menu.h                 # console menu controllers
└── src/
    ├── Utils.cpp
    ├── InputValidator.cpp
    ├── Entities.cpp
    ├── Repositories.cpp
    ├── CampusDatabaseEngine.cpp
    ├── Menu.cpp
    └── main.cpp
```

No functional behavior was changed from the original single-file version —
this is purely a structural split so each concern (validation, entities,
persistence, orchestration, UI) lives in its own compilation unit.

## Build

Requires CMake 3.15+, a C++17 compiler, and the SQLite3 development package
(e.g. `libsqlite3-dev` on Debian/Ubuntu, `sqlite-devel` on Fedora).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/campus_system
```

The app creates `campus.db` and the CSV exports in the working directory
you run it from, same as before.

## Default accounts

- admin / admin123
- teacher / teach123
- staff / staff123
