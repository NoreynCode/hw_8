#ifndef CRC32_HASH_H
#define CRC32_HASH_H

#include "hash_function.h"

class CRC32Hash : public HashFunction {
public:
    HashType calculate(const char* data, size_t size) override;
    std::string name() const override;
};
#endif // CRC32_HASH_H