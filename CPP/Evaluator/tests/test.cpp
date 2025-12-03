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
    REQUIRE(token.value == 3);


    token = tokenizer.getNextToken();

    std::cout << token.value << std::endl;
    REQUIRE(token.type == Token::OPERATOR);
    REQUIRE(token.value == 3);


    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::NUMBER);
    REQUIRE(token.value == 5);

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::OPERATOR);
    REQUIRE(token.value == 1);

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::LPAREN);

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::NUMBER);
    REQUIRE(token.value == 2);

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::OPERATOR);
    REQUIRE(token.value == 4);

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::NUMBER);
    REQUIRE(token.value == 8);

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::RPAREN);

    token = tokenizer.getNextToken();
    REQUIRE(token.type == Token::END);
}

TEST_CASE("Parser1"){
    Tokenizer tokenizer("))");
    REQUIRE_THROWS_WITH(Parser().parse_expression(&tokenizer), "Mismatched parentheses");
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