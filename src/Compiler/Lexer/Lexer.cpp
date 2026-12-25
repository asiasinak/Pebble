#include <cctype>
#include <unordered_map>
#include "Lexer.hpp"

// =============================
//  LOOKUP MAPS FOR SYNTAX
// =============================

static const std::unordered_map<std::string_view, Datatypes> datatypes_map{
    {"int",     Datatypes::INT},
    {"float",   Datatypes::FLOAT},
    {"double",  Datatypes::DOUBLE},
    {"long",    Datatypes::LONG},
    {"short",   Datatypes::SHORT},
    {"byte",    Datatypes::BYTE},
    {"void",    Datatypes::VOID},
    {"char" ,   Datatypes::CHAR}
};

static const std::unordered_map<std::string_view, Delimiter> delimiter_map{
    {";",       Delimiter::SEMICOLON},
    {",",       Delimiter::COMMA},
    {"{",       Delimiter::LBRACE},
    {"}",       Delimiter::RBRACE},
    {".",       Delimiter::PERIOD},
    {"(",       Delimiter::LPAREN},
    {")",       Delimiter::RPAREN},
    {"[",       Delimiter::LBRACKET},
    {"]",       Delimiter::RBRACKET},
    {":",       Delimiter::COLON},
    {"::" ,     Delimiter::DOUBLE_COLON}
};

static const std::unordered_map<std::string_view, AccessSpecifier> access_specifier_map{
    {"public",      AccessSpecifier::PUBLIC},
    {"private",     AccessSpecifier::PRIVATE},
    {"protected",   AccessSpecifier::PROTECTED},
    {"global",      AccessSpecifier::GLOBAL}
};

static const std::unordered_map<std::string_view, Keyword> keyword_map{
    {"for",                     Keyword::FOR},
    {"if",                      Keyword::IF},
    {"else",                    Keyword::ELSE},
    {"elif",                    Keyword::ELIF},
    {"while",                   Keyword::WHILE},
    {"do",                      Keyword::DO},
    {"switch",                  Keyword::SWITCH},
    {"case",                    Keyword::CASE},
    {"class",                   Keyword::CLASS},
    {"struct",                  Keyword::STRUCT},
    {"return",                  Keyword::RETURN},
    {"continue",                Keyword::CONTINUE},
    {"static" ,                 Keyword::STATIC},
    {"this" ,                   Keyword::THIS},
    {"break" ,                  Keyword::BREAK},
    {"constant" ,               Keyword::CONSTANT},
    {"impl" ,                   Keyword::IMPLEMENT},
    {"interface",               Keyword::INTERFACE},
    {"func_interface",          Keyword::FUNCTIONAL_INTERFACE},
    {"try",                     Keyword::TRY},
    {"catch",                   Keyword::CATCH},
    {"finally",                 Keyword::FINALLY},
    {"throw",                   Keyword::THROW}
};

static const std::unordered_map<std::string_view, Directive> directive_map{
    {"#import",         Directive::IMPORT},
    {"#import_multi",   Directive::IMPORT_MULTI},
    {"#Override",       Directive::OVERRIDE}
};

static const std::unordered_map<char, char> allowed_escape_sequence{
    {'n' , '\n'},
    {'t' , '\t'},
    {'r' , '\r'},
    {'0' , '\0'},
    {'\\' , '\\'},
    {'"' , '"'}
};

static const std::unordered_map<std::string_view, Arithmetic> arithmetic_map{
    {"+", Arithmetic::ADD},
    {"-", Arithmetic::SUB},
    {"*", Arithmetic::MUL},
    {"/", Arithmetic::DIV},
    {"%", Arithmetic::MOD}
};

static const std::unordered_map<std::string_view, Crement> crement_map{
    {"++", Crement::INCREMENT},
    {"--", Crement::DECREMENT}
};

static const std::unordered_map<std::string_view, Assignment> assignment_map{
    {"=",   Assignment::REGULAR},
    {"+=",  Assignment::SHORTHAND_ADD},
    {"-=",  Assignment::SHORTHAND_SUB},
    {"*=",  Assignment::SHORTHAND_MUL},
    {"/=",  Assignment::SHORTHAND_DIV},
    {"%=",  Assignment::SHORTHAND_MOD},
    {"^=" , Assignment::SHORTHAND_XOR}
};

static const std::unordered_map<std::string_view, Comparison> comparison_map{
    {"==",  Comparison::EQUALS},
    {"!=",  Comparison::NOT_EQUALS},
    {"<",   Comparison::LESS_THAN},
    {">",   Comparison::GREATER_THAN},
    {"<=",  Comparison::LESS_THAN_EQUAL},
    {">=",  Comparison::GREATER_THAN_EQUAL}
};

static const std::unordered_map<std::string_view, Logical> logical_map{
    {"&&", Logical::AND},
    {"||", Logical::OR},
    {"!", Logical::NOT}
};

static const std::unordered_map<std::string_view, Bitwise> bitwise_map{
    {"&", Bitwise::AND},
    {"|", Bitwise::OR},
    {"^", Bitwise::XOR},
    {"~", Bitwise::NOT},
    {"<<", Bitwise::SIGNED_LEFT_SHIFT},
    {">>", Bitwise::SIGNED_RIGHT_SHIFT}
};

static const std::unordered_map<std::string_view, Comment> comment_map{
    {"//", Comment::SINGLE_LINE},
    {"/*", Comment::MULTI_LINE},
    {"/**", Comment::MULTI_LINE_DOC}
};

static const std::unordered_map<std::string_view, SpecialOperator> special_operator_map{
    {":>" , SpecialOperator::LAMBDA}
}; 


// =============================
//  ERROR REPORTING METHOD
// =============================

void Lexer::report_error(TOKEN_POSITION error_position , std::string_view message){
    errors.push_back(
        {
            error_position, 
            std::string{message}
        }
    );    
}  

// =============================
//  PUBLIC ERROR GETTER METHOD
// =============================

const std::vector<LexerError>& Lexer::get_errors() const{
    return errors;
}

// =============================
//  LEXER CONSTRUCTOR
// =============================

Lexer::Lexer(std::string_view src)

    :   tokens{} , 
        source_code{src} , 
        current{0} , 
        position{1,1}

{}

// ==========================
//  STATIC HELPERS
// ==========================

static bool is_alphabet(const char check){
    return std::isalpha(
        static_cast<unsigned char>(check)
    );
}

// Extra method for cleanliness
static bool isWhitespace(char check_val){
    return (
        check_val == ' '    ||
        check_val == '\n'   ||
        check_val == '\t'   ||
        check_val == '\r'   
    );
}

static bool is_digit(const char check){
    return std::isdigit(
        static_cast<unsigned char>(check)
    );
}

static bool is_alphanumeric(const char check){
    return std::isalnum(
        static_cast<unsigned char>(check)
    );
}

static bool is_identifier_start(const char check){
    return (
        is_alphabet(
            static_cast<unsigned char>(check)
        ) 
        ||  check == '_'
    );
}

static bool is_identifier_continue(const char check){
    return(
        is_alphanumeric(
        static_cast<unsigned char>(check)
    )   ||  check == '_'
    );
}

static bool is_quotation_mark(const char check){
    return (check == '"');
}

static bool is_backslash(const char check){
    return (check == '\\');
}

static bool is_operator(const char check){
    return (
        check == '='    ||  check == '-'    ||
        check == '+'    ||  check == '/'    ||
        check == '*'    ||  check == '<'    ||  
        check == '>'    ||  check == '!'    ||
        check == '|'    ||  check == '%'    ||
        check == '&'    ||  check == '^'    ||
        check == '~'
    );
}

static bool is_second_operator_valid(const char check , const char check_second){
    if(check == ':' && check_second == '>')
        return true;
    
    if
    (   check == '+'    ||  check == '-'    ||
        check == '='    ||  check == '&'    ||
        check == '<'    ||  check == '>'    ||
        check == '|'
    )
        return true;

    return false;
}

static bool is_hash(char check){
    return (check == '#');
}

static bool is_delimiter(char check){
    return(
        check == ';'    ||  check == ','    ||
        check == '{'    ||  check == '}'    ||
        check == '.'    ||  check == '('    ||
        check == ')'    ||  check == ':'    ||
        check == '['    ||  check == ']'
    );
}

static bool is_second_delimiter(char check){
    return (
        check == ':'
    );
}

static bool is_comment_start(char check , char check_second){
    return check == '/' && (check_second == '*' || check_second == '/');
}

static bool is_single_line_comment(char check , char check_next){
    return check == '/' && check_next == '/';
}

static bool is_multiline_doc(char check , char check_next , char check_next_next){
    return check == '/' && check_next == '*' && check_next_next == '*';
}


// =============================
// TOKEN CLASSIFICATION HELPERS
// =============================

static std::optional<Directive> classify_directive(std::string_view lexeme){
    auto directive = directive_map.find(lexeme);
    if(directive != directive_map.end())
        return directive->second;

    return std::nullopt;
}

static std::optional<Delimiter> classify_delimiter(std::string_view lexeme){
    auto delimiter = delimiter_map.find(lexeme);
    if(delimiter != delimiter_map.end())
        return delimiter->second;
    return std::nullopt;
}

static std::optional<char> classify_escape_sequence(char check){
    auto checker = allowed_escape_sequence.find(check);
    if(checker != allowed_escape_sequence.end())
        return checker->second;
    
    return std::nullopt;
}

static std::optional<TokenType> classify_operator(std::string_view lexeme){
    auto arithmetic = arithmetic_map.find(lexeme);
    if(arithmetic != arithmetic_map.end())
        return arithmetic->second;
    
    auto crement = crement_map.find(lexeme);
    if(crement != crement_map.end())
       return crement->second;

    auto assignment = assignment_map.find(lexeme);
    if(assignment != assignment_map.end())
       return assignment->second;

    auto comparison = comparison_map.find(lexeme);
    if(comparison != comparison_map.end())
        return comparison->second;

    auto logical = logical_map.find(lexeme);
    if(logical != logical_map.end())
        return logical->second;

    auto bitwise = bitwise_map.find(lexeme);
    if(bitwise != bitwise_map.end())
        return bitwise->second;
    
    auto special = special_operator_map.find(lexeme);
    if (special != special_operator_map.end())
        return special->second;

    return std::nullopt;
}

static TokenType classify_identifier(const std::string_view lexeme){
    auto datatype = datatypes_map.find(lexeme);
    if(datatype != datatypes_map.end()) 
        return datatype->second;

    auto accessor = access_specifier_map.find(lexeme);
    if(accessor != access_specifier_map.end()) 
        return accessor->second;

    auto keyword = keyword_map.find(lexeme);
    if(keyword != keyword_map.end()) 
        return keyword->second;

    auto directive = directive_map.find(lexeme);
    if(directive != directive_map.end()) 
        return directive->second;

    return Identifier{};
}

static std::optional<Comment> classify_comment(std::string_view lexeme){
    auto comment = comment_map.find(lexeme);
    if(comment != comment_map.end())
        return comment->second;
    return std::nullopt;
}

// =============================
//  UNIVERSAL LEXER HELPERS
// =============================

bool Lexer::is_at_end() const{
    return current >= source_code.size();
}

char Lexer::peek() const{
    if(is_at_end())
        return '\0';
    
    // Inspect the current character without consuming it
    return source_code[current];
}

char Lexer::advance(){
    if(is_at_end())
        return '\0';
    
    else{
        char current_char = peek();

        if(current_char == '\n'){
            position.line_pos += 1;
            position.col_pos = 1;
        }
        else
            position.col_pos += 1;
        //

        ++current;
        return current_char;
    }
}

bool Lexer::match(char check_value){
    if(is_at_end())
        return false;

    char current_char = peek();

    if(check_value == current_char){
        advance();
        return true;
    }

    return false;
}

void Lexer::skip_whitespace(){
    char current_char = peek();
    while(
        ! is_at_end() &&
        isWhitespace(current_char)
    ){
        advance();
        current_char = peek();
    }
}

char Lexer::peek_next() const{
    if(is_at_end()){
        return '\0';
    }
    return source_code[current + 1];
} 

char Lexer::peek_next_next() const{
    if(is_at_end())
        return '\0';
    
    return source_code[current + 2];
}

// ========================================
//  SCANNER IMPLEMENTATIONS
// ========================================

std::optional<Token> Lexer::scan_identifier(){
    
    std::size_t start_index = current; 
    TOKEN_POSITION current_position = position;
    
    advance(); // Consume the first char

    while(!is_at_end() && is_identifier_continue(peek()))
        advance();
    // 
    return Token{
        classify_identifier(source_code.substr(start_index , current - start_index)),
        source_code.substr(start_index , current - start_index),
        current_position
    };

}

std::optional<Token> Lexer::scan_number(){
    std::size_t start_index = current;
    TOKEN_POSITION current_position = position;
    bool check_float = false;
    while(!is_at_end() && is_digit(peek())){
        advance();
    }
    if(peek() == '.'){
        check_float = is_digit(peek_next()) && !is_at_end();   
        if(check_float){
            advance();
            while(!is_at_end() && is_digit(peek()))
                advance(); // Consume the other numbers
            //
        }
    }
    if(check_float){
        return Token{
            Literal::FLOATING_POINT,
            source_code.substr(start_index , current - start_index),
            current_position
        };
    }
    else{
        return Token{
            Literal::INTEGER ,
            source_code.substr(start_index , current - start_index),
            current_position
        };
    }
}

std::optional<Token> Lexer::scan_string(){
    std::size_t start_index = current;
    TOKEN_POSITION current_position = position;
    bool closed = false , trailing_backslash = false , valid = true;

    advance();

    while(!is_at_end()){

        if(is_backslash(peek())){
            TOKEN_POSITION backslash_position = position;
            advance();
            
            if(is_at_end()){
                trailing_backslash = true;
                report_error(backslash_position , "Reached end of string during tokenization");
                valid = false;
                break;
            }
            
            if(peek() == '\n'){
                valid = false;
                report_error(backslash_position , "New-line not allowed here");
                break;
            }

            auto esc_seq = classify_escape_sequence(peek());
            
            if(!esc_seq.has_value()){
                report_error(backslash_position , "Invalid escape sequence");
                valid = false;
                advance();
                continue;
            }
            advance();
        }
        else if(is_quotation_mark(peek())){
            advance();
            closed = true;
            break;
        }
        else if(peek() == '\n'){
            valid = false;
            report_error(position , "New-line not allowed here");
            break;
        }
        else
            advance();
        
    }

    if(!closed && is_at_end() && !trailing_backslash){
        report_error(position , "Unterminated string literal");
        valid = false;
    }

    if(!closed || !valid)       
        return std::nullopt;

    return Token{
        Literal::STRING,
        source_code.substr(start_index , current - start_index),
        current_position
    };
}

std::optional<Token> Lexer::scan_char(){
    std::size_t start_index = current;
    TOKEN_POSITION current_position = position;
    bool closed = false , 
         valid = true , 
         has_character = false , 
         empty = false,
         trailing_backslash = false;

    advance();

    while(!is_at_end()){

        if(is_backslash(peek())){
            TOKEN_POSITION backslash_position = position;

            advance();

            if(is_at_end()){
                valid = false;
                trailing_backslash = true;
                report_error(backslash_position , "Trailing backslash in character literal");
                break;
            }
            
            if(peek() == '\n'){
                valid = false;
                report_error(backslash_position , "New-line not allowed here");
                break;
            }

            auto esc_seq = classify_escape_sequence(peek());
            if(!esc_seq.has_value()){
                report_error(backslash_position , "Invalid escape sequence");
                valid = false;
                has_character = true;
                advance();
                continue;
            }
            has_character = true;
            advance();
        }
        else if(peek() == '\n'){
            valid = false;
            report_error(position , "New-line not allowed here");
            break;
        }
        else if(!has_character && peek() == '\''){
            empty = true;
            valid = false;
            break;
        }
        else if(has_character && peek() != '\''){
            valid = false;
            report_error(position , "Multiple characters in character literal");
            while(!is_at_end() &&  peek() != '\'' && peek() != '\n')
                advance();
            if(!is_at_end()){
                advance();
                closed = true;
            }
            break;
        }
        else if(!has_character){
            advance();
            has_character = true;
            continue;
        }
        else if(peek() == '\''){
            advance();
            closed = true;
            break;
        }
        else{
            valid = false;
            advance();
        }

    }
    if(!closed && is_at_end() && !trailing_backslash){
        report_error(position , "Unterminated character literal");
        valid = false;
    }

    if(empty){
        report_error(position , "Empty character literal");
        valid = false;
    }

    if(!closed || !valid || empty)       
        return std::nullopt;

    return Token{
        Literal::CHARACTER,
        source_code.substr(start_index , current - start_index),
        current_position
    };
}

/**
 * Using maximal munch rule :: Greedily consume characters as much possible 
*/
std::optional<Token> Lexer::scan_operator(){
    std::size_t start_index = current;
    TOKEN_POSITION current_position = position;

    bool classification_failed = false;

    if(is_at_end())
        return std::nullopt;

    if(
        (is_operator(peek()) || (peek() == ':' && peek_next() == '>')) &&
        is_second_operator_valid(peek(), peek_next())
    )   
    {
        std::string_view lexeme = source_code.substr(start_index , 2);
        std::optional<TokenType> instruction = classify_operator(lexeme);
        
        if(instruction.has_value()){
            advance() ; advance() ; // advance twice
            return Token{
                instruction.value(),
                lexeme,
                current_position
            };
        }
        else{
            classification_failed = true;
        }
    }
    
    if (is_operator(peek())){
        std::string_view lexeme = source_code.substr(start_index , 1);
        std::optional<TokenType> instruction = classify_operator(lexeme);
        
        if(instruction.has_value()){
            advance();

            return Token{
                instruction.value(),
                lexeme,
                current_position
            };
        }else{
            classification_failed = true;
        }          
    }
    
    if(!is_operator(peek())){
        report_error(current_position , "Not an operator");
        return std::nullopt;
    }

    if(classification_failed){
        report_error(current_position, "Undefined operator");
        advance();
        return std::nullopt;
    }

    return std::nullopt;

}

std::optional<Token> Lexer::scan_directive(){
    std::size_t start_index = current;
    TOKEN_POSITION start_position = position;

    if(is_at_end())
        return std::nullopt;

    if(is_hash(peek())){
        advance();

        if(!is_alphabet(peek())){
            report_error(start_position , "Invalid pre-processor directive");
            return std::nullopt;
        }
        else{
            while(
                ( 
                    !is_at_end() && 
                    is_identifier_continue(peek()) 
                )
            )
                advance();
            
            std::string_view lexeme = source_code.substr(start_index , current - start_index);
            
            auto instruction = classify_directive(lexeme);

            if(!instruction.has_value()){
                report_error(start_position , "Unidentified pre-processor directive");
                return std::nullopt;
            }

            return Token{
                instruction.value(),
                lexeme,
                start_position
            };
        }
    }
    return std::nullopt;
}

std::optional<Token> Lexer::scan_delimiter(){
    std::size_t start_index = current;
    TOKEN_POSITION current_position = position; 

    bool classification_failed = false;

    if(is_at_end())
        return std::nullopt;

    if(is_delimiter(peek()) && is_second_delimiter(peek_next())){
        std::string_view lexeme = source_code.substr(start_index , 2);
        std::optional<TokenType> instruction = classify_delimiter(lexeme);
        
        if(instruction.has_value()){
            advance() ; advance() ; // advance twice
            return Token{
                instruction.value(),
                lexeme,
                current_position
            };
        }
        else{
            classification_failed = true;
        }
    }
    if(is_delimiter(peek())){
        std::string_view lexeme = source_code.substr(start_index , 1);
        std::optional<TokenType> instruction = classify_delimiter(lexeme);
        
        if(instruction.has_value()){
            advance();

            return Token{
                instruction.value(),
                lexeme,
                current_position
            };
        }else{
            classification_failed = true;
        }          
    }
    if(!is_delimiter(peek())){
        report_error(current_position , "Not a delimiter");
        return std::nullopt;
    }
    if(classification_failed){
        report_error(current_position, "Undefined delimiter");
        advance();
        return std::nullopt;
    }
    return std::nullopt;
}

std::optional<Token> Lexer::scan_comment(){
    std::size_t start_index = current;
    TOKEN_POSITION start_position = position;
    std::optional<Comment> comment_type;
    bool terminated = false;

    if(!is_comment_start(peek() , peek_next())){
        report_error(start_position , "Invalid Comment opening");
        advance();
        return std::nullopt;
    }  

    if(is_single_line_comment(peek() , peek_next()))
        comment_type = classify_comment(source_code.substr(start_index , 2));
    else if(is_multiline_doc(peek() , peek_next() , peek_next_next()))
        comment_type = classify_comment(source_code.substr(start_index , 3));
    else
        comment_type = classify_comment(source_code.substr(start_index , 2));

    if(!comment_type.has_value())
        return std::nullopt;

    if(comment_type == Comment::SINGLE_LINE){
        advance(); advance();

        while(!is_at_end() && peek() != '\n')
            advance();
    }
    else{
        advance(); advance();

        while(!is_at_end()){
            if(peek() == '*' && peek_next() == '/'){
                advance();
                advance();
                terminated = true;
                break;
            }

            advance();
        }

        if(!terminated){
            report_error(start_position , "Unterminated multiline comment");
            return std::nullopt;
        }
    }
    std::string_view lexeme = source_code.substr(start_index , current - start_index);
    return Token{
        comment_type.value() ,
        lexeme,
        start_position
    };
}

//  ================================
//  HELPER FOR TOKENIZER
//  ================================

std::optional<Token> Lexer::determine_scanner(char check){
    if(is_identifier_start(check))
        return scan_identifier();    
    
    else if(is_digit(check))
        return scan_number();
        
    else if(is_quotation_mark(check))
        return scan_string();
    
    else if(check == '\'')
        return scan_char();
    
    else if(check == '/' && (peek_next() == '/' || peek_next() == '*'))
        return scan_comment();
    
    else if(is_operator(check) || (check == ':' && peek_next() == '>'))
        return scan_operator();

    else if(is_delimiter(check))
        return scan_delimiter();

    else if(is_hash(check))
        return scan_directive();

    else{
        report_error(position , "Unexpected Character");
        advance();
        return std::nullopt;
    }
}



//  ===============================
//  TOKENIZER
//  ===============================


std::vector<Token> Lexer::tokenize(){
    while(!is_at_end()){
        // Skip the whitespaces
        if(isWhitespace(peek()))
            skip_whitespace();

        std::size_t scanner_position = current;

        if(is_at_end()){
            break;
        }

        auto token = determine_scanner(peek());

        if(token.has_value()){
            tokens.push_back(token.value());
        }

        if(current == scanner_position && !is_at_end()){
            // No progress was made
            report_error(position , "Lexer made no progress during Tokenization");
            advance();
            continue;
        }

    }
    // At the end append a EOF token for betterment of the parser
    tokens.push_back(
        Token{
            SpecialToken::EOF_TOKEN,
            std::string_view{},
            position
        }
    );
    return tokens;
}
