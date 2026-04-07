#include <iostream>
#include <sstream>
#include <fstream>

#include <string>
#include <vector>

#include <memory>

#include <chrono>

#include "../include/parser.h"

#define E_CMD "evaluate"
#define D_CMD "derivative"
#define ED_CMD "evaluate_derivative"

int main (int argn, char* argv[]){
    if (argn > 1){
        if (argn > 2){
            std::cout << "Usage: ./calculator                  for console input\n";
            std::cout << "       ./calculator <filepath>       for file input\n"; 
        }

        std::string filepath = argv[1];
        std::ifstream file(filepath);
        
        std::string line;
        if (file.is_open()){
            size_t counter = 1;
            while (std::getline(file, line)){
                auto time_start = std::chrono::high_resolution_clock::now();
                std::cout << "===================\n";
                std::cout << "Test #" << counter << "\n";
                std::cout << line << "\n";
                
                std::string command;
                std::istringstream iss (line);
                iss >> command;
                if (command != E_CMD && command != D_CMD && command != ED_CMD){
                    std::cout << "ERROR Unknown mode: " << command << "\n";
                } else {
                    size_t n; double value;
                    std::vector<std::string> variables;
                    Context ctx;
                    
                    iss >> n;
                    variables.resize(n);
                    if (n > 0){
                        for (size_t i = 0; i < n; ++i) iss >> variables[i];
                        for (size_t i = 0; i < n; ++i){
                            iss >> value;
                            try {
                                ctx.set_constant(variables[i], value);
                            } catch (const std::exception& e){
                                std::cout << "ERROR " << e.what() << "\n";
                            }
                        }
                    }

                    std::string expression;
                    std::getline(iss, expression);

                    Lexer lexer (expression);
                    Parser parser (lexer);
                    std::unique_ptr<ASTNode> tree;

                    try {
                        tree = parser.parse();
                        if (command == E_CMD){
                            double value = tree->eval(ctx);
                            std::cout << value << "\n";
                        } else {
                            if (n == 0) throw std::invalid_argument("No variables to differentiate!");
                            std::string d_expression = tree->derivative(variables[0]);
                            
                            if (command == D_CMD){
                                std::cout << d_expression << "\n";
                            } else {   
                                Lexer d_lexer (d_expression);
                                Parser d_parser (d_lexer);
                                std::unique_ptr<ASTNode> d_tree = d_parser.parse();
                                double value = d_tree->eval(ctx);                       
                                std::cout << value << "\n";                        
                            }
                        }
                    } catch (const std::exception& e) {
                        std::cout << "ERROR " << e.what() << "\n";
                    }

                }

                std::cout << "-------------------\n";
                auto time_end = std::chrono::high_resolution_clock::now();
                auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(time_end - time_start);
                std::cout << duration.count() << " ms\n";
                std::cout << "-------------------\n\n";
                ++counter;
            }
        } else {
            std::cout << "ERROR Unable to open file: " << filepath << "\n";
            return 1;
        }

    } else {
        std::string line;
        std::getline(std::cin, line);
        std::istringstream iss (line);

        std::string command;
        iss >> command;
        if (command != E_CMD && command != D_CMD && command != ED_CMD){
            std::cout << "ERROR Unknown mode: " << command << "\n";
            std::cout << "Usage: " << E_CMD << " / " << D_CMD << " / " << ED_CMD << "\n";
        }

        Context ctx;

        std::getline(std::cin, line);
        iss.clear(); iss.str(line);

        size_t n;
        std::vector<std::string> variables;
        
        iss >> n;
        variables.resize(n);

        if (n > 0){
            
            std::getline(std::cin, line);
            iss.clear(); iss.str(line);

            for (size_t i = 0; i < n; ++i){
                iss >> variables[i];    
            }

            std::getline(std::cin, line);
            iss.clear(); iss.str(line);

            double value;
            for (size_t i = 0; i < n; ++i){
                iss >> value;
                try {
                    ctx.set_constant(variables[i], value);
                } catch (const std::exception& e){
                    std::cout << "ERROR " << e.what() << "\n";
                    return 1;
                }
            }
        }

        std::getline(std::cin, line);

        Lexer lexer (line);
        Parser parser (lexer);
        std::unique_ptr<ASTNode> tree;

        try {
            tree = parser.parse();
        } catch (const std::exception& e){
            std::cout << "ERROR " << e.what() << "\n";
            return 1;
        }

        if (command == E_CMD){
            try {
                double exp_value = tree->eval(ctx);
                std::cout << exp_value << "\n";
            } catch (const std::exception& e ){
                std::cout << "ERROR " << e.what() << "\n";
                return 1;
            }
        } else {
            try {
                std::string derivative_exp = tree->derivative(variables[0]);
                
                if (command == D_CMD){ 
                    std::cout << derivative_exp << "\n";
                } else { // ED_CMD
                    Lexer d_lexer (derivative_exp);
                    Parser d_parser (d_lexer);
                    auto d_tree = d_parser.parse();
                    double d_value = d_tree->eval(ctx);
                    std::cout << d_value << "\n";
                }
            } catch (const std::exception& e){
                std::cout << "ERROR " << e.what() << "\n";
            }
        }
    }

    return 0;
}

// int main() {
//     std::string command;
//     std::getline(std::cin, command);

//     if (command != "evaluate" && command != "derivative" && command != "evaluate_derivative"){
//         std::cout << "ERROR Unknown mode!\n";
//         std::cout << "Usage: evaluate / derivative / evaluate_derivative\n";
//         return 1;
//     }

//     std::string line;
//     std::getline(std::cin, line);
//     std::istringstream iss (line);
    
//     size_t n;
//     iss >> n;

//     std::vector<std::string> variables(n);
//     Context ctx;

//     std::getline(std::cin, line);
//     iss.clear();
//     iss.str(line);
//     for (size_t i = 0; i < n; ++i) {
//         iss >> variables[i];        
//     }

//     std::getline(std::cin, line);
//     iss.clear();
//     iss.str(line);
//     for (size_t i = 0; i < n; ++i) {
//         double value;
//         iss >> value;
    
//         try {
//             ctx.set_constant(variables[i], value);
//         } catch (const std::invalid_argument& e) {
//             std::cerr << "ERROR " << e.what() << "\n";
//             return 1;
//         }
//     }

//     std::string expression;
//     std::getline(std::cin, expression);

//     Lexer lexer(expression);
//     Parser parser(lexer);

//     std::unique_ptr<ASTNode> tree;
//     try {
//         tree = parser.parse();
//     } catch(const std::invalid_argument& e) {
//         std::cerr << "ERROR " << e.what() << "\n";
//         return 1;
//     }

//     if (command == "evaluate"){
//         std::cout << "\n";
//         tree->print();

//         double answer;
//         try {
//             answer = tree->eval(ctx);
//         } catch (const std::runtime_error& e){
//             std::cout << "ERROR " << e.what() << "\n";
//         }
//         std::cout << answer << "\n";
//     }
//     else if (command == "derivative"){
//         std::string answer;
//         try {
//             answer = tree->derivative("x");
//         } catch (const std::runtime_error& e){
//             std::cout << "ERROR " << e.what() << "\n";
//         }
//         std::cout << answer << "\n";
//     }
//     else if (command == "evaluate_derivative"){
//         std::string derivative_exp;
//         try {
//             derivative_exp = tree->derivative("x");
//         } catch (const std::runtime_error& e){
//             std::cout << "ERROR " << e.what() << "\n";
//         }

//         Lexer der_lexer(derivative_exp);
//         Parser der_parser(der_lexer);

//         std::unique_ptr<ASTNode> der_tree;
//         try {
//             der_tree = der_parser.parse();
//         } catch(const std::invalid_argument& e) {
//             std::cerr << "ERROR " << e.what() << "\n";
//             return 1;
//         }
        
//         double answer;
//         try {
//             answer = der_tree->eval(ctx);
//         } catch (const std::runtime_error& e){
//             std::cout << "ERROR " << e.what() << "\n";
//         }
//         std::cout << answer << "\n";
//     }

//     return 0;
// }