#include <iostream>
#include <string>
#include <vector>
#include <rkshell/tokenize.h>


namespace
{
    const char* token_type_name(TokenType type)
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

    void debug_print_tokens1(const std::string& command, const std::vector<Token>& tokens)
    {
        std::cerr << "[tokenize] input:  \"" << command << "\"\n";
        std::cerr << "[tokenize] output: " << tokens.size() << " token(s)\n";

        for (std::size_t i = 0; i < tokens.size(); ++i)
        {
            std::cerr << "  [" << i << "] " << token_type_name(tokens[i].get_type());
            if (!tokens[i].get_value().empty())
                std::cerr << " \"" << tokens[i].get_value() << "\"";
            std::cerr << "\n";
        }
    }
}


namespace rkshell
{


    std::vector<Token> Tokenizer::tokenize(std::string command)
    {
        std::vector<Token> token_list;
        std::string buffer = "";
        int command_length = command.size();
        QuoteState current_quote_state = QuoteState::NORMAL;
        int pos = 0;
        QuoteState quoted_token_state = QuoteState::NORMAL;

        auto flush = [&buffer, &token_list, &quoted_token_state](){ 
            if(quoted_token_state == QuoteState::NORMAL && buffer.empty()) return;
            token_list.push_back(Token(TokenType::WORD, buffer, quoted_token_state));
            quoted_token_state = QuoteState::NORMAL;
            buffer.clear();
        };

        auto quoted = [&current_quote_state](){
            if(current_quote_state == QuoteState::DOUBLE_QUOTED || current_quote_state == QuoteState::SINGLE_QUOTED)
                return true;
            return false;
        };

        while(pos < command_length)
        {
            char current = command[pos];
            char next_char = pos + 1 < command_length ? command[pos + 1] : ' ';
            switch(current)
            {
                //single quote
                case '\'':  if(current_quote_state == QuoteState::NORMAL)
                            {
                                current_quote_state = QuoteState::SINGLE_QUOTED;
                                quoted_token_state = QuoteState::SINGLE_QUOTED;
                            }
                            else if(current_quote_state == QuoteState::SINGLE_QUOTED)
                                current_quote_state = QuoteState::NORMAL; 
                            break;
                // double quotes
                case '\"':  if(current_quote_state == QuoteState::NORMAL)
                            {
                                current_quote_state = QuoteState::DOUBLE_QUOTED;
                                quoted_token_state = QuoteState::DOUBLE_QUOTED;
                            }
                            else if(current_quote_state == QuoteState::DOUBLE_QUOTED)
                                current_quote_state = QuoteState::NORMAL; 
                            break;
                case '|' :  if(quoted())
                            {
                                buffer += current;
                                break;
                            }
                            else if(next_char != '|')
                            {
                                flush();
                                token_list.push_back(Token(TokenType::PIPE));
                            }
                            else 
                            {
                                flush();
                                token_list.push_back(Token(TokenType::OR));
                                pos++;
                            }
                                
                            break;
                case '&' : if(quoted())
                            {
                                buffer += current;
                                break;
                            }
                            else if(next_char != '&')
                            {
                                flush();
                                token_list.push_back(Token(TokenType::BACKGROUND));
                            }
                            else
                            {
                                flush();
                                token_list.push_back(Token(TokenType::AND));
                                pos++;
                            }
                            break;
                case '>' : if(quoted())
                            {
                                buffer += current;
                                break;
                            }
                            else if(next_char != '>')
                            {
                                flush();
                                token_list.push_back(Token(TokenType::REDIRECT_OUT));
                            }
                            else 
                            {
                                flush();
                                token_list.push_back(Token(TokenType::REDIRECT_APPEND));
                                pos++;
                            }
                            break;
                case '<' : if(quoted())
                            {
                                buffer += current;
                                break;
                            }
                            else
                            {
                                flush();
                                token_list.push_back(Token(TokenType::REDIRECT_IN));
                                break;
                            }
                case ';' :  if(quoted())
                            {
                                buffer += current;
                                break;
                            }
                            else
                            {
                                flush();
                                token_list.push_back(Token(TokenType::SEMICOLON));
                                break;
                            }
                default : if(current_quote_state == QuoteState::NORMAL && isspace(current))
                            flush();
                          else //either quoted space or token chars
                            buffer += current;
            }
            pos++;
        }
        flush();
        debug_print_tokens1(command, token_list);
        return token_list;
    }


    
    
};
