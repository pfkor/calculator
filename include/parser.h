#pragma once

#include <memory>

#include "./lexer.h"
#include "./ast.h"


class Parser {
private:
    Lexer lexer;
    std::vector<Token> tokens;

    // bool brackets_valid (std::vector<Token> tokens) const;
    bool is_system_func (std::string) const;
    std::pair<double, double> get_binding_pow (Token) const;

    std::unique_ptr<ASTNode> parse_atom ();
    std::unique_ptr<ASTNode> parse_expr (double);

    // void get_tokens ();

public:
    Parser (Lexer& l) : lexer(l) {};
    std::unique_ptr<ASTNode> parse ();
};