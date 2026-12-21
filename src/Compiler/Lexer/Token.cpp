#include <string_view>
#include <variant>
#include <cstddef>

#include "Token.hpp"


Token::Token(
    TokenType classification,
    std::string_view token_detail,
    TOKEN_POSITION source_position
)   
:   token_type{classification} , 
    got_lexeme{token_detail} ,
    position{source_position}
{}

std::string_view Token::get_lexeme() const{
    return got_lexeme;
}


TOKEN_POSITION Token::get_position() const{
    return position;
}

const TokenType& Token::get_token_type() const{
    return token_type;
}

