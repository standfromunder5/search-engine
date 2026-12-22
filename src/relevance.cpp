#include "relevance.hpp"
#include "tokenizer.hpp"
#include <unordered_map>

namespace search_lib {
Relevance count_relevance(const Document& document, const std::vector<std::string>& query) {
    Relevance res;
    res.stat.reserve(query.size());

    std::unordered_map<std::string, std::size_t> pos;
    for (const auto& token: query) {
        if (pos.emplace(token, res.stat.size()).second) {
            res.stat.emplace_back(token, 0);
        }
    }
    const auto tokenized = tokenize(document.get_content());
    res.doc_tokens = tokenized.size();
    for (const auto& token: tokenized) {
        const auto it = pos.find(token);
        if (it != pos.end()) {
            ++res.stat[it->second].second;
            ++res.total;
        }
    }
    return res;
}
}