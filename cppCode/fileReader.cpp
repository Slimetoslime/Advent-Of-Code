#include "fileReader.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <iomanip>
#include <openssl/evp.h>

namespace md5_detail {
    std::uint32_t rotateLeft(std::uint32_t value, unsigned amount) {
        return (value << amount) | (value >> (32 - amount));
    }

    void appendLittleEndian(std::ostringstream& output, std::uint32_t value) {
        for (int i = 0; i < 4; ++i) {
            output << std::setw(2)
                << ((value >> (8 * i)) & 0xff);
        }
    }
} // namespace md5_detail

// Copied from ChatGPT. I'm not writing all this out.
std::string md5(const std::string& input) {
    using std::uint8_t;
    using std::uint32_t;
    using std::uint64_t;

    constexpr uint32_t K[64] = {
        0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
        0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
        0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
        0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
        0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
        0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
        0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
        0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
        0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
        0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
        0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
        0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
        0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
        0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
        0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
        0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391
    };

    constexpr unsigned S[64] = {
         7, 12, 17, 22,  7, 12, 17, 22,
         7, 12, 17, 22,  7, 12, 17, 22,
         5,  9, 14, 20,  5,  9, 14, 20,
         5,  9, 14, 20,  5,  9, 14, 20,
         4, 11, 16, 23,  4, 11, 16, 23,
         4, 11, 16, 23,  4, 11, 16, 23,
         6, 10, 15, 21,  6, 10, 15, 21,
         6, 10, 15, 21,  6, 10, 15, 21
    };

    // This version stores the padded message in one contiguous buffer.
    std::string message = input;

    const uint64_t bitLength =
        static_cast<uint64_t>(message.size()) * 8;

    message.push_back(static_cast<char>(0x80));

    while (message.size() % 64 != 56) {
        message.push_back('\0');
    }

    for (int i = 0; i < 8; ++i) {
        message.push_back(
            static_cast<char>((bitLength >> (8 * i)) & 0xff)
        );
    }

    uint32_t a0 = 0x67452301;
    uint32_t b0 = 0xefcdab89;
    uint32_t c0 = 0x98badcfe;
    uint32_t d0 = 0x10325476;

    for (std::size_t offset = 0; offset < message.size(); offset += 64) {
        uint32_t M[16];

        for (int j = 0; j < 16; ++j) {
            const auto* p = reinterpret_cast<const uint8_t*>(
                message.data() + offset + j * 4
            );

            M[j] =
                static_cast<uint32_t>(p[0])       |
                (static_cast<uint32_t>(p[1]) << 8)  |
                (static_cast<uint32_t>(p[2]) << 16) |
                (static_cast<uint32_t>(p[3]) << 24);
        }

        uint32_t A = a0;
        uint32_t B = b0;
        uint32_t C = c0;
        uint32_t D = d0;

        for (int i = 0; i < 64; ++i) {
            uint32_t F;
            int g;

            if (i < 16) {
                F = (B & C) | (~B & D);
                g = i;
            } else if (i < 32) {
                F = (D & B) | (~D & C);
                g = (5 * i + 1) & 15;
            } else if (i < 48) {
                F = B ^ C ^ D;
                g = (3 * i + 5) & 15;
            } else {
                F = C ^ (B | ~D);
                g = (7 * i) & 15;
            }

            F += A + K[i] + M[g];

            A = D;
            D = C;
            C = B;
            B += md5_detail::rotateLeft(F, S[i]);
        }

        a0 += A;
        b0 += B;
        c0 += C;
        d0 += D;
    }

    constexpr char hex[] = "0123456789abcdef";
    std::string result(32, ' ');

    const uint32_t digest[4] = {a0, b0, c0, d0};

    for (std::size_t word = 0; word < 4; ++word) {
        for (std::size_t byte = 0; byte < 4; ++byte) {
            const uint8_t value =
                static_cast<uint8_t>((digest[word] >> (8 * byte)) & 0xff);

            result[(word * 8) + (byte * 2) + 0] = hex[value >> 4];
            result[(word * 8) + (byte * 2) + 1] = hex[value & 0x0f];
        }
    }

    return result;
}

std::ifstream getInputStream(const std::string& filename) {
    std::ifstream inf{filename};

    if (!inf) {
        std::cerr << "File could not be opened!" << std::endl;
    }

    return inf;
}

std::vector<std::string> readLines(const std::string& filename) {
    std::ifstream inf{getInputStream(filename)};

    std::vector<std::string> res{};
    std::string strInputLine{};
    while (std::getline(inf, strInputLine)) {
        std::cout << "Read line: " << strInputLine << std::endl;
        res.push_back(strInputLine);
    }
    
    return res;
}

std::string readLine(const std::string& filename) {
    std::ifstream inf{getInputStream(filename)};

    std::string res{};
    while (std::getline(inf, res)) {
        std::cout << "Read: " << res << std::endl;
        return res;
    }
    
    return res;
}
