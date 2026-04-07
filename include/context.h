#pragma once

#include <string>
#include <unordered_map>
#include <functional>

class Context {
private:
    std::unordered_map<std::string, double> constants;
    std::unordered_map<std::string, std::function<double(double)>> functions;

public:
    Context();

    void set_constant (std::string id, double v);
    void set_function (std::string id, std::function<double(double)> f);

    bool has_constant (std::string id) const;
    bool has_function (std::string id) const;

    double get (std::string id) const;
    double get (std::string id, double arg) const;
};