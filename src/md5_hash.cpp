#include "md5_hash.h"
#include <boost/uuid/detail/md5.hpp>
#include <cstring>

HashType MD5Hash::calculate(const char* data, size_t size) {
    boost::uuids::detail::md5 md5;
    md5.process_bytes(data, size);
    boost::uuids::detail::md5::digest_type digest;
    md5.get_digest(digest);

    // Берем первые 4 байта для получения 32-битного хеша
    HashType result = 0;
    std::memcpy(&result, &digest, sizeof(HashType));
    return result;
}

std::string MD5Hash::name() const {
    return "md5";
}