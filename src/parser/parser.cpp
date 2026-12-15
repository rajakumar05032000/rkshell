#include <rkshell/parser.h>

#include <utility>

namespace rkshell
{
    std::unique_ptr<AstNode> Parser::parse_ast(std::vector<Token> tokens_list)
    {
        tokens_ = std::move(tokens_list);
        pos_ = 0;

        if (at_end())
            return nullptr;

        std::unique_ptr<AstNode> tree = parse_and_or_list();
        const bool is_background = parse_background_opt();

        if (!at_end())
            throw ParseError("unexpected token at position " + std::to_string(pos_));

        if (!is_background)
            return tree;

        auto bg_node = std::make_unique<AstNode>();
        bg_node->node_type = AstNodeType::BACKGROUND;
        bg_node->left = std::move(tree);
        return bg_node;
    }

    // ---------------------------------------------------------------
    // Grammar rules
    // ---------------------------------------------------------------

    // AND_OR_LIST -> PIPELINE AND_OR_REST
    std::unique_ptr<AstNode> Parser::parse_and_or_list()
    {
        std::unique_ptr<AstNode> pipeline = parse_pipeline();
        return parse_and_or_rest(std::move(pipeline));
    }

    // AND_OR_REST -> AND PIPELINE AND_OR_REST | OR PIPELINE AND_OR_REST | ε
    std::unique_ptr<AstNode> Parser::parse_and_or_rest(std::unique_ptr<AstNode> left)
    {
        const Token* token = peek();
        if (token == nullptr)
            return left;                                   // ε

        const TokenType type = token->get_type();
        if (type != TokenType::AND && type != TokenType::OR)
            return left;                                   // ε

        consume();                                         // AND / OR
        std::unique_ptr<AstNode> right = parse_pipeline();

        const AstNodeType node_type =
            (type == TokenType::AND) ? AstNodeType::AND : AstNodeType::OR;

        return parse_and_or_rest(make_binary(node_type, std::move(left), std::move(right)));
    }

    // PIPELINE -> COMMAND PIPELINE_REST
    std::unique_ptr<AstNode> Parser::parse_pipeline()
    {
        std::unique_ptr<AstNode> command = parse_command();
        return parse_pipeline_rest(std::move(command));
    }

    // PIPELINE_REST -> PIPE COMMAND PIPELINE_REST | ε
    std::unique_ptr<AstNode> Parser::parse_pipeline_rest(std::unique_ptr<AstNode> left)
    {
        if (!match(TokenType::PIPE))
            return left;                                   // ε

        std::unique_ptr<AstNode> right = parse_command();
        return parse_pipeline_rest(
            make_binary(AstNodeType::PIPELINE, std::move(left), std::move(right)));
    }

    // COMMAND -> COMMAND_ELEMENT+
    std::unique_ptr<AstNode> Parser::parse_command()
    {
        std::unique_ptr<AstNode> command = parse_command_elements();
        if (command->word_args.empty() && command->redirects.empty())
            throw ParseError("expected a command at position " + std::to_string(pos_));
        return command;
    }

    // COMMAND_ELEMENTS -> COMMAND_ELEMENT COMMAND_ELEMENTS | ε
    std::unique_ptr<AstNode> Parser::parse_command_elements()
    {
        auto node = std::make_unique<AstNode>();
        node->node_type = AstNodeType::COMMAND;

        while (const Token* current = peek())
        {
            const TokenType type = current->get_type();

            if (type == TokenType::WORD)
            {
                node->word_args.push_back(current->get_value());
                consume();
            }
            else if (is_redirect(type))
            {
                consume();                                 // the operator

                const Token* target = peek();
                if (target == nullptr || target->get_type() != TokenType::WORD)
                    throw ParseError("expected a file name after redirection at position " +
                                     std::to_string(pos_));

                node->redirects.emplace_back();
                auto& redir  = node->redirects.back();
                redir.kind   = type;
                redir.target = target->get_value();
                redir.fd     = (type == TokenType::REDIRECT_IN) ? 0 : 1;

                consume();                                 // the target
            }
            else
            {
                break;  // PIPE, AND, OR, BACKGROUND: not part of a command
            }
        }
        return node;
    }

    // BACKGROUND_OPT -> BACKGROUND_TOK | ε
    bool Parser::parse_background_opt()
    {
        return match(TokenType::BACKGROUND);
    }

    // ---------------------------------------------------------------
    // Token-stream helpers
    // ---------------------------------------------------------------

    bool Parser::at_end() const noexcept
    {
        return pos_ >= tokens_.size();
    }

    const Token* Parser::peek() const noexcept
    {
        return at_end() ? nullptr : &tokens_[pos_];
    }

    const Token& Parser::consume()
    {
        if (at_end())
            throw ParseError("unexpected end of input");
        return tokens_[pos_++];
    }

    // Consumes the next token only if it has the given type.
    bool Parser::match(TokenType type)
    {
        const Token* token = peek();
        if (token == nullptr || token->get_type() != type)
            return false;
        ++pos_;
        return true;
    }

    bool Parser::is_redirect(TokenType type) noexcept
    {
        return type == TokenType::REDIRECT_IN  ||
               type == TokenType::REDIRECT_OUT ||
               type == TokenType::REDIRECT_APPEND;
    }

    std::unique_ptr<AstNode> Parser::make_binary(
        AstNodeType type,
        std::unique_ptr<AstNode> left,
        std::unique_ptr<AstNode> right)
    {
        auto node = std::make_unique<AstNode>();
        node->node_type = type;
        node->left = std::move(left);
        node->right = std::move(right);
        return node;
    }
}
