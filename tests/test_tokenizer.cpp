#include "tokenizer.hpp"
#include <gtest/gtest.h>
#include <string>
#include <vector>

using search_lib::tokenize;
using search_lib::tokenize;
using Tokens = std::vector<std::string>;

TEST(Tokenize, SplitsPunctuationAndLowercases) {
    EXPECT_EQ(tokenize("Self-defined, isn't it?"), (Tokens{"self", "defined", "isnt", "it"}));
}

TEST(Tokenize, ContractionsGiveSingleToken) {
    EXPECT_EQ(tokenize("isn't don't you're cat's"), (Tokens{"isnt", "dont", "youre", "cats"}));
}

TEST(Tokenize, ApostropheDoesNotSplitWord) {
    EXPECT_EQ(tokenize("rock'n'roll"), (Tokens{"rocknroll"}));
    EXPECT_EQ(tokenize("'hello'"), (Tokens{"hello"}));
}

TEST(Tokenize, ApostropheAloneProducesNoTokens) {
    EXPECT_TRUE(tokenize("' '' ' ").empty());
}

TEST(Tokenize, IsCaseInsensitive) {
    EXPECT_EQ(tokenize("Cat CAT cat"), (Tokens{"cat", "cat", "cat"}));
}

TEST(Tokenize, DigitsAreTokenCharacters) {
    EXPECT_EQ(tokenize("abc123 42 x9"), (Tokens{"abc123", "42", "x9"}));
}

TEST(Tokenize, AnyOtherAsciiSymbolIsSeparator) {
    EXPECT_EQ(tokenize("a.b,c!d?e-f_g(h)\"i\"\tj\nk"), (Tokens{"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k"}));
}

TEST(Tokenize, EmptyTextAndSeparatorsOnlyGiveNoTokens) {
    EXPECT_TRUE(tokenize("").empty());
    EXPECT_TRUE(tokenize(" ,.!? -- ").empty());
}

TEST(Tokenize, KeepsRepeatedWords) {
    EXPECT_EQ(tokenize("cat cat dog cat"), (Tokens{"cat", "cat", "dog", "cat"}));
}

TEST(Tokenize, NonAsciiBytesAreSeparators) {
    EXPECT_EQ(tokenize("caf\xC3\xA9 ok"), (Tokens{"caf", "ok"}));
}

TEST(TokenizeQuery, RemovesRepeatedWordsKeepingFirstOccurrenceOrder) {
    EXPECT_EQ(tokenize("Cat cat MILK cat milk"), (Tokens{"cat", "milk"}));
}

TEST(TokenizeQuery, UsesSameRulesAsTokenize) {
    EXPECT_EQ(tokenize("Don't dont DON'T"), (Tokens{"dont"}));
    EXPECT_EQ(tokenize("Self-defined, isn't it?"), (Tokens{"self", "defined", "isnt", "it"}));
}

TEST(TokenizeQuery, EmptyQueryGivesNoTokens) {
    EXPECT_TRUE(tokenize("").empty());
    EXPECT_TRUE(tokenize("?!").empty());
}