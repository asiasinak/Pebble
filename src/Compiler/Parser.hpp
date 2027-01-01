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

enum class BindingPower : int{
    ASSIGNMENT = 10,
    LOGICAL_OR = 15,
    LOGICAL_AND = 20,
    BITWISE_OR = 25,
    BITWISE_XOR = 30,
    BITWISE_AND = 35,
    EQUALITY = 40,
    COMPARISON = 45,
    SHIFT = 50,
    ADDITIVE = 60,
    MULTIPLICATIVE = 70,
    PREFIX = 80,
    POSTFIX = 90,
    CALL_MEMBER_INDEX = 100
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

    const Token& peek(std::size_t offset = 0) const;
    const Token& peek_prev() const;

    const Token& advance();

    template<typename T>
    bool check_type(std::optional<T> expected = std::nullopt) const;

    template<typename T>
    bool check_type(const Token& , std::optional<T> expected = std::nullopt) const;    
    
    template<typename T>
    bool match_type(std::optional<T> expected = std::nullopt);

    template<typename T>
    std::optional<std::reference_wrapper<const Token>> consume_token(
        std::optional<T> expected = std::nullopt,
        std::string_view message = "Unknown error while parsing"
    );
    // Pratt parser helpers
    std::optional<BindingPower> get_bind_pwr(const Token& token) const;
    
    template<typename T , std::size_t n>
    std::optional<BindingPower> retrieve_binding_pwr(
        T op,
        const std::array<BindingPower, n> &lookup
    ) const;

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
    std::unique_ptr<CSTNode> parse_expression(BindingPower);
    std::unique_ptr<CSTNode> parse_prefix();

public:
    explicit Parser(std::vector<Token>);

    std::unique_ptr<CSTNode> parse();

    const std::vector<ParserError>& get_errors() const;
};
