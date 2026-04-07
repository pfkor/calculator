#pragma once

#include <string>
#include <cmath>

#include "./context.h"

enum class node_t {
    DEFAULT, NUMBER, VARIABLE, OPERAION, FUNCTION,
};

class ASTNode {
    std::string name;
    node_t type = node_t::DEFAULT;
    double value = 0;

    std::unique_ptr<ASTNode> left = nullptr;
    std::unique_ptr<ASTNode> right = nullptr;

    void print_node (size_t depth) const;

public:
    ASTNode (std::string str, node_t t, double v) : name(str), type(t), value(v) {};
    virtual ~ASTNode () = default;

    std::string get_name () const;
    node_t get_type () const;
    double get_value () const;

    ASTNode* get_left () const;
    ASTNode* get_right () const;

    void set_left (std::unique_ptr<ASTNode> node);
    void set_right (std::unique_ptr<ASTNode> node);

    void print () const;

    virtual double eval (const Context& ctx) const = 0;
    virtual std::string expression () const = 0;
    virtual std::string derivative (std::string var) const = 0;
};

class NumberNode : public ASTNode {
public:
    NumberNode (std::string str) : ASTNode(str, node_t::NUMBER, std::stod(str)) {};
    double eval (const Context& ctx) const override;
    std::string expression () const override;
    std::string derivative (std::string var) const override;
};

class VariableNode : public ASTNode {
public:
    VariableNode (std::string str) : ASTNode(str, node_t::VARIABLE, 0) {};
    double eval (const Context& ctx) const override;
    std::string expression () const override;
    std::string derivative (std::string var) const override;
};

class OperationNode : public ASTNode {
public:
    OperationNode (std::string str) : ASTNode(str, node_t::OPERAION, 0) {};
    double eval (const Context& ctx) const override;
    std::string expression () const override;
    std::string derivative (std::string var) const override;
};

class FunctionNode : public ASTNode {
public:
    FunctionNode (std::string str) : ASTNode(str, node_t::FUNCTION, 0) {};
    double eval (const Context& ctx) const override;
    std::string expression () const override;
    std::string derivative (std::string var) const override;
};