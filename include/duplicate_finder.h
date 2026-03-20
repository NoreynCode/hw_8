#ifndef DUPLICATE_FINDER_H
#define DUPLICATE_FINDER_H

#include <vector>
#include <map>
#include <filesystem>

#include "file_info.h"

namespace fs = std::filesystem;

class DuplicateFinder {
public:
    static std::vector<std::vector<fs::path>> find_duplicates(
        std::map<uintmax_t, std::vector<FileInfo>>& files_by_size,
        size_t& total_comparisons,
        size_t& total_files
    );
};
#endif // DUPLICATE_FINDER_H