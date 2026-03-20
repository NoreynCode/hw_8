#include <boost/algorithm/string.hpp>

#include "mask_matcher.h"

bool matches_mask(const std::string& filename, const std::vector<std::string>& masks) {
    if (masks.empty()) return true;

    std::string lower_filename = filename;
    boost::algorithm::to_lower(lower_filename);

    for (const auto& mask : masks) {
        std::string lower_mask = mask;
        boost::algorithm::to_lower(lower_mask);

        if (lower_mask.find('*') != std::string::npos) {
            if (lower_mask.front() == '*' && lower_mask.back() == '*') {
                std::string middle = lower_mask.substr(1, lower_mask.length() - 2);
                if (lower_filename.find(middle) != std::string::npos) return true;
            }
            else if (lower_mask.front() == '*') {
                std::string suffix = lower_mask.substr(1);
                if (lower_filename.length() >= suffix.length() &&
                    lower_filename.substr(lower_filename.length() - suffix.length()) == suffix) {
                    return true;
                }
            }
            else if (lower_mask.back() == '*') {
                std::string prefix = lower_mask.substr(0, lower_mask.length() - 1);
                if (lower_filename.length() >= prefix.length() &&
                    lower_filename.substr(0, prefix.length()) == prefix) {
                    return true;
                }
            }
        }
        else if (lower_filename == lower_mask) {
            return true;
        }
    }
    return false;
}