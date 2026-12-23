#ifndef TOKEN
#define TOKEN

#include <string_view>
#include <variant>
#include <cstddef>

struct TOKEN_POSITION{
    std::size_t line_pos;
    std::size_t col_pos;
};

struct Identifier{};

enum class Datatypes{
    INT,        // int
    FLOAT,      // float
    DOUBLE,     // double
    LONG,       // long
    SHORT,      // short
    BYTE,       // byte
    VOID        // void
};

enum class Literal{
    INTEGER,
    FLOATING_POINT,
    DOUBLE,
    CHARACTER,
    BOOLEAN,
    STRING
};

enum class SpecialToken{
    EOF_TOKEN,
    NULL_TOKEN
};

enum class Delimiter{
    SEMICOLON,      // ;
    COMMA,          // ,
    LBRACE,         // {
    RBRACE,         // }
    PERIOD,         // .
    LPAREN,         // (
    RPAREN,         // )
    LBRACKET,       // [ 
    RBRACKET,       // ]
    COLON           // :
};

enum class Arithmetic{
    ADD,    // +
    SUB,    // -
    MUL,    // *
    DIV,    // /
    MOD     // %
};

enum class Crement{
    INCREMENT,  // ++
    DECREMENT   // --
};

enum class Assignment{
    REGULAR,
    SHORTHAND_ADD,      // +=
    SHORTHAND_SUB,      // -=
    SHORTHAND_MUL,      // *=
    SHORTHAND_DIV,      // /=
    SHORTHAND_MOD       // %=
};

enum class Comparison{
    EQUALS,
    NOT_EQUALS,
    LESS_THAN,
    GREATER_THAN,
    LESS_THAN_EQUAL,
    GREATER_THAN_EQUAL
};

enum class Logical{
    AND,
    OR,
    NOT
};

enum class Bitwise{
    AND,
    OR,
    XOR,
    NOT,
    SIGNED_LEFT_SHIFT,
    SIGNED_RIGHT_SHIFT
};

enum class Inherit{
    INHERITANCE
};

enum class Comment{
    SINGLE_LINE, // // 
    MULTI_LINE,  /* */
    MULTI_LINE_DOC /** */
};

enum class Directive{
    HASH,           // #
    IMPORT,         // import
    IMPORT_MULTI    // import_multi
};

enum class AccessSpecifier{
    PUBLIC,
    PRIVATE,
    PROTECTED,
    GLOBAL
};

enum class Keyword{
    FOR,        // for 
    IF,         // if
    WHILE,      // while
    DO,         // do
    SWITCH,     // switch
    CASE,       // case
    CLASS,      // class
    STRUCT,     // struct
    RETURN      // return
};

using TokenType = std::variant<
    Identifier,
    Datatypes,
    AccessSpecifier,
    Delimiter,
    Arithmetic,
    Crement,
    Assignment,
    Comparison,
    Logical,
    Bitwise,
    Inherit,
    Keyword,
    Comment,
    Directive,
    Literal,
    SpecialToken
>;


class Token{
    private:
        
        const TokenType token_type;
        const std::string_view got_lexeme;
        const TOKEN_POSITION position; 
    
    public:
        
        Token(
            TokenType classification,
            std::string_view token_detail,
            TOKEN_POSITION source_position
        );

        std::string_view get_lexeme() const;
        TOKEN_POSITION get_position() const;
        const TokenType& get_token_type() const;

};

#endif