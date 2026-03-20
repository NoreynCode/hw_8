#include <algorithm>
#include <map>
#include <vector>

#include "duplicate_finder.h"

std::vector<std::vector<fs::path>> DuplicateFinder::find_duplicates(
    std::map<uintmax_t, std::vector<FileInfo>>& files_by_size,
    size_t& total_comparisons,
    size_t& total_files
) {
    std::vector<std::vector<fs::path>> duplicate_groups;
    total_comparisons = 0;
    total_files = 0;

    // Считаем все файлы
    for (auto& [size, files] : files_by_size) {
        total_files += files.size();
    }

    for (auto& [size, files] : files_by_size) {
        if (files.size() < 2) continue;

        // Предварительное кэширование первых блоков
        std::vector<std::pair<HashType, size_t>> first_block_hashes;
        for (size_t i = 0; i < files.size(); ++i) {
            HashType first_hash = files[i].lazy_file->get_block_hash(0);
            first_block_hashes.emplace_back(first_hash, i);
        }

        // Сортируем по хешу для группировки теоретическихх дубликатов
        std::sort(first_block_hashes.begin(), first_block_hashes.end());

        std::vector<bool> processed(files.size(), false);

        for (size_t i = 0; i < first_block_hashes.size(); ++i) {
            size_t idx = first_block_hashes[i].second;
            if (processed[idx]) continue;

            std::vector<fs::path> group;
            group.push_back(files[idx].path);
            processed[idx] = true;

            // Поиск файлы с таким же хешем первого блока
            size_t j = i + 1;
            while (j < first_block_hashes.size() &&
                first_block_hashes[j].first == first_block_hashes[i].first) {
                size_t other_idx = first_block_hashes[j].second;
                if (!processed[other_idx]) {
                    total_comparisons++;

                    bool are_equal = true;
                    size_t num_blocks = files[idx].lazy_file->get_num_blocks();

                    for (size_t block_idx = 0; block_idx < num_blocks; ++block_idx) {
                        if (files[idx].lazy_file->get_block_hash(block_idx) !=
                            files[other_idx].lazy_file->get_block_hash(block_idx)) {
                            are_equal = false;
                            break;
                        }
                    }

                    if (are_equal) {
                        group.push_back(files[other_idx].path);
                        processed[other_idx] = true;
                    }
                }
                ++j;
            }

            if (group.size() > 1) {
                duplicate_groups.push_back(std::move(group));
            }
        }
    }

    return duplicate_groups;
}