cmake_minimum_required(VERSION 3.16)
project(image_crypt)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(crypto_test
        tests/main.cpp
        src/haar_cipher.cpp
        src/sha256.cpp
        src/analysis.cpp
)

target_include_directories(crypto_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/third_parties
)