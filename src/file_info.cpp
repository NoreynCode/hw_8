#include "file_info.h"

FileInfo::FileInfo(const fs::path& p, uintmax_t sz, std::shared_ptr<LazyFile> lf)
    : path(p), size(sz), lazy_file(lf) {
}