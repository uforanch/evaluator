#include <iostream>
#include "src.h"

int main() {
    std::cout << "Hello, World!" << std::endl;
    return 0;
    Parser p = Parser();
    Tokenizer t = Tokenizer("3 + 5 * ( 2 - 8 )");
    
}