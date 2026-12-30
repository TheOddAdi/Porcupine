#include "lexer.hpp"
#include <iostream>
int main() {
    Lexer lexer = Lexer("int main() { return 0; }");
    std::vector<Token> tokens = lexer.tokenize();

    for (const Token& token : tokens) {
        std::cout << "Token: " << static_cast<int>(token.kind) << ", Value: " << token.text << ", Line: " << token.line << ", Column: " << token.column << std::endl;
    }
    return 0;
}