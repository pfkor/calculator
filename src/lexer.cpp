#include <iostream>
#include <string>
#include <vector>

#include "../include/lexer.h"

// private
bool Lexer::is_end () const {
    return position >= stream.size();
}

char Lexer::peek_char () const {
    if (is_end()) return '\0';
    return stream[position];
}

char Lexer::next_char () {
    if (is_end()) return '\0';
    return stream[position++]; 
}

void Lexer::skip_ws () {
    while (std::isspace(peek_char())) next_char();
}

char_t Lexer::get_char_type (char c) const {
    c = std::tolower(c);

    if (c == '\0')            return char_t::TERMINATOR;
    if (std::isspace(c))      return char_t::WHITESPACE;
    if (c == '0')             return char_t::ZERO;
    if (c == '.')             return char_t::POINT;
    if ('0' < c && c <= '9')  return char_t::DIGIT;
    if ('a' <= c && c <= 'z') return char_t::LETTER;
    if (c == '_')             return char_t::UNDERSCORE;

    if (c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}' || c == '+' ||
    c == '-' || c == '*' || c == '/' || c == '^') return char_t::OPERATOR;

    return char_t::UNDEFINED;
};

Token Lexer::scan_number () {
    Token token;
    state cur_state = state::START;

    while (cur_state != state::END){
        char c = next_char();
        char_t t = get_char_type(c);

        switch(cur_state){
    
        case state::START:
            if (t == char_t::ZERO){
                cur_state = state::LEADING_ZERO;
            } else { // t == char_t::DIGIT
                cur_state = state::INT;
            }
            break;

        case state::LEADING_ZERO:
            if (t == char_t::POINT){
                cur_state = state::FLOAT;
            } else if (t == char_t::OPERATOR || t == char_t::WHITESPACE || t == char_t::TERMINATOR){
                cur_state = state::END;
            } else {
                cur_state = state::INVALID;
            }
            break;
        
        case state::INT:
            if (t == char_t::POINT){
                cur_state = state::FLOAT;
            } else if (t == char_t::OPERATOR || t == char_t::WHITESPACE || t == char_t::TERMINATOR) {
                cur_state = state::END;
            } else if (t != char_t::DIGIT && t != char_t::ZERO){
                cur_state = state::INVALID;
            }
            break;
        
        case state::FLOAT:
            if (t == char_t::OPERATOR || t == char_t::WHITESPACE || t == char_t::TERMINATOR){
                cur_state = state::END;
            } else if (t != char_t::DIGIT && t != char_t::ZERO){
                cur_state = state::INVALID;
            }
            break;

        case state::INVALID:
            if (t == char_t::WHITESPACE || t == char_t::TERMINATOR){
                token.type = lexem_t::INVALID;
                return token;
            }
        }

        if (cur_state != state::END){
            token.lexem += c;
        }
    }

    token.type = lexem_t::NUMBER;
    return token;
}

Token Lexer::scan_identificator () {
    Token token;
    state cur_state = state::IDENTIFICATOR;

    while (cur_state != state::END){
        char c = next_char();
        char_t t = get_char_type(c);

        switch (cur_state){
        case state::IDENTIFICATOR:
            if (t == char_t::OPERATOR || t == char_t::WHITESPACE || t == char_t::TERMINATOR){
                cur_state = state::END;
            } else if (t != char_t::LETTER && t != char_t::UNDERSCORE && t != char_t::DIGIT && t != char_t::ZERO){
                cur_state = state::INVALID;
            }
            break;

        case state::INVALID:
            if (t == char_t::WHITESPACE || t == char_t::TERMINATOR){
                token.type = lexem_t::INVALID;
                return token;
            }
        }

        if (cur_state != state::END){
            token.lexem += std::tolower(c);
        }
    }

    token.type = lexem_t::IDENTIFICATOR;
    return token;
}

Token Lexer::scan_operator () {
    Token token;
    token.lexem = peek_char();
    token.type = lexem_t::OPERATOR;
    return token;
}

Token Lexer::skip_invalid () {
    Token token;
    token.type = lexem_t::INVALID;
    
    char c = next_char();
    char_t t = get_char_type(c);

    while (t != char_t::WHITESPACE && t != char_t::TERMINATOR){
        token.lexem += c;
        c = next_char();
        t = get_char_type(c);
    }
    return token;
}

// public

Lexer::Lexer (std::string exp) : stream(exp) {
    skip_ws();
};

Token Lexer::next () {
    Token token = peek();
    position += token.lexem.size();
    skip_ws();
    return token;
}

Token Lexer::peek () {
    size_t token_start = position;
    Token token;

    char_t type = get_char_type(peek_char());
    
    switch (type) {
    case char_t::TERMINATOR: token = {"\0", lexem_t::EOEX}; break;
    case char_t::ZERO:     token = scan_number(); break;
    case char_t::DIGIT:   token = scan_number(); break;
    case char_t::LETTER:   token = scan_identificator(); break;
    case char_t::OPERATOR: token = scan_operator(); break;
    default: token = skip_invalid(); break;
    }

    position = token_start;
    return token;
}
