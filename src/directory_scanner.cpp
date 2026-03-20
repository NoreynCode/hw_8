#include "directory_scanner.h"
#include "mask_matcher.h"
#include <iostream>
#include <functional>

DirectoryScanner::DirectoryScanner(
    std::map<uintmax_t, std::vector<FileInfo>>& filesBySizeRef,
    HashFunction* hf,
    size_t blockSz,
    size_t minSz,
    const std::vector<std::string>& masks,
    int level
) : filesBySize(filesBySizeRef), hashFunc(hf), blockSize(blockSz),
minSize(minSz), nameMasks(masks), scanLevel(level) {
}

void DirectoryScanner::addExcludedPath(const fs::path& path) {
    try {
        excludedPaths.insert(fs::absolute(path));
    }
    catch (...) {
        // Игнорируем ошибки
    }
}

bool DirectoryScanner::isExcluded(const fs::path& path) const {
    fs::path absPath = fs::absolute(path);
    for (const auto& excl : excludedPaths) {
        if (absPath.string().find(excl.string()) == 0) {
            return true;
        }
    }
    return false;
}

void DirectoryScanner::scanDirectory(const fs::path& rootDir) {
    if (isExcluded(rootDir)) {
        std::cout << "Skipping excluded directory: " << rootDir << std::endl;
        return;
    }

    std::function<void(const fs::path&, int)> traverse =
        [&](const fs::path& currentPath, int level) {
        if (scanLevel >= 0 && level > scanLevel) return;

        try {
            for (const auto& entry : fs::directory_iterator(currentPath)) {
                try {
                    if (isExcluded(entry.path())) continue;

                    if (entry.is_directory()) {
                        traverse(entry.path(), level + 1);
                    }
                    else if (entry.is_regular_file()) {
                        uintmax_t fileSize = entry.file_size();
                        std::string filename = entry.path().filename().string();

                        if (fileSize >= minSize && matchesMask(filename, nameMasks)) {
                            auto lazyFile = std::make_shared<LazyFile>(entry.path(), blockSize, hashFunc);
                            filesBySize[fileSize].emplace_back(
                                entry.path(), fileSize, lazyFile
                            );
                        }
                    }
                }
                catch (const fs::filesystem_error& e) {
                    // Пропускаем файлы, к которым нет доступа
                }
            }
        }
        catch (const fs::filesystem_error& e) {
            std::cerr << "Warning: Cannot access directory " << currentPath << ": " << e.what() << std::endl;
        }
        };

    traverse(rootDir, 0);
}