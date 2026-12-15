#include <gtest/gtest.h>

#include <rkshell/tokenize.h>

#include <cstddef>
#include <string>
#include <vector>

namespace
{

    struct ExpectedToken
    {
        TokenType type;
        std::string value;
    };

    // Turns an enum into a readable name so failed tests are easier to read.
    const char* type_name(TokenType type)
    {
        switch (type)
        {
            case TokenType::WORD:            return "WORD";
            case TokenType::PIPE:            return "PIPE";
            case TokenType::AND:             return "AND";
            case TokenType::OR:              return "OR";
            case TokenType::BACKGROUND:      return "BACKGROUND";
            case TokenType::SEMICOLON:       return "SEMICOLON";
            case TokenType::REDIRECT_IN:     return "REDIRECT_IN";
            case TokenType::REDIRECT_OUT:    return "REDIRECT_OUT";
            case TokenType::REDIRECT_APPEND: return "REDIRECT_APPEND";
        }
        return "UNKNOWN";
    }

    // Small helper so each test can focus on the input and the expected output.
    void expect_tokens(const std::vector<Token>& actual,
                       const std::vector<ExpectedToken>& expected)
    {
        ASSERT_EQ(actual.size(), expected.size()) << "wrong number of tokens";

        for (std::size_t i = 0; i < expected.size(); ++i)
        {
            EXPECT_EQ(actual[i].get_type(), expected[i].type)
                << "type of token " << i << " (expected "
                << type_name(expected[i].type) << ")";
            EXPECT_EQ(actual[i].get_value(), expected[i].value)
                << "value of token " << i;
        }
    }

} // namespace


TEST(TokenizerTest, SplitsWordsOnWhitespace)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("ls -l /tmp"),
                  { { TokenType::WORD, "ls" },
                    { TokenType::WORD, "-l" },
                    { TokenType::WORD, "/tmp" } });
}

TEST(TokenizerTest, IgnoresExtraWhitespace)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("   ls    -l   "),
                  { { TokenType::WORD, "ls" },
                    { TokenType::WORD, "-l" } });
}

TEST(TokenizerTest, EmptyCommandProducesNoTokens)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize(""), {});
}

TEST(TokenizerTest, RecognizesPipe)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("ls | grep foo"),
                  { { TokenType::WORD, "ls" },
                    { TokenType::PIPE, "" },
                    { TokenType::WORD, "grep" },
                    { TokenType::WORD, "foo" } });
}

TEST(TokenizerTest, RecognizesLogicalOperators)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("a && b || c"),
                  { { TokenType::WORD, "a" },
                    { TokenType::AND, "" },
                    { TokenType::WORD, "b" },
                    { TokenType::OR, "" },
                    { TokenType::WORD, "c" } });
}

TEST(TokenizerTest, RecognizesOperatorsWithoutSpaces)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("a&&b|c"),
                  { { TokenType::WORD, "a" },
                    { TokenType::AND, "" },
                    { TokenType::WORD, "b" },
                    { TokenType::PIPE, "" },
                    { TokenType::WORD, "c" } });
}

TEST(TokenizerTest, RecognizesBackgroundAndSemicolon)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("sleep 1 & echo done; echo x"),
                  { { TokenType::WORD, "sleep" },
                    { TokenType::WORD, "1" },
                    { TokenType::BACKGROUND, "" },
                    { TokenType::WORD, "echo" },
                    { TokenType::WORD, "done" },
                    { TokenType::SEMICOLON, "" },
                    { TokenType::WORD, "echo" },
                    { TokenType::WORD, "x" } });
}

TEST(TokenizerTest, RecognizesRedirections)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("echo hi > out.txt"),
                  { { TokenType::WORD, "echo" },
                    { TokenType::WORD, "hi" },
                    { TokenType::REDIRECT_OUT, "" },
                    { TokenType::WORD, "out.txt" } });

    expect_tokens(tokenizer.tokenize("cat < in.txt"),
                  { { TokenType::WORD, "cat" },
                    { TokenType::REDIRECT_IN, "" },
                    { TokenType::WORD, "in.txt" } });

    expect_tokens(tokenizer.tokenize("echo hi >> out.txt"),
                  { { TokenType::WORD, "echo" },
                    { TokenType::WORD, "hi" },
                    { TokenType::REDIRECT_APPEND, "" },
                    { TokenType::WORD, "out.txt" } });
}

TEST(TokenizerTest, KeepsQuotedTextAsOneWord)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("echo \"hello world\""),
                  { { TokenType::WORD, "echo" },
                    { TokenType::WORD, "hello world" } });

    expect_tokens(tokenizer.tokenize("echo 'hello  world'"),
                  { { TokenType::WORD, "echo" },
                    { TokenType::WORD, "hello  world" } });
}

TEST(TokenizerTest, IgnoresOperatorsInsideQuotes)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("echo \"a | b && c\""),
                  { { TokenType::WORD, "echo" },
                 { TokenType::WORD, "a | b && c" } });
}

TEST(TokenizerTest, IgnoresSemicolonInsideQuotes)
{
    rkshell::Tokenizer tokenizer;

    expect_tokens(tokenizer.tokenize("echo 'a;b'"),
                  { { TokenType::WORD, "echo" },
                    { TokenType::WORD, "a;b" } });

    expect_tokens(tokenizer.tokenize("echo \"a;b\""),
                  { { TokenType::WORD, "echo" },
                    { TokenType::WORD, "a;b" } });
}

TEST(TokenizerTest, HandlesQuotesMidWord)
{
    rkshell::Tokenizer tokenizer;

    // Quotes opening in the middle of a word must still glue the quoted part
    // to the unquoted parts around it.
    expect_tokens(tokenizer.tokenize("echo a\"b c\"d"),
                  { { TokenType::WORD, "echo" },
                    { TokenType::WORD, "ab cd" } });
}

TEST(TokenizerTest, KeepsEmptyQuotedArgument)
{
    rkshell::Tokenizer tokenizer;

    // A shell passes an empty argv entry for "" and '', it does not drop it.
    expect_tokens(tokenizer.tokenize("echo \"\""),
                  { { TokenType::WORD, "echo" },
                    { TokenType::WORD, "" } });

    expect_tokens(tokenizer.tokenize("echo ''"),
                  { { TokenType::WORD, "echo" },
                    { TokenType::WORD, "" } });
}

