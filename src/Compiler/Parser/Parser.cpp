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

}

const Token& Parser::peek() const{

}

const Token& Parser::previous() const{

}

const Token& Parser::advance(){

}

bool Parser::check_keyword(Keyword check) const{

}

bool Parser::check_delimiter(Delimiter check) const{

}

bool Parser::match_keyword(Keyword match){

}

bool Parser::match_delimiter(Delimiter match){

}


const Token& Parser::consume_keyword(
    Keyword,
    std::string_view
){

}

const Token& Parser::consume_delimiter(
    Delimiter,
    std::string_view
){

}

std::unique_ptr<CSTNode> Parser::parse_program(){

}
std::unique_ptr<CSTNode> Parser::parse_declaration(){

}
std::unique_ptr<CSTNode> Parser::parse_statement(){

}
std::unique_ptr<CSTNode> Parser::parse_block(){

}

std::unique_ptr<CSTNode> Parser::parse_expression(int expression){

}
std::unique_ptr<CSTNode> Parser::parse_prefix_expression(){

}

std::unique_ptr<CSTNode> Parser::parse(){

}

const std::vector<ParserError>& Parser::get_errors() const{

}

