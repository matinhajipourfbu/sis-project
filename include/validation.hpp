#pragma once
#include <algorithm>
#include <cctype>
#include <limits>
#include <stdexcept>
#include <string>

inline int parse_id(const std::string& value) {
    if (value.empty() || !std::all_of(value.begin(), value.end(),
            [](unsigned char ch) { return std::isdigit(ch); }))
        throw std::invalid_argument("ID must be a positive integer");
    try {
        const long long id = std::stoll(value);
        if (id <= 0 || id > std::numeric_limits<int>::max())
            throw std::invalid_argument("ID out of range");
        return static_cast<int>(id);
    } catch (const std::out_of_range&) {
        throw std::invalid_argument("ID out of range");
    }
}

inline bool valid_text(const std::string& value) {
    return !value.empty() && value.size() <= 100 &&
        std::any_of(value.begin(), value.end(), [](unsigned char ch) {
            return !std::isspace(ch);
        }) &&
        std::none_of(value.begin(), value.end(), [](unsigned char ch) {
            return std::iscntrl(ch);
        });
}

inline bool valid_email(const std::string& value) {
    if (value.empty() || value.size() > 254 ||
        std::any_of(value.begin(), value.end(), [](unsigned char ch) {
            return std::isspace(ch) || std::iscntrl(ch);
        })) return false;
    const auto at = value.find('@');
    if (at == std::string::npos || at == 0 || at != value.rfind('@')) return false;
    const auto dot = value.find('.', at + 1);
    return dot != std::string::npos && dot > at + 1 && dot + 1 < value.size()
        && value.back() != '.';
}
