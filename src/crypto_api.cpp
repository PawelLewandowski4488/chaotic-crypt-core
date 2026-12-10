
#include "crypto_api.h"
#include "crypto.h"
#include "analysis.h"

#include <array>
#include <algorithm>
#include <new>

namespace
{
bool valid_image(uint8_t* pixels, size_t size, uint32_t width, uint32_t height, CryptoPixelFormat format)
{
    if(pixels == nullptr || width == 0 || height == 0)
        return false;

    if(format != CRYPTO_RGB && format != CRYPTO_RGBA)
        return false;

    size_t channels = static_cast<size_t>(format);

    if(static_cast<size_t>(width) > SIZE_MAX / channels)
        return false;

    size_t rowSize = static_cast<size_t>(width) * channels;

    if(static_cast<size_t>(height) > SIZE_MAX / rowSize)
        return false;

    return size == rowSize * static_cast<size_t>(height);
}
}

CryptoStatus crypto_encrypt_1(uint8_t* pixels, size_t size, uint32_t width, uint32_t height, CryptoPixelFormat format, double* key)
{
    if(key == nullptr || !valid_image(pixels, size, width, height, format))
        return CRYPTO_INVALID_ARGUMENT;

    try
    {
        std::array<double, 10> result = encrypt_1(pixels, size, width, height, static_cast<PixelFormat>(format));

        std::copy(result.begin(), result.end(), key);

        return CRYPTO_SUCCESS;
    }
    catch(const std::bad_alloc&)
    {
        return CRYPTO_OUT_OF_MEMORY;
    }
    catch(...)
    {
        return CRYPTO_INTERNAL_ERROR;
    }
}

CryptoStatus crypto_decrypt_1(uint8_t* pixels, size_t size, uint32_t width, uint32_t height, CryptoPixelFormat format, const double* key)
{
    if(key == nullptr || !valid_image(pixels, size, width, height, format))
        return CRYPTO_INVALID_ARGUMENT;

    try
    {
        std::array<double, 10> inputKey;

        std::copy(key, key + 10, inputKey.begin());

        decrypt_1(pixels, size, width, height, static_cast<PixelFormat>(format), inputKey);

        return CRYPTO_SUCCESS;
    }
    catch(const std::bad_alloc&)
    {
        return CRYPTO_OUT_OF_MEMORY;
    }
    catch(...)
    {
        return CRYPTO_INTERNAL_ERROR;
    }
}

CryptoStatus crypto_encrypt_2(uint8_t* pixels, size_t size, double* key)
{
    if(key == nullptr || size == 0)
        return CRYPTO_INVALID_ARGUMENT;

    try
    {
        std::array<double, 10> result = encrypt_2(pixels, size);

        std::copy(result.begin(), result.end(), key);

        return CRYPTO_SUCCESS;
    }
    catch(const std::bad_alloc&)
    {
        return CRYPTO_OUT_OF_MEMORY;
    }
    catch(...)
    {
        return CRYPTO_INTERNAL_ERROR;
    }
}

CryptoStatus crypto_decrypt_2(uint8_t* pixels, size_t size, const double* key)
{
    if(key == nullptr || size == 0)
        return CRYPTO_INVALID_ARGUMENT;
    try
    {
        std::array<double, 10> inputKey;

        std::copy(key, key + 10, inputKey.begin());

        decrypt_2(pixels, size, inputKey);

        return CRYPTO_SUCCESS;
    }
    catch(const std::bad_alloc&)
    {
        return CRYPTO_OUT_OF_MEMORY;
    }
    catch(...)
    {
        return CRYPTO_INTERNAL_ERROR;
    }
}

CryptoStatus crypto_encrypt_3(uint8_t* pixels, size_t size, double* key)
{
    if(key == nullptr || size == 0)
        return CRYPTO_INVALID_ARGUMENT;

    try
    {
        std::array<double, 7> result = encrypt_3(pixels, size);

        std::copy(result.begin(), result.end(), key);

        return CRYPTO_SUCCESS;
    }
    catch(const std::bad_alloc&)
    {
        return CRYPTO_OUT_OF_MEMORY;
    }
    catch(...)
    {
        return CRYPTO_INTERNAL_ERROR;
    }
}

CryptoStatus crypto_decrypt_3(uint8_t* pixels, size_t size, const double* key)
{
    if(key == nullptr || size == 0)
        return CRYPTO_INVALID_ARGUMENT;
    try
    {
        std::array<double, 7> inputKey;

        std::copy(key, key + 7, inputKey.begin());

        decrypt_3(pixels, size, inputKey);

        return CRYPTO_SUCCESS;
    }
    catch(const std::bad_alloc&)
    {
        return CRYPTO_OUT_OF_MEMORY;
    }
    catch(...)
    {
        return CRYPTO_INTERNAL_ERROR;
    }
}

CryptoStatus crypto_analyze(const uint8_t* pixels, size_t size, uint32_t width, uint32_t height, CryptoPixelFormat format, ImageAnalysis* result)
{
    if(result == nullptr || !valid_image(const_cast<uint8_t*>(pixels), size, width, height, format))
        return CRYPTO_INVALID_ARGUMENT;

    try
    {
        *result = analyze_image(pixels, size, width, height, static_cast<PixelFormat>(format));
        return CRYPTO_SUCCESS;
    }
    catch(const std::bad_alloc&)
    {
        return CRYPTO_OUT_OF_MEMORY;
    }
    catch(...)
    {
        return CRYPTO_INTERNAL_ERROR;
    }
}
