#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include "../src.h"
#include <catch2/matchers/catch_matchers.hpp>

TEST_CASE("Example Test") {
    REQUIRE(1 + 1 == 2);
}

TEST_CASE("Tokenizer1"){
    std::cout << "Running Tokenizer" << std::endl;
    Tokenizer tokenizer("3 + 5 * ( 2 - 8 )");
    Token token = tokenizer.getNextToken();

    std::cout << token.value << std::endl;
    REQUIRE(token.type == Token::NUMBER);
    REQUIRE(token.value == "3");


    token = tokenizer.getNextToken();

    std::cout << token.value << std::endl;
    REQUIRE(token.type == Token::OPERATOR);
    REQUIRE(token.value == "+");


    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::NUMBER);
    REQUIRE(token.value == "5");

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::OPERATOR);
    REQUIRE(token.value == "*");

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::LPAREN);

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::NUMBER);
    REQUIRE(token.value == "2");

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::OPERATOR);
    REQUIRE(token.value == "-");
    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::NUMBER);
    REQUIRE(token.value == "8");

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::RPAREN);

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::END);
}

TEST_CASE("Parser1"){
    //Tokenizer tokenizer("))");
    REQUIRE_THROWS_WITH(Parser().parse_expression("))"), "Mismatched parentheses");
}

TEST_CASE("Parser2"){
    //Tokenizer tokenizer("()");
    REQUIRE_THROWS_WITH(Parser().parse_expression("()"), "Empty parentheses");
}

TEST_CASE("Parser3"){
    //Tokenizer tokenizer("(+3)");
    REQUIRE_THROWS_WITH(Parser().parse_expression("(+3)"), "Operator cannot follow left parenthesis");
}

TEST_CASE("Parser4"){
    //Tokenizer tokenizer("(3+)");
    REQUIRE_THROWS_WITH(Parser().parse_expression("(3+)"), "Missing operand before right parenthesis");
}



TEST_CASE("Evaluate01"){
    Parser parser = Parser();
    double result = parser.evaluateExpression("3 + 5 * ( 2 - 8 )");
    REQUIRE(result == -27);
}
    


TEST_CASE("Evaluate02"){
    Parser parser = Parser();
    double result = parser.evaluateExpression("45/9/5");
    REQUIRE(result == 1);
}

TEST_CASE("Evaluate03"){
    Parser parser = Parser();
    double result = parser.evaluateExpression("3");
    REQUIRE(result == 3);
}

TEST_CASE("Evaluate04"){
    Parser parser = Parser();
    double result = parser.evaluateExpression("(3)");
    REQUIRE(result == 3);
}