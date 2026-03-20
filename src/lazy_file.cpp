#include "lazy_file.h"
#include <algorithm>

LazyFile::LazyFile(const fs::path& p, size_t block_sz, HashFunction* hf)
    : path(p), blockSize(block_sz), hashFunc(hf) {
    try {
        fileSize = fs::file_size(path);
        size_t numBlocks = (fileSize + blockSize - 1) / blockSize;
        blockHashes.resize(numBlocks);
        blocksRead.resize(numBlocks, false);
    }
    catch (const fs::filesystem_error& e) {
        fileSize = 0;
    }
}

LazyFile::~LazyFile() {
    if (stream && stream->is_open()) {
        stream->close();
    }
}

size_t LazyFile::getNumBlocks() const {
    return blockHashes.size();
}

HashType LazyFile::getBlockHash(size_t blockIndex) {
    if (blockIndex >= blockHashes.size()) {
        return 0;
    }

    if (!blocksRead[blockIndex]) {
        readBlock(blockIndex);
    }

    return blockHashes[blockIndex];
}

const fs::path& LazyFile::getPath() const {
    return path;
}

size_t LazyFile::getFileSize() const {
    return fileSize;
}

void LazyFile::readBlock(size_t blockIndex) {
    if (!stream || !stream->is_open()) {
        stream = std::make_unique<std::ifstream>(path, std::ios::binary);
        if (!stream->is_open()) {
            return;
        }
    }

    size_t blockStart = blockIndex * blockSize;
    size_t bytesToRead = std::min(blockSize, fileSize - blockStart);

    std::vector<char> buffer(blockSize, 0); // Заполняем нулями

    stream->seekg(blockStart);
    if (stream->read(buffer.data(), bytesToRead)) {
        blockHashes[blockIndex] = hashFunc->calculate(buffer.data(), blockSize);
        blocksRead[blockIndex] = true;
    }
}