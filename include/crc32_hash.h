#pragma once

#include "hash_function.h"

// CRC32 хеш
class CRC32Hash : public HashFunction {
public:
    HashType calculate(const char* data, size_t size) override;
    std::string name() const override;
};