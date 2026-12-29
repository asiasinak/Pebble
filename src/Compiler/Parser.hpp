#pragma once

#include <vector>
#include <string>
#include <string_view>
#include <memory>
#include <cstddef>
#include <optional>
#include <cassert>

#include "Token.hpp"
#include "CST.hpp"

struct ParserError{
    TOKEN_POSITION error_position;
    std::string error_message;
};

struct DeclarationModifiers{
    bool is_static = false;
    bool is_constant = false;
};

class Parser{
private:
    // Parser state
    std::vector<Token> tokens;
    std::size_t current{0};

    // Error collection
    std::vector<ParserError> errors;

    void report_error(TOKEN_POSITION, std::string_view);

    // Token navigation
    bool is_at_end() const;
    void synchronize();

    const Token& peek() const;
    const Token& peek_previous() const;
    const Token& peek_next() const;

    const Token& advance();

    template<typename T>
    bool check_type(std::optional<T> expected = std::nullopt) const;

    template<typename T>
    bool check_type(const Token& , std::optional<T> expected = std::nullopt) const;    
    
    template<typename T>
    bool match_type(std::optional<T> expected = std::nullopt);

    template<typename T>
    std::optional<std::reference_wrapper<const Token>> consume_token(
        std::optional<T>,
        std::string_view
    );

    // Local parsers
    std::unique_ptr<CSTNode> parse_global_block();
    std::unique_ptr<CSTNode> parse_variable_declaration(DeclarationModifiers&);
    std::unique_ptr<CSTNode> parse_function_declaration(DeclarationModifiers&);

    // Grammar parsing
    std::unique_ptr<CSTNode> parse_program();
    std::unique_ptr<CSTNode> parse_declaration();
    std::unique_ptr<CSTNode> parse_statement();
    std::unique_ptr<CSTNode> parse_block();
    

    // Pratt expression parser
    std::unique_ptr<CSTNode> parse_expression(int);
    std::unique_ptr<CSTNode> parse_prefix_expression();

public:
    explicit Parser(std::vector<Token>);

    std::unique_ptr<CSTNode> parse();

    const std::vector<ParserError>& get_errors() const;
};
