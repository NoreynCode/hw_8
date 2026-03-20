#pragma once

#include "file_info.h"
#include "hash_function.h"
#include <filesystem>
#include <vector>
#include <map>
#include <set>
#include <string>

namespace fs = std::filesystem;

class DirectoryScanner {
private:
    std::set<fs::path> excludedPaths;
    std::map<uintmax_t, std::vector<FileInfo>>& filesBySize;
    HashFunction* hashFunc;
    size_t blockSize;
    size_t minSize;
    const std::vector<std::string>& nameMasks;
    int scanLevel;

    bool isExcluded(const fs::path& path) const;

public:
    DirectoryScanner(
        std::map<uintmax_t, std::vector<FileInfo>>& filesBySizeRef,
        HashFunction* hf,
        size_t blockSz,
        size_t minSz,
        const std::vector<std::string>& masks,
        int level
    );

    void addExcludedPath(const fs::path& path);
    void scanDirectory(const fs::path& rootDir);
};