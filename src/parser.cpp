#include <iostream>
#include <string>
#include <vector>
#include <stdexcept> 

#include "../include/parser.h"

std::unique_ptr<ASTNode> Parser::parse () {
    auto tree = parse_expr(0);

    Token last = lexer.peek();
    if (last.type != lexem_t::EOEX){
        throw std::invalid_argument("Invalid bracket sequence!\n");
    }
    return tree;
}

std::unique_ptr<ASTNode> Parser::parse_expr (double min_bp) {
    
    Token tok = lexer.peek();

    std::unique_ptr<ASTNode> lhs;
    
    if (tok.lexem == "("){
        lexer.next();
        lhs = parse_expr(0);

        Token close = lexer.peek();
        if (close.lexem != ")"){
            throw std::invalid_argument("Expected ')'");
        }
        lexer.next();

    }
    else if (tok.lexem == "+" || tok.lexem == "-"){
        lexer.next();
        auto op = std::make_unique<OperationNode>(tok.lexem);
        auto rhs = parse_expr(0);

        op->set_left(std::make_unique<NumberNode>("0"));
        op->set_right(std::move(rhs));
        lhs = std::move(op);

    }
    else {
        lhs = parse_atom();
    }

    tok = lexer.peek();

    while (tok.type != lexem_t::EOEX && tok.lexem != ")"){
        if (tok.type != lexem_t::OPERATOR){
            throw std::invalid_argument("Operator expected!");
        }
        
        auto op = std::make_unique<OperationNode>(tok.lexem);
        std::pair<double, double> bp = get_binding_pow(tok);

        if (bp.first == -1 || bp.second == -1) throw std::invalid_argument("Unknown operation! " + op->get_name());
        if (bp.first < min_bp) break;

        lexer.next();
        auto rhs = parse_expr(bp.second);

        op->set_left(std::move(lhs));
        op->set_right(std::move(rhs));
        lhs = std::move(op);
        
        tok = lexer.peek();
    }
    return lhs; 
}

std::unique_ptr<ASTNode> Parser::parse_atom () {
    auto token = lexer.peek();

    if (token.type == lexem_t::NUMBER){
        lexer.next();
        return std::make_unique<NumberNode>(token.lexem);
    }
    if (token.type == lexem_t::IDENTIFICATOR){
        if (is_system_func(token.lexem)){
            lexer.next();
            
            Token open = lexer.peek();
            if (open.lexem != "("){
                throw std::invalid_argument("Expected '(' after " + token.lexem);
            }
            lexer.next();

            auto arg = parse_expr(0);

            Token close = lexer.peek();
            if (close.lexem != ")"){
                throw std::invalid_argument("Expected ')'");
            }
            lexer.next();

            auto func = std::make_unique<FunctionNode> (token.lexem);
            func->set_left(std::move(arg));
            return func;
        }
        lexer.next();
        return std::make_unique<VariableNode>(token.lexem);
    }
    throw std::invalid_argument("Invalid expression!");
}

bool Parser::is_system_func (std::string lexem) const {
    return  (lexem == "sin"  || lexem == "cos"  || lexem == "tan"  ||
             lexem == "asin" || lexem == "acos" || lexem == "atan" ||
             lexem == "exp"  || lexem == "log"  || lexem == "sqrt");
}

std::pair<double, double> Parser::get_binding_pow (Token token) const {
    if (token.lexem == "+" || token.lexem == "-"){
        return {1, 1.1};
    }
    if (token.lexem == "*" || token.lexem == "/"){
        return {2, 2.1};
    }
    if (token.lexem == "^"){
        return {3.1, 3};
    }
    if (token.lexem == "("){
        return {4, 4.1};
    }
    return {-1, -1};
}