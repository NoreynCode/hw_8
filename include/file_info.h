#ifndef FILE_INFO_H
#define FILE_INFO_H

#include <filesystem>
#include <memory>

#include "lazy_file.h"

namespace fs = std::filesystem;

struct FileInfo {
    fs::path path;
    uintmax_t size;
    std::shared_ptr<LazyFile> lazy_file;

    FileInfo(const fs::path& p, uintmax_t sz, std::shared_ptr<LazyFile> lf);
};
#endif // FILE_INFO_H