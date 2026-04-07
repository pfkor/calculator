#include <memory>
#include <cmath>
#include <limits>
#include <iostream>

#include "../include/ast.h"

std::string ASTNode::get_name () const {
    return name;
}

node_t ASTNode::get_type () const {
    return type;
}

double ASTNode::get_value () const {
    return value;
}

ASTNode* ASTNode::get_left () const {
    return left.get();
}

ASTNode* ASTNode::get_right () const {
    return right.get();
}

void ASTNode::set_left (std::unique_ptr<ASTNode> node) {
    left = std::move(node);
}

void ASTNode::set_right (std::unique_ptr<ASTNode> node) {
    right = std::move(node);
}

void ASTNode::print_node (size_t depth) const {
    std::cout << "\t";
    for (size_t i = 0; i != depth; ++i) std::cout << " |";
    std::cout << ((depth == 0) ? " " : "-") << get_name() << "\n";

    if (get_left() != nullptr) get_left()->print_node(depth + 1);
    if (get_right() != nullptr) get_right()->print_node(depth + 1);
}

void ASTNode::print () const {
    std::cout << "AST:\n";
    print_node(0);
}

// evaluate

double NumberNode::eval (const Context& ctx) const {
    return get_value();
}

double VariableNode::eval (const Context& ctx) const {
    return ctx.get(get_name());
}

double OperationNode::eval (const Context& ctx) const {
    double left_val = get_left()->eval(ctx);
    double right_val = get_right()->eval(ctx);

    switch (get_name()[0]){
        case '+': return left_val + right_val;
        case '-': return left_val - right_val;
        case '*': return left_val * right_val;
        case '/':
            if (right_val == 0){
                throw std::runtime_error("Division by zero!");
                return 0;
            }
            return left_val / right_val;
        case '^': return std::pow(left_val, right_val);
    }
}

double FunctionNode::eval (const Context& ctx) const {
    double arg_val = get_left()->eval(ctx);
    double e = std::numeric_limits<double>::epsilon();

    if (arg_val < e && get_name() == "sqrt"){
        throw std::runtime_error("Square root of: " + std::to_string(arg_val));
        // return 0;
    }
    
    if (arg_val < e && get_name() == "log"){
        throw std::runtime_error("Logarithm of: " + std::to_string(arg_val));
        return 0;
    }

    if ((arg_val < -1 || arg_val > 1) && (get_name() == "asin" || get_name() == "acos")){
        throw std::runtime_error("Argument of " + get_name() + " is not in [-1;1] interval!");
        return 0;
    }

    if (!ctx.has_function(get_name())){
        throw std::runtime_error("Unknown function: " + get_name());
    }
    return ctx.get(get_name(), arg_val);
}

// derivative

std::string NumberNode::expression () const {
    return get_name();
}
std::string NumberNode::derivative (std::string var) const {
    return "0";
}

std::string VariableNode::expression () const {
    return get_name();
}
std::string VariableNode::derivative (std::string var) const {
    return (get_name() == var) ? "1" : "0";
}

std::string OperationNode::expression () const {
    std::string left_exp = get_left()->expression();
    std::string right_exp = get_right()->expression();

    std::string result;
    switch(get_name()[0]){
        case '+': result = left_exp + " + " + right_exp; break;
        case '-': result = left_exp + " - " + right_exp; break;
        case '*': result = left_exp + " * " + right_exp; break;
        case '/': result = left_exp + " / " + right_exp; break;
        case '^': result = left_exp + " ^ " + right_exp; break;
    }
    return "(" + result + ")";
}
std::string OperationNode::derivative (std::string var) const {
    std::string left_exp = get_left()->expression();
    std::string right_exp = get_right()->expression();

    std::string left_der = get_left()->derivative(var);
    std::string right_der = get_right()->derivative(var);

    std::string result;
    switch (get_name()[0]){
        case '+': result = left_der + " + " + right_der; break;
        case '-': result = left_der + " - " + right_der; break;
        case '*': result = left_der + " * " + right_exp + " + " + left_exp + " * " + right_der; break;
        case '/': result = "(" + left_der + " * " + right_exp + " - " + left_exp + " * " + right_der + ")/" + right_exp + "^2"; break;
        case '^': 
            if (get_right()->get_type() == node_t::NUMBER){
                result = right_exp + " * " + left_der + " * " + left_exp + " ^ (" + std::to_string(get_right()->get_value() - 1) + ")";
            } else {
                result = "(" + left_exp + " ^ " + right_exp + ") * (" + right_der + " * log(" + left_exp + ") + (" + right_exp + " * " + left_der + ")/" + left_exp + ")";
            }
            break;
    }   

    return "(" + result + ")";
}

std::string FunctionNode::expression () const {
    return get_name() + "(" + get_left()->expression() + ")";
};
std::string FunctionNode::derivative (std::string var) const {
    std::string exp = get_left()->expression();
    std::string der = get_left()->derivative(var);

    std::string func = get_name(), result;
    if (func == "sin"){
        result = der + " * cos(" + exp + ")";
    }
    if (func == "cos"){
        result = der + " * -sin(" + exp + ")";
    }
    if (func == "tan"){
        result = der + " / cos(" + exp + ")^2";
    }

    if (func == "asin"){
        result = der + " / sqrt(1 - (" + exp + ")^2)";
    }
    if (func == "acos"){
        result = "-" + der + " / sqrt(1 - (" + exp + ")^2)";
    }
    if (func == "atan"){
        result = der + " / (1 + (" + exp + ")^2)";
    }

    if (func == "exp"){
        result = der + " * exp(" + exp + ")";
    }
    if (func == "log"){
        result = der + " / " + exp;
    }
    if (func == "sqrt"){
        result = der + " / (2 * sqrt(" + exp + "))";
    }

    return "(" + result + ")";
};