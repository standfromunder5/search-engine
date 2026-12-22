#pragma once
#include "ranking.hpp"
#include "spellchecker.hpp"
#include <ostream>
#include <string>
#include <vector>

namespace search_lib {
std::string format_percent(std::size_t part, std::size_t whole);
void print_spellcheck(std::ostream& out, const std::vector<std::pair<std::string, std::string>>& changes);
void print_docs(std::ostream& out, const std::vector<doc_relevance>& hits);
}