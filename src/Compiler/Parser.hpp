#pragma once

#include <vector>
#include <string>
#include <string_view>
#include <memory>
#include <cstddef>
#include <optional>
#include <cassert>
#include <functional>

#include "Token.hpp"
#include "CST.hpp"

struct ParserError{
    TOKEN_POSITION error_position;
    std::string error_message;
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

    const Token& peek() const;
    const Token& previous() const;

    const Token& advance();

    bool check_keyword(Keyword) const;
    bool check_delimiter(Delimiter) const;

    bool match_keyword(Keyword);
    bool match_delimiter(Delimiter);

    std::optional<std::reference_wrapper<const Token>> consume_keyword(
        Keyword,
        std::string_view
    );

    std::optional<std::reference_wrapper<const Token>> consume_delimiter(
        Delimiter,
        std::string_view
    );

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
