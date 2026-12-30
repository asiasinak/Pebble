#include "Parser.hpp"
#include <functional>
#include <type_traits>

/**
 * Things to finish:
 *      - parse_function_declaration()
 *      - parse_declaration()
 *      - everything 
 */

static const std::size_t NEXT_PEEK_VALUE = 1;

Parser::Parser(std::vector<Token> token_stream)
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



// Returns the boolean equivalent to checking if the
// token stream's EOF token is
// reached.
bool Parser::is_at_end() const{    
    if(std::holds_alternative<SpecialToken>(tokens[current].get_token_type())){
        if(std::get<SpecialToken>(tokens[current].get_token_type()) == SpecialToken::EOF_TOKEN)       
            return true;
    
    }
    return false;
}

// Returns the token at the (current + offset) position
const Token& Parser::peek(std::size_t offset) const{
    return tokens[current + offset];
}

/*
    This method returns the previous token to the 
    tokenstream.

    As the tokenstream is currently considered to be a std::size_t or unsigned long
    therefore we need to assert that if and only if that current token count is greater than 0
    to invoke this method
*/
const Token& Parser::peek_prev() const{
    assert(current > 0);
    return tokens[current - 1];
}

// Advances the current position of the tokenstream 
// Returns EOF token if the end of the tokenstream is reached  
const Token& Parser::advance(){
    const Token& current_token = tokens[current];
    if(is_at_end())
        return peek();  // Should return the EOF token

    ++current;      // Advance current by one
    return current_token;
}


// Generic type checking method
// Has two types to check current token and an offset token such as peek()
template<typename T>
bool Parser::check_type(std::optional<T> expected) const{
    const auto& token_type = peek().get_token_type();

    if(!std::holds_alternative<T>(token_type))
        return false;

    if constexpr (std::is_same_v<T , Identifier>)
        return true;
    else
        return std::get<T>(token_type) == expected.value();

    return true;
}

template<typename T>
bool Parser::check_type(const Token& token, std::optional<T> expected) const{
    const auto& token_type = token.get_token_type();
    if(!std::holds_alternative<T>(token_type))
        return false;

    if constexpr (std::is_same_v<T , Identifier>)
        return true;
    
    else if(expected.has_value())
        return std::get<T>(token_type) == expected.value();

    return true;
}

// Matching helper token 
template<typename T>
bool Parser::match_type(std::optional<T> match){
    if(check_type<T>(match)){
        advance();
        return true;
    }
    return false;
}


// Generic Token consuming method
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

// Synchronizer method for the Parser Delimiters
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

// =================================
//  PARSING HELPER METHODS
// =================================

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

std::unique_ptr<CSTNode> Parser::parse_variable_declaration(DeclarationModifiers& modifiers){
    std::unique_ptr<CSTNode> var_decl_ptr;
    // As the parser is still on the datatype declaration then consume it
    // The dispatcher inspects and invokes the method
    auto consumed_token = consume_token<Datatypes>();
    
    if(!consumed_token.has_value()){
        report_error(peek().get_position() , "Invalid declaration of identifier");
        return nullptr;
    }

    const Token& dtype = consumed_token->get();
    std::unique_ptr<CSTNode> datatype = std::make_unique<CSTNode>(
        CSTNodeType::TYPE,
        dtype,
        dtype.get_position()
    );

    auto consumed_identifier = consume_token<Identifier>();
    
    if(!consumed_identifier.has_value()){
        report_error(peek().get_position() , "Invalid declaration of identifier");
        return nullptr;
    }
    
    const Token& iden = consumed_identifier->get();
    std::unique_ptr<CSTNode> identifier = std::make_unique<CSTNode>(
        CSTNodeType::IDENTIFIER,
        iden,
        iden.get_position()
    );

    CSTNodeType selected;
    bool const_check = modifiers.is_constant;
    bool check_assign = check_type<Assignment>(Assignment::REGULAR);
    if(const_check && !check_assign){
        report_error(peek_prev().get_position() , "Invalid constant declaration");
        return nullptr;
    }
    else{
        if(check_assign)
            selected = CSTNodeType::VARIABLE_INITIALIZATION;
        
        else
            selected = CSTNodeType::VARIABLE_DECLARATION;
    }

    var_decl_ptr = std::make_unique<CSTNode>(
        selected,
        peek_prev(),
        peek_prev().get_position()
    );

    var_decl_ptr->add_child(std::move(datatype));
    var_decl_ptr->add_child(std::move(identifier));

    // Now we consume the = (Regular assignment)

    if(selected == CSTNodeType::VARIABLE_INITIALIZATION){
        auto consume = consume_token<Assignment>(Assignment::REGULAR);  // consume the = operator

        if(!consume.has_value())
            return nullptr;

        std::unique_ptr<CSTNode> var_init = parse_expression(0);  // 0 indicates that it is it's minimum binding power
        if(var_init == nullptr){
            report_error(peek().get_position() , "Error while parsing assignment operation");
            return nullptr;
        }

        var_decl_ptr->add_child(std::move(var_init));
    }
    
    if( !consume_token<Delimiter>(Delimiter::SEMICOLON).has_value() ){
        report_error(peek().get_position() , "Expected ';' after variable declaration");
        return nullptr;
    }

    return var_decl_ptr;
}

std::unique_ptr<CSTNode> Parser::parse_function_declaration(DeclarationModifiers& modifiers){
    
}



// =================================
//  PARSING METHODS
// =================================

std::unique_ptr<CSTNode> Parser::parse_declaration(){
    DeclarationModifiers modified = {};
    while(check_type<Keyword>(Keyword::STATIC) || check_type<Keyword>(Keyword::CONSTANT)){
        if(check_type<Keyword>(Keyword::STATIC)){
            if(modified.is_static == true){
                report_error(peek().get_position() , "Duplicate declaration modifier 'static'");
            }
            else{
                modified.is_static = true;
            }
        }
        else if(check_type<Keyword>(Keyword::CONSTANT)){
            if(modified.is_constant == true){
                report_error(peek().get_position() , "Duplicate declaration modifier 'constant'");
            }
            else{ 
                modified.is_constant = true;
            }
        }
        advance();  // Advance to the next token in the tokenstream. 
    }
    
    if(check_type<Datatypes>()){
        
        if(check_type<Identifier>(peek(NEXT_PEEK_VALUE))){  // Get the next token from the tokenstream
            
            if(check_type<Delimiter>(peek(2) , Delimiter::SEMICOLON)){
                // Set variable declaration
            }
            else if(check_type<Assignment>(peek(2) , Assignment::REGULAR)){
                // Set variable declaration with initialization
            }
            else if (check_type<Delimiter>(peek(2) , Delimiter::LPAREN)){
                // Set function declaration
            }
            else{
                report_error(peek().get_position() , "Invalid declaration syntax");
                return nullptr;
            }

        }
        else{
            report_error(peek().get_position() , "Incomplete declaration of field or method");
            return nullptr;
        }
    }
    else{
        report_error(peek().get_position() , "Unable to find supposed datatype");
        return nullptr;
    }


}


// Pratt parsing function
std::unique_ptr<CSTNode> Parser::parse_expression(int min_binding_power){
    



}

std::unique_ptr<CSTNode> Parser::parse_statement(){

}
std::unique_ptr<CSTNode> Parser::parse_block(){

}


std::unique_ptr<CSTNode> Parser::parse_prefix_expression(){

}

std::unique_ptr<CSTNode> Parser::parse_program(){
    
}

std::unique_ptr<CSTNode> Parser::parse(){

}

const std::vector<ParserError>& Parser::get_errors() const{

}

