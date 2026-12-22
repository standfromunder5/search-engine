#pragma once
#include "document.hpp"
#include "relevance.hpp"
#include <optional>
#include <string>
#include <vector>

namespace search_lib {
struct doc_relevance {
    const Document* document = nullptr;
    Relevance relevance;
};
std::vector<doc_relevance> rank_documents(const std::vector<Document>& documents, const std::vector<std::string>& query_tokens, std::optional<std::size_t> top = std::nullopt);
}