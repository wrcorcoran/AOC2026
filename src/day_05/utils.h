#include "src/helpers/utils.h"

inline void octal(int &k)
{
    std::string k_in_octal = std::format("{:o}", k);
    k = std::stoi(k_in_octal);
};

inline void backspace(int &k)
{
    k /= 10;
};

inline void append(int &k, int a)
{
    k = (10 * k) + a;
};

inline void multiply(int &k, int mult)
{
    k *= mult;
};

inline void divide(int &k, int div)
{
    k /= div;
};

inline void replace(int &k, int a, int b)
{
    std::string k_to_str = std::to_string(k);
    // safe because we know a and b will just b numbers
    k = std::stoi(std::regex_replace(k_to_str, std::regex(std::to_string(a)), std::to_string(b)));
};

inline void execute_command(std::string command, int &k)
{
    if (command == "oct")
    {
        octal(k);
    }
    else if (command == "bksp")
    {
        backspace(k);
    }
    else if (command[0] == '*')
    {
        multiply(k, std::stoi(command.substr(1)));
    }
    else if (command[0] == '/')
    {
        divide(k, std::stoi(command.substr(1)));
    }
    else if (command.contains("->"))
    {
        auto pos = command.find("->");
        int a = std::stoi(command.substr(0, pos));
        int b = std::stoi(command.substr(pos + 2));
        replace(k, a, b);
    }
    else
    {
        append(k, std::stoi(command));
    }
}