#include "document-reader.hpp"
#include "output.hpp"
#include "ranking.hpp"
#include "spellchecker.hpp"
#include "tokenizer.hpp"
#include <filesystem>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

int main(int argc, char** argv) {
    using namespace search_lib;
    try {
        std::vector<std::filesystem::path> files;
        std::optional<std::string> query;
        std::optional<std::size_t> top;
        bool top_given = false;
        std::string command;
        for (int i = 1; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg.rfind("--", 0) == 0) {
                if (arg != "--docs" && arg != "--query" && arg != "--top") {
                    throw std::invalid_argument("unknown argument: " + arg);
                }
                command = arg;
                if (arg == "--top") top_given = true;
            } else if (command == "--docs") {
                files.emplace_back(arg);
            } else if (command == "--query" && !query) {
                query = arg;
            } else if (command == "--top" && !top) {
                top = std::stoi(arg);
                if (top <= 0) {
                    throw std::invalid_argument("unknown argument: " + arg);
                }
            } else {
                throw std::invalid_argument("unknown argument: " + arg);
            }
        }
        if (files.empty()) throw std::invalid_argument("--docs requires a file");
        if (!query) throw std::invalid_argument("--query requires a value");
        if (top_given && !top) throw std::invalid_argument("--top requires a value");

        const ReaderReg registry;
        const std::vector<Document> documents = read_docs(files, registry);
        const SpellChecker spell_checker(documents);
        const Result checked = spell_checker.check(tokenize(*query));
        const std::vector<doc_relevance> hits = rank_documents(documents, checked.tokens, top);
        print_spellcheck(std::cout, checked.changes);
        print_docs(std::cout, hits);
        return 0;
    } catch (const std::invalid_argument& e) {
        std::cerr << "error: " << e.what() << '\n' << "command: search --docs <file> [<file> ...] --query \"<query>\" [--top K]" << '\n';
        return 2;
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}