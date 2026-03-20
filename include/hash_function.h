#ifndef HASH_FUNCTION_H
#define HASH_FUNCTION_H

#include <string>
#include <cstdint>

using HashType = uint32_t;

class HashFunction {
public:
    virtual ~HashFunction() = default;
    virtual HashType calculate(const char* data, size_t size) = 0;
    virtual std::string name() const = 0;
};
#endif // HASH_FUNCTION_H