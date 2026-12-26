#ifndef CST_MACRO
#define CST_MACRO

#include <optional>
#include <vector>
#include <memory>
#include <utility>
#include "Token.hpp"


enum class CSTNodeType{

    // Root
    PROGRAM,

    // Import declarations
    IMPORT_DECLARATION,
    MULTI_IMPORT_DECLARATION,
    IMPORTED_PACKAGE,
    IMPORTED_PACKAGE_LIST,

    // Type declarations
    CLASS_DECLARATION,
    INTERFACE_DECLARATION,
    FUNCTIONAL_INTERFACE_DECLARATION,

    // Inheritance and implementation
    INHERITANCE_CLAUSE,
    IMPLEMENTATION_CLAUSE,
    IMPLEMENTED_INTERFACE_LIST,

    // Access scopes
    ACCESS_BLOCK,
    PUBLIC_BLOCK,
    PRIVATE_BLOCK,
    PROTECTED_BLOCK,
    GLOBAL_BLOCK,

    // Modifiers and directives
    MODIFIER_LIST,
    STATIC_MODIFIER,
    OVERRIDE_DIRECTIVE,

    // Members and declarations
    MEMBER_DECLARATION,
    FIELD_DECLARATION,
    VARIABLE_DECLARATION,
    METHOD_DECLARATION,
    FUNCTION_DECLARATION,
    METHOD_SIGNATURE,
    CONSTRUCTOR_DECLARATION,
    DESTRUCTOR_DECLARATION,

    // Datatypes and identifiers
    TYPE,
    RETURN_TYPE,
    PARAMETER_TYPE,
    IDENTIFIER,
    QUALIFIED_IDENTIFIER,

    // Parameters and arguments
    PARAMETER_LIST,
    PARAMETER,
    ARGUMENT_LIST,
    ARGUMENT,

    // Statements
    STATEMENT,
    BLOCK,
    EXPRESSION_STATEMENT,
    RETURN_STATEMENT,
    VARIABLE_INITIALIZATION,

    // Expressions
    EXPRESSION,
    PRIMARY_EXPRESSION,
    BINARY_EXPRESSION,
    UNARY_EXPRESSION,
    ASSIGNMENT_EXPRESSION,
    MEMBER_ACCESS_EXPRESSION,
    FUNCTION_CALL_EXPRESSION,
    METHOD_CALL_EXPRESSION,
    OBJECT_CREATION_EXPRESSION,
    LAMBDA_EXPRESSION,

    // Lambda components
    LAMBDA_PARAMETER_LIST,
    LAMBDA_PARAMETER,
    LAMBDA_BODY,

    // Operators
    OPERATOR,
    ARITHMETIC_OPERATOR,
    ASSIGNMENT_OPERATOR,
    COMPARISON_OPERATOR,
    LOGICAL_OPERATOR,
    BITWISE_OPERATOR,
    CREMENT_OPERATOR,
    LAMBDA_OPERATOR,

    // Literals
    LITERAL,
    INTEGER_LITERAL,
    FLOATING_POINT_LITERAL,
    DOUBLE_LITERAL,
    CHARACTER_LITERAL,
    BOOLEAN_LITERAL,
    STRING_LITERAL,

    // Comments
    COMMENT,
    SINGLE_LINE_COMMENT,
    MULTI_LINE_COMMENT,
    DOCUMENTATION_COMMENT,

    // Punctuation and delimiters
    DELIMITER,
    SEMICOLON,
    COMMA,
    PERIOD,
    COLON,
    DOUBLE_COLON,
    LEFT_PARENTHESIS,
    RIGHT_PARENTHESIS,
    LEFT_BRACE,
    RIGHT_BRACE,
    LEFT_BRACKET,
    RIGHT_BRACKET,

    // Special
    EOF_NODE,
    ERROR_NODE
};


class CSTNode{
    private:
        const   CSTNodeType node_classification;
        const   std::optional<Token> associated_token;
                std::vector<std::unique_ptr<CSTNode>> children;
        const   TOKEN_POSITION source_position;

    public:

        CSTNode(
            CSTNodeType,
            std::optional<Token>,
            TOKEN_POSITION
        );

                CSTNodeType get_type() const;
        const   std::optional<Token>& get_token() const;
                TOKEN_POSITION get_position() const;
        const   std::vector<std::unique_ptr<CSTNode>>& get_children() const;	
        void    add_child(std::unique_ptr<CSTNode>);

};





#endif