#ifndef AST_NODE_H
#define AST_NODE_H

#include <vector>
#include <string>
#include <memory>
#include <rkshell/types/tokens.h>

enum class AstNodeType
{
    COMMAND,     // argv + redirects
    PIPELINE,    // left | right
    AND,         // left && right
    OR,          // left || right
    SEMICOLON,   // left ; right
    BACKGROUND,  // left &
};

struct redirection
{
    TokenType kind;              // REDIRECT_IN / REDIRECT_OUT / REDIRECT_APPEND
    std::string target;
    int fd = -1;                 // -1 = default (0 for <, 1 for > / >>)
};

struct AstNode{
    AstNodeType node_type; // Storing token type, to perform the type of operation
    std::vector<std::string> word_args;
    std::vector<redirection> redirects;
    std::unique_ptr<AstNode> left;
    std::unique_ptr<AstNode> right;
};


#endif