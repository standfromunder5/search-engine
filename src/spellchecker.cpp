#include "spellchecker.hpp"
#include "tokenizer.hpp"
#include <rapidfuzz/distance/Levenshtein.hpp>
#include <unordered_set>
#include <utility>

namespace search_lib {
namespace {
    std::size_t lev_dist(const std::string& a, const std::string& b) {
        const auto distance = rapidfuzz::levenshtein_distance(a, b);
        return static_cast<std::size_t>(distance);
    }
    std::size_t dif(const std::string& a, const std::string& b) {
        return a.size() > b.size()? a.size() - b.size() : b.size() - a.size();
    }
}

const std::string* find_nearest(const std::unordered_map<std::string, std::size_t>& dictionary, const std::string& token) {
    const std::string* best = nullptr;
    std::size_t best_distance = 2;
    std::size_t best_count = 0;
    for (const auto& [word, count]: dictionary) {
        if (dif(token, word) > best_distance) continue;
        const std::size_t distance = lev_dist(token, word);
        if (distance > best_distance) continue;
        if (best == nullptr || (distance < best_distance || count > best_count)) {
            best = &word;
            best_distance = distance;
            best_count = count;
        }
    }
    return best;
}

SpellChecker::SpellChecker(const std::vector<Document>& documents) {
    for (const auto& document: documents) {
        for (auto& token : tokenize(document.get_content())) {
            ++dict[std::move(token)];
        }
    }
}

Result SpellChecker::check(const std::vector<std::string>& query_tokens) const {
    Result result;
    std::unordered_set<std::string> seen;
    for (const auto& token : query_tokens) {
        if (dict.count(token) != 0) {
            if (seen.insert(token).second) {
                result.tokens.push_back(token);
            }
        } else if (const std::string* nearest = find_nearest(dict, token)) {
            result.changes.push_back({token, *nearest});
            if (seen.insert(token).second) {
                result.tokens.push_back(*nearest);
            }
        } else {
            result.changes.push_back({token, "EMPTY1234"});
        }
    }
    return result;
}

std::size_t SpellChecker::frequency(const std::string& token) const {
    const auto it = dict.find(token);
    return it == dict.end()? 0:it->second;
}

}