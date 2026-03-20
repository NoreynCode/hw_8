#include <iostream>

#include "directory_scanner.h"
#include "mask_matcher.h"

DirectoryScanner::DirectoryScanner(
    std::map<uintmax_t, std::vector<FileInfo>>& files_by_size_ref,
    HashFunction* hf,
    size_t block_sz,
    size_t min_sz,
    const std::vector<std::string>& masks,
    int level
) : m_files_by_size(files_by_size_ref), m_hash_func(hf), m_block_size(block_sz),
m_min_size(min_sz), m_name_masks(masks), m_scan_level(level) {
}

void DirectoryScanner::add_excluded_path(const fs::path& path) {
    try {
        fs::path normalized = fs::absolute(path).lexically_normal();
        m_excluded_paths.insert(normalized);
    }
    catch (const std::exception& e) {
        std::cerr << "Warning: Cannot add excluded path " << path << ": " << e.what() << std::endl;
    }
}

bool DirectoryScanner::is_excluded(const fs::path& path) const {
    if (m_excluded_paths.empty()) return false;

    try {
        fs::path abs_path = fs::absolute(path).lexically_normal();

        for (const auto& excl : m_excluded_paths) {
            // Эквивалентность путей
            if (fs::equivalent(abs_path, excl)) {
                return true;
            }

            // excl родительский для abs_path
            auto rel = fs::relative(abs_path, excl);
            if (!rel.empty() && rel.native()[0] != '.' && rel.native()[0] != '\\') {
                bool is_parent = true;
                for (const auto& component : rel) {
                    if (component == "..") {
                        is_parent = false;
                        break;
                    }
                }
                if (is_parent) return true;
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Warning: Error checking excluded path " << path << ": " << e.what() << std::endl;
    }

    return false;
}

void DirectoryScanner::scan_directory(const fs::path& root_dir) {
    if (is_excluded(root_dir)) {
        std::cout << "Skipping excluded directory: " << root_dir << std::endl;
        return;
    }

    std::vector<std::pair<fs::path, int>> dirs_to_scan;
    dirs_to_scan.emplace_back(root_dir, 0);

    while (!dirs_to_scan.empty()) {
        auto [current_path, current_level] = dirs_to_scan.back();
        dirs_to_scan.pop_back();

        if (m_scan_level >= 0 && current_level > m_scan_level) continue;

        try {
            for (const auto& entry : fs::directory_iterator(current_path)) {
                try {
                    if (is_excluded(entry.path())) continue;

                    if (entry.is_directory()) {
                        if (m_scan_level < 0 || current_level + 1 <= m_scan_level) {
                            dirs_to_scan.emplace_back(entry.path(), current_level + 1);
                        }
                    }
                    else if (entry.is_regular_file()) {
                        uintmax_t file_size = 0;
                        try {
                            file_size = entry.file_size();
                        }
                        catch (const fs::filesystem_error&) {
                            continue;
                        }

                        if (file_size == 0) continue;

                        std::string filename = entry.path().filename().string();

                        if (file_size >= m_min_size && matches_mask(filename, m_name_masks)) {
                            auto lazy_file = std::make_shared<LazyFile>(entry.path(), m_block_size, m_hash_func);
                            m_files_by_size[file_size].emplace_back(
                                entry.path(), file_size, lazy_file
                            );
                        }
                    }
                }
                catch (const fs::filesystem_error&) { }
            }
        }
        catch (const fs::filesystem_error& e) {
            std::cerr << "Warning: Cannot access directory " << current_path << ": " << e.what() << std::endl;
        }
    }
}