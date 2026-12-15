#ifndef PARSER_H
#define PARSER_H

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <rkshell/types/ast_node.h>
#include <rkshell/types/tokens.h>

namespace rkshell
{
    class ParseError : public std::runtime_error
    {
    public:
        using std::runtime_error::runtime_error;
    };

    // Recursive-descent parser for:
    //   Expression       -> AND_OR_LIST BACKGROUND_OPT
    //   AND_OR_LIST      -> PIPELINE AND_OR_REST
    //   AND_OR_REST      -> (AND | OR) PIPELINE AND_OR_REST | ε
    //   PIPELINE         -> COMMAND PIPELINE_REST
    //   PIPELINE_REST    -> PIPE COMMAND PIPELINE_REST | ε
    //   COMMAND          -> COMMAND_ELEMENT+            (at least one element)
    //   COMMAND_ELEMENT  -> WORD | REDIRECT_IN WORD | REDIRECT_OUT WORD | REDIRECT_APPEND WORD
    class Parser
    {
    public:
        // Returns nullptr for empty input. Throws ParseError on invalid input.
        [[nodiscard]] std::unique_ptr<AstNode> parse_ast(std::vector<Token> tokens_list);

    private:
        std::vector<Token> tokens_;
        std::size_t pos_ = 0;

        // Grammar rules
        std::unique_ptr<AstNode> parse_and_or_list();
        std::unique_ptr<AstNode> parse_and_or_rest(std::unique_ptr<AstNode> left);
        std::unique_ptr<AstNode> parse_pipeline();
        std::unique_ptr<AstNode> parse_pipeline_rest(std::unique_ptr<AstNode> left);
        std::unique_ptr<AstNode> parse_command();
        std::unique_ptr<AstNode> parse_command_elements();
        bool parse_background_opt();

        // Token-stream helpers
        [[nodiscard]] bool at_end() const noexcept;
        [[nodiscard]] const Token* peek() const noexcept;
        const Token& consume();
        bool match(TokenType type);
        [[nodiscard]] static bool is_redirect(TokenType type) noexcept;
        [[nodiscard]] static std::unique_ptr<AstNode> make_binary(
            AstNodeType type,
            std::unique_ptr<AstNode> left,
            std::unique_ptr<AstNode> right);
    };
}

#endif
