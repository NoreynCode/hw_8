#include "duplicate_finder.h"
#include "file_comparator.h"

std::vector<std::vector<fs::path>> DuplicateFinder::findDuplicates(
    std::map<uintmax_t, std::vector<FileInfo>>& filesBySize,
    size_t& totalComparisons,
    size_t& totalFiles
) {
    std::vector<std::vector<fs::path>> duplicateGroups;
    totalComparisons = 0;
    totalFiles = 0;

    for (auto& [size, files] : filesBySize) {
        if (files.size() < 2) continue;

        totalFiles += files.size();
        std::vector<bool> processed(files.size(), false);

        for (size_t i = 0; i < files.size(); ++i) {
            if (processed[i]) continue;

            std::vector<fs::path> group;
            group.push_back(files[i].path);
            processed[i] = true;

            for (size_t j = i + 1; j < files.size(); ++j) {
                if (processed[j]) continue;

                totalComparisons++;
                if (compareFiles(*files[i].lazyFile, *files[j].lazyFile)) {
                    group.push_back(files[j].path);
                    processed[j] = true;
                }
            }

            if (group.size() > 1) {
                duplicateGroups.push_back(std::move(group));
            }
        }
    }

    return duplicateGroups;
}