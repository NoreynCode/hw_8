#include <boost/crc.hpp>

#include "crc32_hash.h"

HashType CRC32Hash::calculate(const char* data, size_t size) {
    boost::crc_32_type result;
    result.process_bytes(data, size);
    return result.checksum();
}

std::string CRC32Hash::name() const {
    return "crc32";
}