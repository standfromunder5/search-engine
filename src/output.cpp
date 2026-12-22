#include "output.hpp"

#include <filesystem>
#include <iomanip>
#include <locale>
#include <sstream>

namespace search_lib {

std::string format_percent(std::size_t a, std::size_t b) {
    const double percent = b == 0? 0.0 : 100.0 * static_cast<double>(a) / static_cast<double>(b);
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(2) << percent;
    return stream.str();
}

void print_spellcheck(std::ostream& out, const std::vector<std::pair<std::string, std::string>>& changes) {
    for (const auto& change: changes) {
        if (change.second != "EMPTY1234") {
            out << "corrected: " << change.first << " -> " << change.second << '\n';
        } else {
            out << "removed: " << change.first << '\n';
        }
    }
}

void print_docs(std::ostream& out, const std::vector<doc_relevance>& docs) {
    if (docs.empty()) {
        out << "no documents found\n";
        return;
    }
    std::size_t num = 1;
    for (const auto& d: docs) {
        const Document& document = *d.document;
        const Relevance& relevance = d.relevance;
        out << num << ". " << std::filesystem::path(document.get_path()).filename().string() << " - \"" << document.get_title() << "\"\n";
        bool first = true;
        for (const auto& st: relevance.stat) {
            if (!first) out << ", ";
            out << st.first << ": " << st.second;
            first = false;
        }
        out << '\n';
        out << "total: " << relevance.total << " of " << relevance.doc_tokens << " tokens (" << format_percent(relevance.total, relevance.doc_tokens) << "%)\n";
        ++num;
    }
}

}