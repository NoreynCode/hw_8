#pragma once

#include "hash_function.h"

// MD5 хеш (берем первые 32 бита для совместимости с HashType)
class MD5Hash : public HashFunction {
public:
    HashType calculate(const char* data, size_t size) override;
    std::string name() const override;
};