#include "mask_matcher.h"
#include <boost/algorithm/string.hpp>

bool matchesMask(const std::string& filename, const std::vector<std::string>& masks) {
    if (masks.empty()) return true;

    std::string lowerFilename = filename;
    boost::algorithm::to_lower(lowerFilename);

    for (const auto& mask : masks) {
        std::string lowerMask = mask;
        boost::algorithm::to_lower(lowerMask);

        // Простая поддержка * в начале или конце
        if (lowerMask.find('*') != std::string::npos) {
            if (lowerMask.front() == '*' && lowerMask.back() == '*') {
                // *something*
                std::string middle = lowerMask.substr(1, lowerMask.length() - 2);
                if (lowerFilename.find(middle) != std::string::npos) return true;
            }
            else if (lowerMask.front() == '*') {
                // *something
                std::string suffix = lowerMask.substr(1);
                if (lowerFilename.length() >= suffix.length() &&
                    lowerFilename.substr(lowerFilename.length() - suffix.length()) == suffix) {
                    return true;
                }
            }
            else if (lowerMask.back() == '*') {
                // something*
                std::string prefix = lowerMask.substr(0, lowerMask.length() - 1);
                if (lowerFilename.length() >= prefix.length() &&
                    lowerFilename.substr(0, prefix.length()) == prefix) {
                    return true;
                }
            }
        }
        else if (lowerFilename == lowerMask) {
            return true;
        }
    }
    return false;
}