#include "crypto_api.h"

#include <iostream>
#include <vector>
#include <cstdint>
#include <iomanip>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

void print_image_analysis(
    const char* title,
    const ImageAnalysis& analysis)
{
    std::cout << "\n========== " << title << " ==========\n";

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "Entropy:               "
              << analysis.entropy << " bits\n";

    std::cout << "Pixel correlation:     "
              << analysis.pixel_correlation << '\n';

    std::cout << "Histogram uniformity:  "
              << analysis.histogram_uniformity << '\n';

    std::cout << "Mean:                  "
              << analysis.mean << '\n';

    std::cout << "Standard deviation:    "
              << analysis.standard_deviation << '\n';

    std::cout << "====================================\n";
}

int main()
{
    std::cout << "Program started\n";

    int width, height, channels;

    unsigned char* loaded = stbi_load(
        R"(C:\Users\pawel\QTCreator_projects\chaotic-crypt-core\tests\images\znak.png)",
        &width,
        &height,
        &channels,
        0
        );

    if (loaded == nullptr)
    {
        std::cerr << "Failed to load image: "
                  << stbi_failure_reason() << '\n';
        return 1;
    }

    if (channels != 3 && channels != 4)
    {
        std::cerr << "Only RGB and RGBA images are supported\n";
        stbi_image_free(loaded);
        return 1;
    }

    size_t size = static_cast<size_t>(width) * height * channels;

    std::vector<uint8_t> original(loaded, loaded + size);

    stbi_image_free(loaded);

    CryptoPixelFormat format =
        channels == 3 ? CRYPTO_RGB : CRYPTO_RGBA;

    double key[10];

    bool all_success = true;

    // =========================
    // ENCRYPT 1 / DECRYPT 1
    // =========================

    std::cout << "\n=== TEST 1 ===\n";

    {
        std::vector<uint8_t> pixels = original;

        // ANALIZA PRZED SZYFROWANIEM
        ImageAnalysis before = analyze_image(
            pixels.data(),
            pixels.size(),
            width,
            height,
            static_cast<PixelFormat>(channels)
            );

        print_image_analysis("BEFORE ENCRYPTION", before);

        CryptoStatus status = crypto_encrypt_1(
            pixels.data(),
            pixels.size(),
            static_cast<uint32_t>(width),
            static_cast<uint32_t>(height),
            format,
            key
            );

        if (status != CRYPTO_SUCCESS)
        {
            std::cerr << "Encrypt 1 failed: " << status << '\n';
            all_success = false;
        }
        else
        {
            std::cout << "Encrypt 1 successful\n";

            ImageAnalysis encrypted = analyze_image(
                pixels.data(),
                pixels.size(),
                width,
                height,
                static_cast<PixelFormat>(channels)
                );

            print_image_analysis("AFTER ENCRYPTION", encrypted);

            if (!stbi_write_png(
                    "encrypted_1.png",
                    width,
                    height,
                    channels,
                    pixels.data(),
                    width * channels))
            {
                std::cerr << "Failed to save encrypted_1.png\n";
                all_success = false;
            }

            status = crypto_decrypt_1(
                pixels.data(),
                pixels.size(),
                static_cast<uint32_t>(width),
                static_cast<uint32_t>(height),
                format,
                key
                );

            if (status != CRYPTO_SUCCESS)
            {
                std::cerr << "Decrypt 1 failed: " << status << '\n';
                all_success = false;
            }
            else
            {
                // ANALIZA PO DESZYFROWANIU
                ImageAnalysis decrypted = analyze_image(
                    pixels.data(),
                    pixels.size(),
                    width,
                    height,
                    static_cast<PixelFormat>(channels)
                    );

                print_image_analysis("AFTER DECRYPTION", decrypted);

                // PORÓWNANIE OBRAZÓW
                if (pixels == original)
                {
                    std::cout << "\nTEST 2 PASSED: Image matches original\n";
                }
                else
                {
                    std::cout << "\nTEST 2 FAILED: Image differs from original\n";
                    all_success = false;
                }
            }
        }
    }

    // =========================
    // ENCRYPT 2 / DECRYPT 2
    // =========================

    std::cout << "\n=== TEST 2 ===\n";

    {
        std::vector<uint8_t> pixels = original;

        // ANALIZA PRZED SZYFROWANIEM
        ImageAnalysis before = analyze_image(
            pixels.data(),
            pixels.size(),
            width,
            height,
            static_cast<PixelFormat>(channels)
            );

        print_image_analysis("BEFORE ENCRYPTION", before);

        // SZYFROWANIE
        CryptoStatus status = crypto_encrypt_2(
            pixels.data(),
            pixels.size(),
            key
            );

        if (status != CRYPTO_SUCCESS)
        {
            std::cerr << "Encrypt 2 failed: " << status << '\n';
            all_success = false;
        }
        else
        {
            std::cout << "Encrypt 2 successful\n";

            // ANALIZA PO SZYFROWANIU
            ImageAnalysis encrypted = analyze_image(
                pixels.data(),
                pixels.size(),
                width,
                height,
                static_cast<PixelFormat>(channels)
                );

            print_image_analysis("AFTER ENCRYPTION", encrypted);

            // ZAPIS ZASZYFROWANEGO OBRAZU
            if (!stbi_write_png(
                    "encrypted_2.png",
                    width,
                    height,
                    channels,
                    pixels.data(),
                    width * channels))
            {
                std::cerr << "Failed to save encrypted_2.png\n";
                all_success = false;
            }

            // DESZYFROWANIE
            status = crypto_decrypt_2(
                pixels.data(),
                pixels.size(),
                key
                );

            if (status != CRYPTO_SUCCESS)
            {
                std::cerr << "Decrypt 2 failed: " << status << '\n';
                all_success = false;
            }
            else
            {
                // ANALIZA PO DESZYFROWANIU
                ImageAnalysis decrypted = analyze_image(
                    pixels.data(),
                    pixels.size(),
                    width,
                    height,
                    static_cast<PixelFormat>(channels)
                    );

                print_image_analysis("AFTER DECRYPTION", decrypted);

                // PORÓWNANIE OBRAZÓW
                if (pixels == original)
                {
                    std::cout << "\nTEST 2 PASSED: Image matches original\n";
                }
                else
                {
                    std::cout << "\nTEST 2 FAILED: Image differs from original\n";
                    all_success = false;
                }
            }
        }
    }

    // =========================
    // ENCRYPT 3 / DECRYPT 3
    // =========================

    std::cout << "\n=== TEST 3 ===\n";

    {
        std::vector<uint8_t> pixels = original;

        CryptoStatus status = crypto_encrypt_3(
            pixels.data(),
            pixels.size(),
            key
            );

        if (status != CRYPTO_SUCCESS)
        {
            std::cerr << "Encrypt 3 failed: " << status << '\n';
            all_success = false;
        }
        else
        {
            std::cout << "Encrypt 3 successful\n";

            if (!stbi_write_png(
                    "encrypted_3.png",
                    width,
                    height,
                    channels,
                    pixels.data(),
                    width * channels))
            {
                std::cerr << "Failed to save encrypted_3.png\n";
                all_success = false;
            }

            status = crypto_decrypt_3(
                pixels.data(),
                pixels.size(),
                key
                );

            if (status != CRYPTO_SUCCESS)
            {
                std::cerr << "Decrypt 3 failed: " << status << '\n';
                all_success = false;
            }
            else if (pixels == original)
            {
                std::cout << "TEST 3 PASSED: Image matches original\n";
            }
            else
            {
                std::cout << "TEST 3 FAILED: Image differs from original\n";
                all_success = false;
            }
        }
    }

    // =========================
    // FINAL RESULT
    // =========================

    std::cout << "\n=========================\n";

    if (all_success)
    {
        std::cout << "ALL TESTS PASSED\n";
        return 0;
    }

    std::cout << "SOME TESTS FAILED\n";
    return 1;
}