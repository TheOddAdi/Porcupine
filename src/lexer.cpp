#include <string>
#include <vector>
#include <cctype>
#include "lexer.hpp"


char Lexer::advance() {
    char c;
    if (currIndex >= sourceCode.length()) {
        c = '\0';
    } else {
        c = sourceCode[currIndex];
        currIndex++;
        if (c == '\n') {
            currLine++;
            currColumn = 1;
        } else {
            currColumn += 1;
        }
    }
    return c;
}

char Lexer::peek() {
    char c;
    if (currIndex >= sourceCode.length()) {
        c = '\0';
    } else {
        c = sourceCode[currIndex];
    }
    return c;
}

char Lexer::peekNext() {
    char c;
    if (currIndex + 1 >= sourceCode.length()) {
        c = '\0';
    } else {
        c = sourceCode[currIndex + 1];
    }
    return c;
}

char Lexer::peekNextNext() {
    char c;
    if (currIndex + 2 >= sourceCode.length()) {
        c = '\0';
    } else {
        c = sourceCode[currIndex + 2];
    }
    return c;
}

void Lexer::skipWhitespace() {
    while (std::isspace(static_cast<unsigned char>(peek()))) {
        advance();
    }
}

void Lexer::skipComments() {
    char c;
    if (peek() == '/' && peekNext() == '/') {
        c = advance();
        c = advance();
        while (c != '\n' && c != '\0') {
            c = advance();
        }
    } else if (peek() == '/' && peekNext() == '*') {
        advance();
        advance();
        bool commentEndFound = false;
        while (!commentEndFound) {
            if (peek() == '\0') {
                break;
            }
            if (peek() == '*' && peekNext() == '/') {
                commentEndFound = true;
                advance();
                advance();
            } else {
                advance();
            }
        }
    }
}

bool Lexer::isIdentifierStart(char c) {
    if (std::isalpha(static_cast<unsigned char>(c))) {
        return true;
    }
    return false;
}

bool Lexer::isIdentifierPart(char c) {
    if (std::isalnum(static_cast<unsigned char>(c)) || c == '_') {
        return true;
    }
    return false;
}

bool Lexer::isPunctuation(char c) {
    std::string punctuation = ".,;:(){}[]+-*/%&|^!=<>?";
    return punctuation.find(c) != std::string::npos;
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (peek() != '\0') {
        printf("Current char: %c\n", peek());
        while (std::isspace(static_cast<unsigned char>(peek())) || (peek() == '/' && (peekNext() == '/' || peekNext() == '*'))) {
            skipWhitespace();
            skipComments();
        }
        if (peek() == '\0') {
            break;
        }
        if (isIdentifierStart(peek())) {
            int startLine = currLine;
            int startColumn = currColumn;
            char c;
            std::string s = "";
            while (isIdentifierPart(peek())) {
                c = advance();
                s += c;
            }

            if (s == "int") {
                tokens.push_back(Token{TokenKind::IntToken, s, startLine, startColumn});
            } else if (s == "float") {
                tokens.push_back(Token{TokenKind::FloatToken, s, startLine, startColumn});
            } else if (s == "char") {
                tokens.push_back(Token{TokenKind::CharToken, s, startLine, startColumn});
            } else if (s == "bool") {
                tokens.push_back(Token{TokenKind::BoolToken, s, startLine, startColumn});
            } else if (s == "string") {
                tokens.push_back(Token{TokenKind::StringToken, s, startLine, startColumn});
            } else if (s == "var") {
                tokens.push_back(Token{TokenKind::VarToken, s, startLine, startColumn});
            } else if (s == "type") {
                tokens.push_back(Token{TokenKind::TypeToken, s, startLine, startColumn});
            } else if (s == "unsigned") {
                tokens.push_back(Token{TokenKind::UnsignedToken, s, startLine, startColumn});
            } else if (s == "return") {
                tokens.push_back(Token{TokenKind::ReturnToken, s, startLine, startColumn});
            } else if (s == "if") {
                tokens.push_back(Token{TokenKind::IfToken, s, startLine, startColumn});
            } else if (s == "else") {
                tokens.push_back(Token{TokenKind::ElseToken, s, startLine, startColumn});
            } else if (s == "do") {
                tokens.push_back(Token{TokenKind::DoToken, s, startLine, startColumn});
            } else if (s == "while") {
                tokens.push_back(Token{TokenKind::WhileToken, s, startLine, startColumn});
            } else if (s == "for") {
                tokens.push_back(Token{TokenKind::ForToken, s, startLine, startColumn});
            } else if (s == "break") {
                tokens.push_back(Token{TokenKind::BreakToken, s, startLine, startColumn});
            } else if (s == "continue") {
                tokens.push_back(Token{TokenKind::ContinueToken, s, startLine, startColumn});
            } else if (s == "compare") {
                tokens.push_back(Token{TokenKind::CompareToken, s, startLine, startColumn});
            } else if (s == "case") {
                tokens.push_back(Token{TokenKind::CaseToken, s, startLine, startColumn});
            } else if (s == "default") {
                tokens.push_back(Token{TokenKind::DefaultToken, s, startLine, startColumn});
            } else if (s == "void") {
                tokens.push_back(Token{TokenKind::VoidToken, s, startLine, startColumn});
            } else if (s == "nullptr") {
                tokens.push_back(Token{TokenKind::NullPtrToken, s, startLine, startColumn});
            } else if (s == "const") {
                tokens.push_back(Token{TokenKind::ConstToken, s, startLine, startColumn});
            } else if (s == "i8") {
                tokens.push_back(Token{TokenKind::I8Token, s, startLine, startColumn});
            } else if (s == "i16") {
                tokens.push_back(Token{TokenKind::I16Token, s, startLine, startColumn});
            } else if (s == "i32") {
                tokens.push_back(Token{TokenKind::I32Token, s, startLine, startColumn});
            } else if (s == "i64") {
                tokens.push_back(Token{TokenKind::I64Token, s, startLine, startColumn});
            } else if (s == "u8") {
                tokens.push_back(Token{TokenKind::U8Token, s, startLine, startColumn});
            } else if (s == "u16") {
                tokens.push_back(Token{TokenKind::U16Token, s, startLine, startColumn});
            } else if (s == "u32") {
                tokens.push_back(Token{TokenKind::U32Token, s, startLine, startColumn});
            } else if (s == "u64") {
                tokens.push_back(Token{TokenKind::U64Token, s, startLine, startColumn});
            } else if (s == "true" || s == "false") {
                tokens.push_back(Token{TokenKind::BoolLiteralToken, s, startLine, startColumn});
            } else {
                tokens.push_back(Token{TokenKind::IdentifierToken, s, startLine, startColumn});
            }
        } else if (isPunctuation(peek())) {
            // Handle other token types (literals, operators, punctuation, etc.)
            int startLine = currLine;
            int startColumn = currColumn;
            char c = advance();
            std::string s = "";
            s += c;

            if (s == "(") {
                tokens.push_back(Token{TokenKind::LParenToken, s, startLine, startColumn});
            } else if (s == ")") {
                tokens.push_back(Token{TokenKind::RParenToken, s, startLine, startColumn});
            } else if (s == "{") {
                tokens.push_back(Token{TokenKind::LBraceToken, s, startLine, startColumn});
            } else if (s == "}") {
                tokens.push_back(Token{TokenKind::RBraceToken, s, startLine, startColumn});
            } else if (s == "[") {
                tokens.push_back(Token{TokenKind::LBracketToken, s, startLine, startColumn});
            } else if (s == "]") {
                tokens.push_back(Token{TokenKind::RBracketToken, s, startLine, startColumn});
            } else if (s == ";") {
                tokens.push_back(Token{TokenKind::SemicolonToken, s, startLine, startColumn});
            } else if (s == ",") {
                tokens.push_back(Token{TokenKind::CommaToken, s, startLine, startColumn});
            } else if (s == ":") {
                tokens.push_back(Token{TokenKind::ColonToken, s, startLine, startColumn});
            } else if (s == ".") {
                tokens.push_back(Token{TokenKind::DotToken, s, startLine, startColumn});
            }
        } else if (std::isdigit(static_cast<unsigned char>(peek()))) {
            // Handle numeric literals
            int startLine = currLine;
            int startColumn = currColumn;
            std::string s = "";
            while (std::isdigit(static_cast<unsigned char>(peek()))) {
                s += advance();
            }
            if (peek() == '.') {
                s += advance(); // consume the dot
                while (std::isdigit(static_cast<unsigned char>(peek()))) {
                    s += advance();
                }
                tokens.push_back(Token{TokenKind::FloatLiteralToken, s, startLine, startColumn});
            } else {
                tokens.push_back(Token{TokenKind::IntLiteralToken, s, startLine, startColumn});
            }
        } else {
            advance(); // Skip unrecognized characters
        }
    }
    tokens.push_back(Token{TokenKind::EOFToken, "EOF", currLine, currColumn});

    return tokens;
}