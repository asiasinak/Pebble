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

        bool is_at_end() const;
        char peek() const;
        char advance();
        bool match(char check_value);
        void skip_whitespace();
        char peek_next() const;


        Token scan_identifier();
        Token scan_number();
        Token scan_string();
        Token scan_char();
        Token scan_operator();
        Token scan_directive();

    public:
        
        
        Lexer(std::string_view src_code);
        std::vector<Token> tokenize();
};