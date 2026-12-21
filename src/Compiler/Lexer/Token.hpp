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
    BYTE        // byte
};

enum class Literal{
    INTEGER,
    FLOATING_POINT,
    DOUBLE,
    CHARACTER,
    BOOLEAN,
    STRING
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

enum class Operator{
    ADD,        // +
    SUB,        // -
    MUL,        // *
    DIV,        // /
    MOD         // %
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
    STRUCT      // struct
};

using TokenType = std::variant<
    Identifier,
    Datatypes,
    AccessSpecifier,
    Delimiter,
    Operator,
    Keyword,
    Comment,
    Directive,
    Literal
>;


class Token{
    private:
        
        TokenType token_type;
        std::string_view got_lexeme;
        TOKEN_POSITION position; 
    
    public:
        
        explicit Token(
            TokenType classification,
            std::string_view token_detail,
            TOKEN_POSITION source_position
        )   
        :   token_type{classification} , 
            got_lexeme{token_detail} ,
            position{source_position}
        {}
        
        const std::string_view get_lexeme() const{
            return got_lexeme;
        }


        const TOKEN_POSITION get_position() const{
            return position;
        }

        const TokenType get_token_type() const{
            return token_type;
        }


};



#endif