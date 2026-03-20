#pragma once

#include "file_info.h"
#include <vector>
#include <map>
#include <filesystem>

namespace fs = std::filesystem;

class DuplicateFinder {
public:
    static std::vector<std::vector<fs::path>> findDuplicates(
        std::map<uintmax_t, std::vector<FileInfo>>& filesBySize,
        size_t& totalComparisons,
        size_t& totalFiles
    );
};