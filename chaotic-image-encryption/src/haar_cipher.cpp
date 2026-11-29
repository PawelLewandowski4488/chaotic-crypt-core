#include "haar_cipher.h"
#include "sha256.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>


namespace haar_cipher
{
namespace
{
constexpr double PI = 3.14159265358979323846;

void check_parameters(const Parameters& p)
{
    if (!(p.x > 0 && p.x < 1 && p.y > 0 && p.y < 1 && p.z > 0 && p.z < 1 && p.logistic > 3.57 && p.logistic < 4 && p.tent > 0.5 && p.tent < 1 && p.sine > 0.87 && p.sine < 1))
    {
        throw std::invalid_argument("Invalid parameters");
    }
}

double bytes_to_unit_double(const uint8_t* H, size_t start)
{
    uint64_t num = 0;

    for (int i = 0; i < 8; i++)
    {
        num = (num << 8) | H[start + i];
    }

    return static_cast<double>(num % 1000000000000000ULL) / 1e15;
}

struct ChaosGenerator
{
    double x, y, z;
    double logistic, tent, sine;

    ChaosGenerator(const Parameters& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        logistic = p.logistic;
        tent = p.tent;
        sine = p.sine;

        for (int i = 0; i < 100; i++)
        {
            next_sum();
        }

        double x1 = x;
        double x2 = y;
        double x3 = z;

        x = (x2 + x3) / 2.0;
        y = (x1 + x3) / 2.0;
        z = (x1 + x2) / 2.0;
    }

    double next_sum()
    {
        x = logistic * x * (1 - x);
        y = 2 * tent * std::min(y, 1 - y);
        z = sine * std::sin(PI * z);

        return x + y + z;
    }

    uint64_t next_int()
    {
        return static_cast<uint64_t>(std::floor(next_sum() * 1e10));
    }
};
}

Bytes forward_haar(const Bytes& input)
{
    size_t n = input.size();
    size_t m = n / 2;

    Bytes out(n);

    for (size_t i = 0; i < m; i++)
    {
        int e = input[2 * i];
        int o = input[2 * i + 1];

        uint8_t d = static_cast<uint8_t>(o - e);
        uint8_t s = static_cast<uint8_t>(e + d / 2);

        out[i] = s;
        out[m + i] = d;
    }

    if (n % 2 != 0)
    {
        out[n - 1] = input[n - 1];
    }

    return out;
}

Bytes inverse_haar(const Bytes& w)
{
    size_t n = w.size();
    size_t m = n / 2;

    Bytes out(n);

    for (size_t i = 0; i < m; i++)
    {
        int s = w[i];
        int d = w[m + i];

        int e = s - d / 2;
        int o = e + d;

        out[2 * i] = static_cast<uint8_t>(e);
        out[2 * i + 1] = static_cast<uint8_t>(o);
    }

    if (n % 2 != 0)
    {
        out[n - 1] = w[n - 1];
    }

    return out;
}

Encrypted encrypt(const Bytes& input, const Parameters& parameters)
{
    size_t size = input.size();

    if (size == 0)
    {
        throw std::invalid_argument("Invalid input");
    }

    check_parameters(parameters);

    uint8_t H[32];
    sha256(input.data(), size, H);

    SessionKey key;
    key.maps = parameters;
    key.length = size;
    key.initial_previous = H[0];

    double h1 = bytes_to_unit_double(H, 0);
    double h2 = bytes_to_unit_double(H, 8);
    double h3 = bytes_to_unit_double(H, 16);

    key.maps.x = std::fmod(parameters.x + h1, 1);
    key.maps.y = std::fmod(parameters.y + h2, 1);
    key.maps.z = std::fmod(parameters.z + h3, 1);

    if (key.maps.x == 0)
    {
        key.maps.x = 0.000001;
    }
    if (key.maps.y == 0)
    {
        key.maps.y = 0.000002;
    }
    if (key.maps.z == 0)
    {
        key.maps.z = 0.000003;
    }

    ChaosGenerator gen(key.maps);
    size_t r = gen.next_int() % size;

    Bytes w = forward_haar(input);
    std::rotate(w.begin(), w.begin() + r, w.end());

    Bytes ciphertext(size);
    uint8_t prev = key.initial_previous;

    for (size_t i = 0; i < size; i++)
    {
        uint8_t mask = gen.next_int() % 256;

        ciphertext[i] = w[i] ^ mask ^ prev;
        prev = ciphertext[i];
    }

    return Encrypted{std::move(ciphertext), key};
}

Bytes decrypt(const Bytes& ciphertext, const SessionKey& key)
{
    size_t size = ciphertext.size();

    if (size == 0 || size != key.length)
    {
        throw std::invalid_argument("Invalid input");
    }

    check_parameters(key.maps);

    ChaosGenerator gen(key.maps);
    size_t r = gen.next_int() % size;

    Bytes w(size);
    uint8_t prev = key.initial_previous;

    for (size_t i = 0; i < size; i++)
    {
        uint8_t mask = gen.next_int() % 256;

        w[i] = ciphertext[i] ^ mask ^ prev;
        prev = ciphertext[i];
    }

    std::rotate(w.rbegin(), w.rbegin() + r, w.rend());

    return inverse_haar(w);
}
}

std::array<double, 7> encrypt_3(uint8_t* pixels, size_t size, std::array<double, 6> parameters)
{
    if (pixels == nullptr || size == 0)
    {
        throw std::invalid_argument("Invalid image");
    }

    haar_cipher::Parameters maps = {
        parameters[0], parameters[1], parameters[2],
        parameters[3], parameters[4], parameters[5]
    };

    haar_cipher::Bytes input(pixels, pixels + size);
    haar_cipher::Encrypted result = haar_cipher::encrypt(input, maps);
    const auto& key = result.key;

    std::copy(result.ciphertext.begin(), result.ciphertext.end(), pixels);

    return {key.maps.x, key.maps.y, key.maps.z,
            key.maps.logistic, key.maps.tent, key.maps.sine,
            static_cast<double>(key.initial_previous)};
}

void decrypt_3(uint8_t* pixels, size_t size, std::array<double, 7> key)
{
    if (pixels == nullptr || size == 0)
    {
        throw std::invalid_argument("Invalid image");
    }

    if (!std::isfinite(key[6]) || key[6] < 0 || key[6] > 255 || std::floor(key[6]) != key[6])
    {
        throw std::invalid_argument("Invalid key");
    }

    haar_cipher::SessionKey session = {
        {key[0], key[1], key[2], key[3], key[4], key[5]},
        static_cast<uint8_t>(key[6]), size
    };

    haar_cipher::Bytes ciphertext(pixels, pixels + size);
    haar_cipher::Bytes result = haar_cipher::decrypt(ciphertext, session);

    std::copy(result.begin(), result.end(), pixels);
}
