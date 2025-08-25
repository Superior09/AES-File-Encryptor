cmake_minimum_required(VERSION 3.10)
project(AESFileEncryptor)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenSSL REQUIRED)

include_directories(${OPENSSL_INCLUDE_DIR})

add_executable(aes_encryptor src/main.cpp)

target_link_libraries(aes_encryptor OpenSSL::Crypto)
