#include "Parser.hpp"
#include <functional>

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

const Token& Parser::peek_next() const{
    assert(current < SIZE_MAX / sizeof(std::size_t));
    return tokens[current + 1];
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

template<typename T>
bool Parser::check_type(std::optional<T> expected) const{
    const auto& token_type = peek().get_token_type();

    if(!std::holds_alternative<T>(token_type))
        return false;

    if(expected.has_value())
        return std::get<T>(token_type) == expected.value();

    return true;
}

template<typename T>
bool Parser::match_type(std::optional<T> match){
    if(check_type<T>(match)){
        advance();
        return true;
    }
    return false;
}

template<typename T>
std::optional<std::reference_wrapper<const Token>> Parser::consume_token(
    std::optional<T> expected, std::string_view error_message
){   
    if(check_type<T>(expected)){
        const Token& current_token = peek();
        advance();
        return std::cref(current_token);
    }
    report_error(peek().get_position() , error_message);
    return std::nullopt;
}

void Parser::synchronize(){
    while(true){
        if(is_at_end())
            return;
        
        if(check_type<Delimiter>(Delimiter::RBRACE))
            return;
        
        if(check_type<Delimiter>(Delimiter::SEMICOLON)){
            advance();
            return;
        }
        
        advance();
    }

}



std::unique_ptr<CSTNode> Parser::parse_program(){
    
}

std::unique_ptr<CSTNode> Parser::parse_global_block(){
    std::unique_ptr<CSTNode> root_node = std::make_unique<CSTNode>(
        CSTNodeType::GLOBAL_BLOCK,
        peek(),
        peek().get_position()
    );
    auto global_token = consume_token<AccessSpecifier>(AccessSpecifier::GLOBAL, "Expected 'global' Declaration");
    if(!global_token.has_value())
        return nullptr;

    auto L_BRACE = consume_token<Delimiter>(Delimiter::LBRACE , "Expected { after global block declaration");
    if(!L_BRACE.has_value())
        return nullptr;
    
    while(!check_type<Delimiter>(Delimiter::RBRACE) && !is_at_end()){
        std::size_t previous_position = current;

        auto decl_ptr = parse_declaration();

        if(decl_ptr != nullptr){
            if(current == previous_position){
                report_error(peek().get_position() , "Internal parser error: declaration parser made no progress");
                advance();
            }
            else
                root_node->add_child(std::move(decl_ptr));
        }
        else 
            synchronize();
    }
    auto R_BRACE = consume_token<Delimiter>(Delimiter::RBRACE , "Expected } after global block scope");
    if(!R_BRACE.has_value()){
        return root_node;
    }
    return root_node;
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

