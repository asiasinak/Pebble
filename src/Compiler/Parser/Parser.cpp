#include "Parser.hpp"

Parser::Parser(
    std::vector<Token> token_stream
)
    :   tokens{token_stream}
{}

void Parser::report_error(TOKEN_POSITION position , std::string_view error_message){
    errors.push_back(
        ParserError{
            position,
            std::string{error_message}
        }
    );
}

bool Parser::is_at_end() const{    
    if(std::holds_alternative<SpecialToken>(tokens[current].get_token_type())){

        if(std::get<SpecialToken>(tokens[current].get_token_type()) == SpecialToken::EOF_TOKEN)
            
            return true;
    
    }
    
    return false;
}

const Token& Parser::peek() const{
    return tokens[current];
}

const Token& Parser::previous() const{
    assert(current > 0);
    return tokens[current - 1];
}

const Token& Parser::advance(){
    const Token& current_token = tokens[current];
    if(is_at_end())
        return peek();  // Should return the EOF token

    ++current;      // Advance current by one
    return current_token;
}

bool Parser::check_keyword(Keyword check) const{
    return (
        std::holds_alternative<Keyword>(peek().get_token_type())    &&
        std::get<Keyword>(peek().get_token_type()) == check
    );
}

bool Parser::check_delimiter(Delimiter check) const{
    return (
        std::holds_alternative<Delimiter>(peek().get_token_type())  &&
        std::get<Delimiter>(peek().get_token_type()) == check
    );
}

bool Parser::match_keyword(Keyword match){
    if(check_keyword(match)){
        advance();
        return true;
    }
    else
        return false;
}

bool Parser::match_delimiter(Delimiter match){
    if(check_delimiter(match)){
        advance();
        return true;
    }
    else 
        return false;
}

std::optional<std::reference_wrapper<const Token>> Parser::consume_keyword(Keyword keyword, std::string_view error_message){
    if(check_keyword(keyword)){
        const Token& current_token = peek();
        advance();
        return current_token;
    }
    else{
        report_error(peek().get_position() , error_message);
        return std::nullopt;
    }
}

std::optional<std::reference_wrapper<const Token>> Parser::consume_delimiter(Delimiter delimiter, std::string_view error_message){
    if(check_delimiter(delimiter)){
        const Token& current_token = peek();
        advance();
        return current_token;
    }
    else{
        report_error(peek().get_position() , error_message);
        return std::nullopt;
    }
}

std::unique_ptr<CSTNode> Parser::parse_program(){

}
std::unique_ptr<CSTNode> Parser::parse_declaration(){

}
std::unique_ptr<CSTNode> Parser::parse_statement(){

}
std::unique_ptr<CSTNode> Parser::parse_block(){

}

std::unique_ptr<CSTNode> Parser::parse_expression(int strength){

}
std::unique_ptr<CSTNode> Parser::parse_prefix_expression(){

}

std::unique_ptr<CSTNode> Parser::parse(){

}

const std::vector<ParserError>& Parser::get_errors() const{

}

