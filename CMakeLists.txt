cmake_minimum_required(VERSION 3.15)
project(CampusManagementSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# ---- Dependencies ----
find_package(SQLite3 REQUIRED)

# ---- Sources ----
set(SOURCES
    src/main.cpp
    src/Utils.cpp
    src/InputValidator.cpp
    src/Entities.cpp
    src/Repositories.cpp
    src/CampusDatabaseEngine.cpp
    src/Menu.cpp
)

add_executable(campus_system ${SOURCES})

target_include_directories(campus_system PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${SQLite3_INCLUDE_DIRS}
)

target_link_libraries(campus_system PRIVATE SQLite::SQLite3)

if(MSVC)
    target_compile_options(campus_system PRIVATE /W4)
else()
    target_compile_options(campus_system PRIVATE -Wall -Wextra)
endif()

# ---- Install (optional) ----
install(TARGETS campus_system RUNTIME DESTINATION bin)
