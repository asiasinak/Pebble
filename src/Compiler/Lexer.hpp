#pragma once

#include <vector>
#include <cstddef>
#include <string_view>

#include "Token.hpp"

class Lexer{
    
    private:
        std::size_t current{0};        
        TOKEN_POSITION position{1,1};
        
        std::vector<Token> tokens;
        std::string_view source_code;

        bool is_at_end();

        char peek();

        char advance();

        bool match(char check_value);

        void skip_whitespace();

    public:
        


        Lexer(std::string_view text);
        std::vector<Token> tokenize();
};