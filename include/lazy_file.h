#ifndef LAZY_FILE_H
#define LAZY_FILE_H

#include <filesystem>
#include <fstream>
#include <vector>
#include <memory>

#include "hash_function.h"

namespace fs = std::filesystem;

class LazyFile {
private:
    fs::path m_path;
    size_t m_block_size;
    size_t m_file_size;
    size_t m_bytes_read;              // Счетчик прочитанных байт
    size_t m_unread_blocks_count;      // Счетчик непрочитанных блоков
    std::unique_ptr<std::ifstream> m_stream;
    std::vector<HashType> m_block_hashes;
    std::vector<bool> m_blocks_read;
    HashFunction* m_hash_func;

    void read_block(size_t block_index);
    void close_stream();

public:
    LazyFile(const fs::path& p, size_t block_sz, HashFunction* hf);
    ~LazyFile();

    size_t get_num_blocks() const;
    HashType get_block_hash(size_t block_index);
    const fs::path& get_path() const;
    size_t get_file_size() const;
    size_t get_bytes_read() const;
};
#endif // LAZY_FILE_H