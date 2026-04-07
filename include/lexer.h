#pragma once

#include <string>

enum class char_t {
    TERMINATOR, WHITESPACE,
    DIGIT, ZERO, POINT,
    LETTER, UNDERSCORE,
    OPERATOR,
    UNDEFINED,
};

enum class state {
    START,
    LEADING_ZERO, INT, FLOAT,
    IDENTIFICATOR,
    END, INVALID, 
};

enum class lexem_t {
    OPERATOR, NUMBER, IDENTIFICATOR,
    INVALID, EOEX,
};

struct Token {
    std::string lexem;
    lexem_t type;
};

class Lexer {
private:
    std::string stream;
    size_t position = 0;

    bool is_end () const;
    char peek_char () const;
    char next_char ();
    void skip_ws ();
    char_t get_char_type (char c) const;

    Token scan_number ();
    Token scan_identificator ();
    Token scan_operator ();
    Token skip_invalid ();
public:
    explicit Lexer (std::string exp);

    Token next ();
    Token peek ();
};