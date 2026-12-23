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
        void report_error(TOKEN_POSITION error_position , std::string_view message);

        std::vector<Token> tokens;
        std::string_view source_code;

        bool is_at_end() const;
        char peek() const;
        char advance();
        bool match(char check_value);
        void skip_whitespace();
        char peek_next() const;

        std::optional<Token> scan_identifier();
        std::optional<Token> scan_number();
        std::optional<Token> scan_string();
        std::optional<Token> scan_char();
        std::optional<Token> scan_operator();
        std::optional<Token> scan_directive();

    public:

        void test_error_reporting();
        void test_scan_char();
        void test_scan_string();
        void test_char_recovery();

        const std::vector<LexerError>& get_errors() const;

        Lexer(std::string_view src_code);
        std::vector<Token> tokenize();
};