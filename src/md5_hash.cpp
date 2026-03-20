#include <boost/uuid/detail/md5.hpp>
#include <cstring>
#include <vector>

#include "md5_hash.h"

HashType MD5Hash::calculate(const char* data, size_t size) {
    boost::uuids::detail::md5 md5;
    md5.process_bytes(data, size);
    boost::uuids::detail::md5::digest_type digest;
    md5.get_digest(digest);

    // Уменьшение коллизий
    HashType result = 0;
    const uint32_t* digest32 = reinterpret_cast<const uint32_t*>(&digest);
    for (size_t i = 0; i < sizeof(digest) / sizeof(uint32_t); ++i) {
        result ^= digest32[i];
    }
    return result;
}

std::string MD5Hash::name() const {
    return "md5";
}