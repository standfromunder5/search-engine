#pragma once
#include "document.hpp"
#include <string>
#include <unordered_map>
#include <vector>

namespace search_lib {
struct Relevance {
    std::size_t total = 0;
    std::unordered_map<std::string, size_t> stat;
    std::size_t doc_tokens = 0;
};
Relevance count_relevance(const Document& document, const std::vector<std::string>& query);
}