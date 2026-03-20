#ifndef MASK_MATCHER_H
#define MASK_MATCHER_H

#include <string>
#include <vector>

bool matches_mask(const std::string& filename, const std::vector<std::string>& masks);

#endif // MASK_MATCHER_H