#ifndef tokens_h
#define tokens_h

#include <string>

enum class TokenType
{
    WORD,
    PIPE,
    AND,
    OR,
    BACKGROUND,
    SEMICOLON,
    REDIRECT_IN,
    REDIRECT_OUT,
    REDIRECT_APPEND
};

enum class QuoteState
{
    NORMAL,
    SINGLE_QUOTED,
    DOUBLE_QUOTED
};

class Token
{
    TokenType type;
    std::string value;
    QuoteState quotestate = QuoteState::NORMAL;
 
    public:
        Token(TokenType type, std::string value)
        {
            this->type = type;
            this->value = value;
        }

        Token(TokenType type, std::string value, QuoteState quote_state)
        {
            this->type = type;
            this->value = value;
            this->quotestate = quote_state;
        }

        Token(TokenType type)
        {
            this->type = type;
            this->value = "";
        }

        TokenType get_type() const
        {
            return this->type;
        }

        const std::string& get_value() const
        {
            return this->value;
        }

};


#endif