#ifndef tokenize_h

#define tokenize_h

#include <string>
#include <vector>
#include "types/tokens.h"

namespace rkshell
{

    class Tokenizer
    {
        public:
            std::vector<Token> tokenize(std::string command);

    };

};



#endif