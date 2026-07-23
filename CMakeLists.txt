# ─── Project metadata ─────────────────────────────────────────────────────────
cmake_minimum_required(VERSION 3.16)

project(
    PolynomialCalc
    VERSION      1.0.0
    DESCRIPTION  "Polynomial Calculator and Calculus Toolkit"
    LANGUAGES    CXX
)

# ─── C++ standard enforcement ─────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD          17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)   # Disable GNU extensions for portability

# ─── Default build type (Release when none specified) ─────────────────────────
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        "Debug" "Release" "RelWithDebInfo" "MinSizeRel")
endif()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# ─── Compiler warning flags ───────────────────────────────────────────────────
# Applied only to this project's targets, not to dependencies.
if(MSVC)
    set(PROJECT_WARNINGS /W4 /WX /permissive-)
else()
    set(PROJECT_WARNINGS
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wcast-align
        -Wunused
        -Woverloaded-virtual
        -Wconversion
        -Wsign-conversion
        -Wdouble-promotion
        -Wformat=2
        -Werror          # Treat all warnings as errors
    )
endif()

# ─── Library target — Polynomial ──────────────────────────────────────────────
add_library(PolynomialLib STATIC
    src/Polynomial.cpp
)

target_include_directories(PolynomialLib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_options(PolynomialLib PRIVATE ${PROJECT_WARNINGS})

# ─── Executable target ────────────────────────────────────────────────────────
add_executable(PolynomialCalc
    src/main.cpp
    src/CLI.cpp
)

target_link_libraries(PolynomialCalc
    PRIVATE PolynomialLib
)

target_compile_options(PolynomialCalc PRIVATE ${PROJECT_WARNINGS})

# ─── Install rules (optional, for packaging) ─────────────────────────────────
install(TARGETS PolynomialCalc DESTINATION bin)
install(TARGETS PolynomialLib  DESTINATION lib)
install(DIRECTORY include/     DESTINATION include)

# ─── Test target ──────────────────────────────────────────────────────────────
add_executable(run_tests tests/test_main.cpp)
target_link_libraries(run_tests PRIVATE PolynomialLib)
target_compile_options(run_tests PRIVATE ${PROJECT_WARNINGS})

# ─── Print summary ────────────────────────────────────────────────────────────
message(STATUS "")
message(STATUS "  Project   : ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "  C++ std   : C++${CMAKE_CXX_STANDARD}")
message(STATUS "  Build dir : ${CMAKE_BINARY_DIR}")
message(STATUS "")
