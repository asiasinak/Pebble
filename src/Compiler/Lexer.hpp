#pragma once

#include <vector>
#include <string>
#include <cstddef>
#include <string_view>
#include <optional>

#include "Token.hpp"

//Error mapper struct
struct LexerError{
    TOKEN_POSITION error_position;
    std::string error_message;
};

class Lexer{
    
    private:
        std::size_t current{0};
        TOKEN_POSITION position{1,1};
    
        std::vector<LexerError> errors;

        //Error display helper method
        void report_error(TOKEN_POSITION , std::string_view);

        std::vector<Token> tokens;
        std::string_view source_code;

        bool is_at_end() const;
        char peek() const;
        char advance();
        bool match(char);
        void skip_whitespace();
        char peek_next() const;
        char peek_next_next() const;

        std::optional<Token> scan_identifier();
        std::optional<Token> scan_number();
        std::optional<Token> scan_string();
        std::optional<Token> scan_char();
        std::optional<Token> scan_operator();
        std::optional<Token> scan_directive();
        std::optional<Token> scan_delimiter();
        std::optional<Token> scan_comment();

        std::optional<Token> determine_scanner(char);

    public:
        

        const std::vector<LexerError>& get_errors() const;
        Lexer(std::string_view);
        std::vector<Token> tokenize();
};