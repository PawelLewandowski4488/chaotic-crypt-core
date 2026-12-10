#ifndef HAAR_CIPHER_H
#define HAAR_CIPHER_H

#include <cstddef>
#include <cstdint>
#include <vector>
#include <array>
#include <cstdint>
#include <cstddef>

namespace haar_cipher
{
    using Bytes = std::vector<uint8_t>;

    struct Parameters
    {
        double x, y, z;
        double logistic, tent, sine;
    };

    struct SessionKey
    {
        Parameters maps;
        uint8_t initial_previous;
        size_t length;
    };

    struct Encrypted
    {
        Bytes ciphertext;
        SessionKey key;
    };

    Bytes forward_haar(const Bytes& input);
    Bytes inverse_haar(const Bytes& w);
    Encrypted encrypt(const Bytes& input, const Parameters& parameters);
    Bytes decrypt(const Bytes& ciphertext, const SessionKey& key);
}

std::array<double, 7> encrypt_3(
    uint8_t* pixels,
    size_t size,
    std::array<double, 6> parameters
);

void decrypt_3(
    uint8_t* pixels,
    size_t size,
    std::array<double, 7> key
);

#endif
