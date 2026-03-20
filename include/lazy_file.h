#pragma once

#include "hash_function.h"
#include <filesystem>
#include <fstream>
#include <vector>
#include <memory>

namespace fs = std::filesystem;

// Класс для работы с файлом с ленивым чтением
class LazyFile {
private:
    fs::path path;
    size_t blockSize;
    size_t fileSize;
    std::unique_ptr<std::ifstream> stream;
    std::vector<HashType> blockHashes;
    std::vector<bool> blocksRead;
    HashFunction* hashFunc;

    void readBlock(size_t blockIndex);

public:
    LazyFile(const fs::path& p, size_t block_sz, HashFunction* hf);
    ~LazyFile();

    size_t getNumBlocks() const;
    HashType getBlockHash(size_t blockIndex);
    const fs::path& getPath() const;
    size_t getFileSize() const;
};