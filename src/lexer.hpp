#pragma once
#include <string>
#include <vector>
#include "token.hpp"

class Lexer {
private:
    std::string sourceCode;
    int currIndex = 0;
    int currLine = 1;
    int currColumn = 1;

    char advance();
    char peek();
    char peekNext();
    char peekNextNext();
    void skipWhitespace();
    void skipComments();
    bool isIdentifierStart(char c);
    bool isIdentifierPart(char c);
    bool isPunctuation(char c);

public:
    Lexer(std::string code) : sourceCode(code) {

    }
    std::vector<Token> tokenize();
};