#ifndef MD5_HASH_H
#define MD5_HASH_H

#include "hash_function.h"

class MD5Hash : public HashFunction {
public:
    HashType calculate(const char* data, size_t size) override;
    std::string name() const override;
};
#endif // MD5_HASH_H