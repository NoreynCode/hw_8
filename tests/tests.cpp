#define BOOST_TEST_MODULE bayan_tests
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <fstream>
#include <vector>
#include <map>
#include <memory>

#include "crc32_hash.h"
#include "lazy_file.h"
#include "duplicate_finder.h"
#include "file_info.h"

namespace bfs = boost::filesystem;
namespace fs = std::filesystem;

// Набор для тестов
struct TempFileFixture {
    bfs::path temp_dir;

    TempFileFixture() {
        temp_dir = bfs::temp_directory_path() / bfs::unique_path("test-%%%%");
        bfs::create_directories(temp_dir);
    }

    ~TempFileFixture() { bfs::remove_all(temp_dir); }

    fs::path create_file(const std::string& name, const std::string& content) {
        bfs::path p = temp_dir / name;
        std::ofstream(p.string()) << content;
        return fs::path(p.string());
    }
};

// Хеш-функций
BOOST_AUTO_TEST_SUITE(hash_tests)

BOOST_AUTO_TEST_CASE(crc32_basic) {
    CRC32Hash crc;
    const char* data = "test";
    BOOST_TEST(crc.calculate(data, 4) == crc.calculate(data, 4));
    BOOST_TEST(crc.calculate("a", 1) != crc.calculate("b", 1));
    BOOST_TEST(crc.name() == "crc32");
}

BOOST_AUTO_TEST_SUITE_END()

// LazyFile
BOOST_AUTO_TEST_SUITE(lazy_file_tests)

BOOST_FIXTURE_TEST_CASE(basic_reading, TempFileFixture) {
    auto path = create_file("test.txt", "Hello");
    CRC32Hash crc;

    LazyFile file(path, 2, &crc);

    BOOST_TEST(file.get_num_blocks() == 3); // "He" "ll" "o"
    BOOST_TEST(file.get_block_hash(0) != 0);
    BOOST_TEST(file.get_block_hash(0) == file.get_block_hash(0));
}

BOOST_FIXTURE_TEST_CASE(out_of_range, TempFileFixture) {
    auto path = create_file("test.txt", "Hi");
    CRC32Hash crc;

    LazyFile file(path, 1024, &crc);
    BOOST_TEST(file.get_num_blocks() == 1);
    BOOST_TEST(file.get_block_hash(999) == 0);
}

BOOST_AUTO_TEST_SUITE_END()

// Поиск дубликатов
BOOST_AUTO_TEST_SUITE(duplicate_finder_tests)

BOOST_FIXTURE_TEST_CASE(find_simple_duplicates, TempFileFixture) {
    auto f1 = create_file("a.txt", "content");
    auto f2 = create_file("b.txt", "content");
    auto f3 = create_file("c.txt", "different");

    CRC32Hash crc;
    std::map<uintmax_t, std::vector<FileInfo>> files;

    for (auto& p : { f1, f2, f3 }) {
        uintmax_t sz = fs::file_size(p);
        auto lf = std::make_shared<LazyFile>(p, 1024, &crc);
        files[sz].emplace_back(p, sz, lf);
    }

    size_t comparisons = 0, total = 0;
    auto groups = DuplicateFinder::find_duplicates(files, comparisons, total);

    BOOST_TEST(groups.size() == 1);
    BOOST_TEST(groups[0].size() == 2);
    BOOST_TEST(total == 3);
}

BOOST_FIXTURE_TEST_CASE(no_duplicates, TempFileFixture) {
    auto f1 = create_file("1.txt", "one");
    auto f2 = create_file("2.txt", "two");
    auto f3 = create_file("3.txt", "three");

    CRC32Hash crc;
    std::map<uintmax_t, std::vector<FileInfo>> files;

    for (auto& p : { f1, f2, f3 }) {
        uintmax_t sz = fs::file_size(p);
        auto lf = std::make_shared<LazyFile>(p, 1024, &crc);
        files[sz].emplace_back(p, sz, lf);
    }

    size_t comparisons = 0, total = 0;
    auto groups = DuplicateFinder::find_duplicates(files, comparisons, total);

    BOOST_TEST(groups.empty());
}

BOOST_FIXTURE_TEST_CASE(multiple_groups, TempFileFixture) {
    auto g1a = create_file("g1a.txt", "group1");
    auto g1b = create_file("g1b.txt", "group1");
    auto g2a = create_file("g2a.txt", "group2");
    auto g2b = create_file("g2b.txt", "group2");

    CRC32Hash crc;
    std::map<uintmax_t, std::vector<FileInfo>> files;

    for (auto& p : { g1a, g1b, g2a, g2b }) {
        uintmax_t sz = fs::file_size(p);
        auto lf = std::make_shared<LazyFile>(p, 1024, &crc);
        files[sz].emplace_back(p, sz, lf);
    }

    size_t comparisons = 0, total = 0;
    auto groups = DuplicateFinder::find_duplicates(files, comparisons, total);

    BOOST_TEST(groups.size() == 2);
    for (const auto& g : groups) {
        BOOST_TEST(g.size() == 2);
    }
}

BOOST_FIXTURE_TEST_CASE(different_sizes, TempFileFixture) {
    auto small = create_file("small.txt", "123");
    auto large = create_file("large.txt", "12345");

    CRC32Hash crc;
    std::map<uintmax_t, std::vector<FileInfo>> files;

    for (auto& p : { small, large }) {
        uintmax_t sz = fs::file_size(p);
        auto lf = std::make_shared<LazyFile>(p, 1024, &crc);
        files[sz].emplace_back(p, sz, lf);
    }

    size_t comparisons = 0, total = 0;
    auto groups = DuplicateFinder::find_duplicates(files, comparisons, total);

    BOOST_TEST(groups.empty());
}

BOOST_AUTO_TEST_SUITE_END()