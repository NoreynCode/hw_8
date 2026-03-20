#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <map>
#include <memory>
#include <numeric>
#include <boost/program_options.hpp>

#include "crc32_hash.h"
#include "md5_hash.h"
#include "directory_scanner.h"
#include "duplicate_finder.h"

namespace fs = std::filesystem;
namespace po = boost::program_options;

int main(int argc, char* argv[]) {
    try {
        std::vector<std::string> scan_dirs;
        std::vector<std::string> exclude_dirs;
        int scan_level = -1;
        size_t min_size = 1;
        std::vector<std::string> name_masks;
        size_t block_size = 4096;
        std::string hash_algo = "crc32";

        po::options_description desc("Options");
        desc.add_options()
            ("help,h", "Show help message")
            ("scan-dirs,s", po::value<std::vector<std::string>>(&scan_dirs)->multitoken(), "Directories to scan")
            ("exclude-dirs,e", po::value<std::vector<std::string>>(&exclude_dirs)->multitoken(), "Directories to exclude")
            ("scan-level,l", po::value<int>(&scan_level), "Scan level (0 - current directory only)")
            ("min-size,m", po::value<size_t>(&min_size)->default_value(1), "Minimum file size in bytes")
            ("name-masks,n", po::value<std::vector<std::string>>(&name_masks)->multitoken(), "File name masks")
            ("block-size,b", po::value<size_t>(&block_size)->default_value(4096), "Block size in bytes")
            ("hash-algo,a", po::value<std::string>(&hash_algo)->default_value("crc32"), "Hash algorithm (crc32, md5)");

        po::variables_map vm;
        po::store(po::parse_command_line(argc, argv, desc), vm);
        po::notify(vm);

        if (vm.count("help") || scan_dirs.empty()) {
            std::cout << "File duplicate finder utility\n";
            std::cout << "================================\n\n";
            std::cout << "Description:\n";
            std::cout << "  Fast utility for finding duplicate files using block-based\n";
            std::cout << "  hashing with lazy I/O to minimize disk reads.\n\n";
            std::cout << desc << "\n";
            std::cout << "Examples:\n";
            std::cout << "  bayan -s /home/user/documents -e /home/user/documents/backup -l 2\n";
            std::cout << "  bayan -s /media/disk1 /media/disk2 -n *.txt *.pdf -m 1024 -b 8192 -a md5\n";
            return 0;
        }

        // Хеш-функция
        std::unique_ptr<HashFunction> hash_func;
        if (hash_algo == "md5") {
            hash_func = std::make_unique<MD5Hash>();
        }
        else {
            hash_func = std::make_unique<CRC32Hash>();
        }

        std::cout << "Using hash algorithm: " << hash_func->name() << std::endl;
        std::cout << "Block size: " << block_size << " bytes\n";
        std::cout << "Minimum file size: " << min_size << " bytes\n";
        if (!name_masks.empty()) {
            std::cout << "Name masks: ";
            for (const auto& mask : name_masks) {
                std::cout << mask << " ";
            }
            std::cout << "\n";
        }
        std::cout << "Scan level: " << (scan_level < 0 ? "unlimited" : std::to_string(scan_level)) << "\n";
        std::cout << "----------------------------------------\n";

        // Файлы для анализа
        std::map<uintmax_t, std::vector<FileInfo>> files_by_size;

        // Сканер директорий
        DirectoryScanner scanner(files_by_size, hash_func.get(), block_size, min_size, name_masks, scan_level);

        // Исключенные пути
        for (const auto& excl : exclude_dirs) {
            std::cout << "Excluding directory: " << excl << std::endl;
            scanner.add_excluded_path(fs::path(excl));
        }

        size_t total_files_found = 0;
        for (const auto& dir : scan_dirs) {
            try {
                std::cout << "Scanning directory: " << dir << std::endl;
                scanner.scan_directory(fs::path(dir));
            }
            catch (const fs::filesystem_error& e) {
                std::cerr << "Error accessing directory " << dir << ": " << e.what() << std::endl;
            }
        }

        // Общее кол-во найденных файлов
        for (const auto& [size, files] : files_by_size) {
            total_files_found += files.size();
        }

        std::cout << "Found " << files_by_size.size() << " different file sizes, "
            << total_files_found << " total files\n";

        // Дубликаты
        size_t total_comparisons = 0;
        size_t total_files = 0;
        auto duplicate_groups = DuplicateFinder::find_duplicates(files_by_size, total_comparisons, total_files);

        std::cout << "\n========================================\n";
        std::cout << "Scan completed:\n";
        std::cout << "  Total files analyzed: " << total_files << "\n";
        std::cout << "  Total comparisons performed: " << total_comparisons << "\n";
        std::cout << "  Duplicate groups found: " << duplicate_groups.size() << "\n\n";

        if (duplicate_groups.empty()) {
            std::cout << "No duplicates found." << std::endl;
        }
        else {
            std::cout << "Duplicate groups:\n";
            for (size_t i = 0; i < duplicate_groups.size(); ++i) {
                std::cout << "Group " << (i + 1) << " (" << duplicate_groups[i].size() << " files):\n";
                for (const auto& path : duplicate_groups[i]) {
                    std::cout << "  " << fs::absolute(path).string() << std::endl;
                }
                if (i < duplicate_groups.size() - 1) {
                    std::cout << std::endl;
                }
            }
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}