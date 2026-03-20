#pragma once

#include <string>
#include <cstdint>

// Тип хеша
using HashType = uint32_t;

// Абстрактный класс для хеш-функций
class HashFunction {
public:
    virtual ~HashFunction() = default;
    virtual HashType calculate(const char* data, size_t size) = 0;
    virtual std::string name() const = 0;
};