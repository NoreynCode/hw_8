#include <algorithm>
#include <iostream>

#include "lazy_file.h"

LazyFile::LazyFile(const fs::path& p, size_t block_sz, HashFunction* hf)
    : m_path(p)
    , m_block_size(block_sz)
    , m_file_size(0)
    , m_bytes_read(0)
    , m_unread_blocks_count(0)
    , m_stream(nullptr)
    , m_block_hashes()
    , m_blocks_read()
    , m_hash_func(hf) {
    try {
        m_file_size = fs::file_size(m_path);
        size_t num_blocks = (m_file_size + m_block_size - 1) / m_block_size;
        m_block_hashes.resize(num_blocks, 0);
        m_blocks_read.resize(num_blocks, false);
        m_unread_blocks_count = num_blocks;
    }
    catch (const fs::filesystem_error& e) {
        m_file_size = 0;
        m_unread_blocks_count = 0;
    }
}

LazyFile::~LazyFile() {
    close_stream();
}

size_t LazyFile::get_num_blocks() const {
    return m_block_hashes.size();
}

HashType LazyFile::get_block_hash(size_t block_index) {
    if (block_index >= m_block_hashes.size()) {
        return 0;
    }

    if (!m_blocks_read[block_index]) {
        read_block(block_index);
    }

    return m_block_hashes[block_index];
}

const fs::path& LazyFile::get_path() const {
    return m_path;
}

size_t LazyFile::get_file_size() const {
    return m_file_size;
}

size_t LazyFile::get_bytes_read() const {
    return m_bytes_read;
}

void LazyFile::close_stream() {
    if (m_stream && m_stream->is_open()) {
        m_stream->close();
        m_stream.reset();
    }
}

void LazyFile::read_block(size_t block_index) {
    if (!m_stream || !m_stream->is_open()) {
        m_stream = std::make_unique<std::ifstream>(m_path, std::ios::binary);
        if (!m_stream->is_open()) {
            std::cerr << "Error: Cannot open file " << m_path << std::endl;
            return;
        }
    }

    size_t block_start = block_index * m_block_size;
    size_t bytes_to_read = std::min(m_block_size, m_file_size - block_start);

    // Буфер нужного размера заполненный 0
    std::vector<char> buffer(m_block_size, 0);

    m_stream->seekg(block_start);
    if (!m_stream->fail() && m_stream->read(buffer.data(), bytes_to_read)) {
        m_block_hashes[block_index] = m_hash_func->calculate(buffer.data(), m_block_size);
        m_blocks_read[block_index] = true;
        m_bytes_read += bytes_to_read;
        m_unread_blocks_count--;

        if (m_unread_blocks_count == 0) {
            close_stream();
        }
    }
    else {
        std::cerr << "Error: Failed to read block " << block_index
            << " from file " << m_path << std::endl;
        m_block_hashes[block_index] = 0;
        m_blocks_read[block_index] = true;
        m_unread_blocks_count--;
    }
}