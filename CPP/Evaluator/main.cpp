#include <iostream>
#include "src.h"

int main(int argc, char* argv[]) {
    if (argc < 2){
        return 1;
    }
    std::string expression = argv[1];
    Parser parser;
    double result = parser.evaluateExpression(expression);
    std::cout << "Result: " << result << std::endl;
    return 0;
    
}