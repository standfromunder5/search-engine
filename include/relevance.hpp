#pragma once
#include "document.hpp"
#include <string>
#include <vector>

namespace search_lib {
struct Relevance {
    std::size_t total = 0;
    std::vector<std::pair<std::string, std::size_t>> stat;
    std::size_t doc_tokens = 0;
};
Relevance count_relevance(const Document& document, const std::vector<std::string>& query);
}