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
    VOID,       // void
    CHAR        // char
};

enum class Literal{
    INTEGER,        //  int
    FLOATING_POINT, //  float
    DOUBLE,         //  double
    CHARACTER,      //  char
    BOOLEAN,        //  boolean
    STRING          //  string
};

enum class SpecialToken{
    EOF_TOKEN,      // EOF
    NULL_TOKEN      // NULL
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
    COLON,          // :
    DOUBLE_COLON    // ::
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
    SHORTHAND_MOD,      // %=
    SHORTHAND_XOR       // ^=
};

enum class Comparison{
    EQUALS,             // ==
    NOT_EQUALS,         // !=
    LESS_THAN,          // <
    GREATER_THAN,       // >
    LESS_THAN_EQUAL,    // <=
    GREATER_THAN_EQUAL  // >= 
};

enum class Logical{
    AND,        // &&
    OR,         // ||
    NOT         // !
};

enum class Bitwise{
    AND,                    // &
    OR,                     // |
    XOR,                    // ^
    NOT,                    // ~
    SIGNED_LEFT_SHIFT,      // <<
    SIGNED_RIGHT_SHIFT      // >>
};

enum class Comment{
    SINGLE_LINE,    //  // 
    MULTI_LINE,     /*  */
    MULTI_LINE_DOC  /** */
};

enum class Directive{
    HASH,           // #
    IMPORT,         // import
    IMPORT_MULTI,   // import_multi
    OVERRIDE        // override
};

enum class AccessSpecifier{
    PUBLIC,     // public
    PRIVATE,    // private
    PROTECTED,  // protected
    GLOBAL      // global
};

enum class Keyword{
    FOR,                    // for 
    IF,                     // if
    ELSE,                   // else
    ELIF,                   // elif
    WHILE,                  // while
    DO,                     // do
    SWITCH,                 // switch
    CASE,                   // case
    CLASS,                  // class
    STRUCT,                 // struct
    RETURN,                 // return
    CONSTANT,               // constant
    STATIC,                 // static
    THIS,                   // this
    BREAK,                  // break
    CONTINUE,               // continue
    IMPLEMENT,              // impl
    INTERFACE,              // interface
    FUNCTIONAL_INTERFACE,   // func_interface
    TRY,                    // try
    CATCH,                  // catch
    FINALLY,                // finally
    THROW
};

enum class SpecialOperator{
    LAMBDA      // :>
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
    Keyword,
    Comment,
    Directive,
    Literal,
    SpecialToken,
    SpecialOperator
>;

class Token{
    private:
        
    public:
        const TokenType token_type;
        const std::string_view got_lexeme;
        const TOKEN_POSITION position; 
    
        // Temporary //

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