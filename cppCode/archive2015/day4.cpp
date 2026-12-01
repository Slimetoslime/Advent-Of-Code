#include "fileReader.h"
#include "coordinate.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <openssl/evp.h>


std::string md5(const std::string& input) {
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digestLength{0};
    
    EVP_MD_CTX* ctx{EVP_MD_CTX_new()};

    EVP_DigestInit_ex(ctx, EVP_md5(), nullptr);
    EVP_DigestUpdate(ctx, input.data(), input.size());
    EVP_DigestFinal_ex(ctx, digest, &digestLength);

    EVP_MD_CTX_free(ctx);

    std::ostringstream res;
    for (unsigned char byte: digest) {
        res << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte);
    }

    return res.str();
}


int day4() {
    auto puzzle{readLine("inputs/2015/day4.txt")};

    bool foundPartOne { false };
    for (unsigned int i{0}; ; ++i) {
        std::string toCheck{ puzzle + std::to_string(i) };
        std::string checkMD5{ md5(toCheck) };
        if (!foundPartOne && checkMD5.starts_with("00000")) {
            std::cout << "(Part 1) Lowest Positive Number with 5 leading zeroes: " << i << std::endl;
            foundPartOne = true;
        }
        if (foundPartOne && checkMD5.starts_with("000000")) {
            std::cout << "(Part 1) Lowest Positive Number with 6 leading zeroes: " << i << std::endl;
            break;
        }
    }

    return 0;
}
