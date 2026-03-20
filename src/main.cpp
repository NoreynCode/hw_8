#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <map>
#include <memory>

#include <boost/program_options.hpp>

#include "crc32_hash.h"
#include "md5_hash.h"
#include "directory_scanner.h"
#include "duplicate_finder.h"

namespace fs = std::filesystem;
namespace po = boost::program_options;

int main(int argc, char* argv[]) {
    try {
        // Параметры командной строки
        std::vector<std::string> scanDirs;
        std::vector<std::string> excludeDirs;
        int scanLevel = -1;
        size_t minSize = 1;
        std::vector<std::string> nameMasks;
        size_t blockSize = 4096;
        std::string hashAlgo = "crc32";

        po::options_description desc("Options");
        desc.add_options()
            ("help,h", "Show help message")
            ("scan-dirs,s", po::value<std::vector<std::string>>(&scanDirs)->multitoken(), "Directories to scan")
            ("exclude-dirs,e", po::value<std::vector<std::string>>(&excludeDirs)->multitoken(), "Directories to exclude")
            ("scan-level,l", po::value<int>(&scanLevel), "Scan level (0 - current directory only)")
            ("min-size,m", po::value<size_t>(&minSize)->default_value(1), "Minimum file size in bytes")
            ("name-masks,n", po::value<std::vector<std::string>>(&nameMasks)->multitoken(), "File name masks")
            ("block-size,b", po::value<size_t>(&blockSize)->default_value(4096), "Block size in bytes")
            ("hash-algo,a", po::value<std::string>(&hashAlgo)->default_value("crc32"), "Hash algorithm (crc32, md5)");

        po::variables_map vm;
        po::store(po::parse_command_line(argc, argv, desc), vm);
        po::notify(vm);

        if (vm.count("help") || scanDirs.empty()) {
            std::cout << "File duplicate finder utility\n";
            std::cout << desc << "\n";
            std::cout << "Example: bayan -s /path/to/scan -e /path/to/exclude -l 1 -m 1024 -n *.txt *.cpp -b 8192 -a md5\n";
            return 0;
        }

        // Создаем хеш-функцию
        std::unique_ptr<HashFunction> hashFunc;
        if (hashAlgo == "md5") {
            hashFunc = std::make_unique<MD5Hash>();
        }
        else {
            hashFunc = std::make_unique<CRC32Hash>();
        }

        std::cout << "Using hash algorithm: " << hashFunc->name() << std::endl;
        std::cout << "Block size: " << blockSize << " bytes\n";

        // Собираем файлы для анализа
        std::map<uintmax_t, std::vector<FileInfo>> filesBySize;

        // Создаем сканер директорий
        DirectoryScanner scanner(filesBySize, hashFunc.get(), blockSize, minSize, nameMasks, scanLevel);

        // Добавляем исключенные пути
        for (const auto& excl : excludeDirs) {
            scanner.addExcludedPath(fs::path(excl));
        }

        // Сканируем директории
        for (const auto& dir : scanDirs) {
            try {
                scanner.scanDirectory(fs::path(dir));
            }
            catch (const fs::filesystem_error& e) {
                std::cerr << "Error accessing directory " << dir << ": " << e.what() << std::endl;
            }
        }

        std::cout << "Found " << filesBySize.size() << " different file sizes to analyze\n";

        // Поиск дубликатов
        size_t totalComparisons = 0;
        size_t totalFiles = 0;
        auto duplicateGroups = DuplicateFinder::findDuplicates(filesBySize, totalComparisons, totalFiles);

        // Вывод результатов
        std::cout << "\nScan completed:\n";
        std::cout << "  Total files analyzed: " << totalFiles << "\n";
        std::cout << "  Total comparisons performed: " << totalComparisons << "\n";
        std::cout << "  Duplicate groups found: " << duplicateGroups.size() << "\n\n";

        if (duplicateGroups.empty()) {
            std::cout << "No duplicates found." << std::endl;
        }
        else {
            std::cout << "Duplicate groups:\n";
            for (size_t i = 0; i < duplicateGroups.size(); ++i) {
                std::cout << "Group " << (i + 1) << ":\n";
                for (const auto& path : duplicateGroups[i]) {
                    std::cout << "  " << fs::absolute(path).string() << std::endl;
                }
                std::cout << std::endl;
            }
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}