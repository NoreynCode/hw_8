#include "file_comparator.h"

bool compareFiles(LazyFile& file1, LazyFile& file2) {
    size_t numBlocks1 = file1.getNumBlocks();
    size_t numBlocks2 = file2.getNumBlocks();

    if (numBlocks1 != numBlocks2) {
        return false;
    }

    for (size_t i = 0; i < numBlocks1; ++i) {
        if (file1.getBlockHash(i) != file2.getBlockHash(i)) {
            return false;
        }
    }

    return true;
}