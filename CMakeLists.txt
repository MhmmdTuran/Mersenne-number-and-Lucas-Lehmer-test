cmake_minimum_required(VERSION 3.20)

project(PrimeDiscovery VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_path(GMP_INCLUDE_DIR NAMES gmpxx.h REQUIRED)
find_library(GMPXX_LIBRARY NAMES gmpxx REQUIRED)
find_library(GMP_LIBRARY NAMES gmp REQUIRED)

add_library(primediscovery
    src/big_int_engine.cpp
    src/mersenne_primality.cpp
)
target_include_directories(primediscovery PUBLIC include "${GMP_INCLUDE_DIR}")
target_link_libraries(primediscovery PUBLIC "${GMPXX_LIBRARY}" "${GMP_LIBRARY}")

add_executable(prime_discovery src/main.cpp)
target_link_libraries(prime_discovery PRIVATE primediscovery)

if(MSVC)
    target_compile_options(primediscovery PRIVATE /W4 /permissive-)
    target_compile_options(prime_discovery PRIVATE /W4 /permissive-)
else()
    target_compile_options(primediscovery PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(prime_discovery PRIVATE -Wall -Wextra -Wpedantic)
endif()
