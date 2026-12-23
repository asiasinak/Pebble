// #include <iostream>
// #include <string_view>

// #include "Lexer.hpp"

// void run_test(std::string_view test_name,
//               std::string_view source){

//     std::cout << "\n========== " << test_name
//               << " ==========\n";

//     Lexer lexer{source};

//     lexer.test_scan_char();

//     const auto& errors = lexer.get_errors();

//     std::cout << "\nTotal errors: " << errors.size() << '\n';

//     for(const auto& error : errors){

//         std::cout << "Error: " << error.error_message << '\n';

//         std::cout << "Line: "
//                   << error.error_position.line_pos
//                   << ", Column: "
//                   << error.error_position.col_pos
//                   << "\n\n";
//     }
// }

// int main(){

//     run_test("Valid alphabetic character", "'A'");
//     run_test("Valid special character", "'!'");
//     run_test("Valid escape sequence", "'\\n'");

//     run_test("Empty character literal", "''");
//     run_test("Multiple characters", "'AB'");
//     run_test("Multiple characters without closing quote", "'ABC");

//     run_test("Unterminated character literal", "'A");
//     run_test("Invalid escape sequence", "'\\q'");

//     run_test("Actual newline", "'A\nB'");

//     run_test("Trailing backslash", "'\\");

//     return 0;
// }



#include <iostream>
#include <string_view>

#include "Lexer.hpp"

int main(){

    std::string_view source = "'A' 'AB' 'B'";

    Lexer lexer{source};

    std::cout << "========== Character Recovery Test ==========\n";

    lexer.test_char_recovery();

    const auto& errors = lexer.get_errors();

    std::cout << "\n========== Errors ==========\n";
    std::cout << "Total errors: " << errors.size() << '\n';

    for(const auto& error : errors){

        std::cout << "Error: " << error.error_message << '\n';

        std::cout << "Line: "
                  << error.error_position.line_pos
                  << ", Column: "
                  << error.error_position.col_pos
                  << "\n\n";
    }

    return 0;
}