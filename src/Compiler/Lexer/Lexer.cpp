#include "Lexer.hpp"

Lexer::Lexer(std::string_view src)

    :   tokens{} , 
        source_code{src} , 
        current{0} , 
        position{1,1}

{}

bool Lexer::is_at_end() const{
    return current >= source_code.size();
}

char Lexer::peek() const{
    if(is_at_end()){
        return '\0';
    }
    // Inspect the current character without consuming it
    return source_code[current];
}

char Lexer::advance(){
    if(is_at_end()){
        return '\0';
    }
    
    else{
        char current_char = peek();

        if(current_char == '\n'){
            position.line_pos += 1;
            position.col_pos = 1;
        }
        else{
            position.col_pos += 1;
        }
        ++current;
        return current_char;
    }
}


bool Lexer::match(char check_value){
    if(is_at_end()){
        return false;
    }

    char current_char = peek();

    if(check_value == current_char){
        advance();
        return true;
    }

    return false;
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



Token scan_identifier(){
    

}




Token scan_number(){

}
Token scan_string(){

}
Token scan_char(){

}
Token scan_operator(){

}
Token scan_directive(){
    
}




std::vector<Token> Lexer::tokenize(){
    while(!is_at_end()){
        skip_whitespace();

        if(is_at_end()){
            break;
        }

        char current_char = peek();

        

    }


    return tokens;
}

