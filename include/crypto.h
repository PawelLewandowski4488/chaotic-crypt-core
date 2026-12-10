#ifndef CRYPTO_H
#define CRYPTO_H

#include <array>
#include <cstddef>
#include <cstdint>

enum class PixelFormat : uint8_t {
    RGB = 3,
    RGBA = 4
};

std::array<double, 10> encrypt_1(uint8_t* pixels, size_t size, uint32_t width, uint32_t height, PixelFormat format);
void decrypt_1(uint8_t* pixels, size_t size, uint32_t width, uint32_t height, PixelFormat format, std::array<double, 10> key);

std::array<double, 10> encrypt_2(uint8_t* pixels, size_t size);
void decrypt_2(uint8_t* pixels, size_t size, std::array<double, 10> key);

std::array<double, 7> encrypt_3(uint8_t* pixels, size_t size);
void decrypt_3(uint8_t* pixels, size_t size, std::array<double, 7> key);

#endif