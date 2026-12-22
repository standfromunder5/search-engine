#include "relevance.hpp"
#include "tokenizer.hpp"
#include <unordered_map>

namespace search_lib {
Relevance count_relevance(const Document& document, const std::vector<std::string>& query) {
    Relevance res;
    res.stat.reserve(query.size());
    const auto tokenized = tokenize(document.get_content());
    res.doc_tokens = tokenized.size();
    for (const auto& token: tokenized) {
        res.stat[token]++;
        res.total++;
    }
    return res;
}
}