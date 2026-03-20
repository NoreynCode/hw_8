#ifndef DIRECTORY_SCANNER_H
#define DIRECTORY_SCANNER_H

#include <filesystem>
#include <vector>
#include <map>
#include <set>
#include <string>

#include "file_info.h"
#include "hash_function.h"

namespace fs = std::filesystem;

class DirectoryScanner {
private:
    std::set<fs::path> m_excluded_paths;
    std::map<uintmax_t, std::vector<FileInfo>>& m_files_by_size;
    HashFunction* m_hash_func;
    size_t m_block_size;
    size_t m_min_size;
    const std::vector<std::string>& m_name_masks;
    int m_scan_level;

    bool is_excluded(const fs::path& path) const;

public:
    DirectoryScanner(
        std::map<uintmax_t, std::vector<FileInfo>>& files_by_size_ref,
        HashFunction* hf,
        size_t block_sz,
        size_t min_sz,
        const std::vector<std::string>& masks,
        int level
    );

    void add_excluded_path(const fs::path& path);
    void scan_directory(const fs::path& root_dir);
};
#endif // DIRECTORY_SCANNER_H