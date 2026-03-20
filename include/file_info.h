#pragma once

#include "lazy_file.h"
#include <filesystem>
#include <memory>

namespace fs = std::filesystem;

// Структура для хранения информации о файле
struct FileInfo {
    fs::path path;
    uintmax_t size;
    std::shared_ptr<LazyFile> lazyFile;

    FileInfo(const fs::path& p, uintmax_t sz, std::shared_ptr<LazyFile> lf);
};