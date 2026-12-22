#include "ranking.hpp"
#include <algorithm>
#include <utility>

namespace search_lib {

std::vector<doc_relevance> rank_documents(const std::vector<Document>& documents, const std::vector<std::string>& query_tokens, std::optional<std::size_t> top) {
    std::vector<doc_relevance> hits;
    for (const auto& document : documents) {
        Relevance relevance = count_relevance(document, query_tokens);
        if (relevance.total > 0) {
            hits.push_back({&document, std::move(relevance)});
        }
    }
    std::stable_sort(hits.begin(), hits.end(), [](const doc_relevance& a, const doc_relevance& b) {
        return a.relevance.total > b.relevance.total;
    });
    if (top && hits.size() > *top) {
        hits.erase(hits.begin() + static_cast<std::ptrdiff_t>(*top), hits.end());
    }
    return hits;
}

}