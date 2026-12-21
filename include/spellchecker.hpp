#pragma once
#include "document.hpp"
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace search_lib {

struct Change {
    std::string original;
    std::optional<std::string> corrected;
};

struct Result {
    std::vector<std::string> tokens;
    std::vector<std::pair<std::string, std::string>> changes;
};

class SpellChecker {
public:
    explicit SpellChecker(const std::vector<Document>& documents);
    Result check(const std::vector<std::string>& query_tokens) const;
private:
    std::unordered_map<std::string, std::size_t> dict;
};

}