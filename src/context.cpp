#include <cmath>
#include <stdexcept>
#include <iostream>

#include "../include/context.h"

Context::Context () {
    constants["pi"] = 3.1415926;
    constants["e"] = 2.7182818;

    functions["sin"] = [](double x){return std::sin(x); };
    functions["cos"] = [](double x){return std::cos(x); };
    functions["tan"] = [](double x){return std::tan(x); };
    
    functions["asin"] = [](double x){return std::asin(x); };
    functions["acos"] = [](double x){return std::acos(x); };
    functions["atan"] = [](double x){return std::atan(x); };
    
    functions["exp"] = [](double x){return std::exp(x); };
    functions["log"] = [](double x){return std::log(x); };
    
    functions["sqrt"] = [](double x){return std::sqrt(x);};    
}

void Context::set_constant (std::string id, double v){
    if (!has_constant(id) && !has_function(id)){
        constants[id] = v;
    } else {
        throw std::invalid_argument("Reserved name: " + id);
    }
}

void Context::set_function (std::string id, std::function<double(double)> f){
    if (!has_constant(id) && !has_function(id)){
        functions[id] = f;
    } else {
        throw std::invalid_argument("Reserved name: " + id);
    }
}

bool Context::has_constant (std::string id) const{
    return constants.find(id) != constants.end();
}

bool Context::has_function (std::string id) const{
    return functions.find(id) != functions.end();
}

double Context::get (std::string id) const{
    if (has_constant(id)){
        return constants.find(id)->second;
    } else {
        throw std::runtime_error("Unknown variable: " + id);
    }
}

double Context::get (std::string id, double arg) const{
    if (has_function(id)){
        auto f = functions.find(id)->second;
        return f(arg);
    } else {
        throw std::runtime_error("Unknown function: " + id);
    }
}