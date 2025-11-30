#include <iostream>


enum Operation {
    MULTIPLY,
    DIVIDE,
    ADD,
    SUBTRACT
};

class ExprNode {
    public:
    virtual double evaluate() const = 0;
    virtual ~ExprNode() = default;
};

class NumberNode : public ExprNode {
    double value;
    public:
    NumberNode(double val) : value(val) {}
    double evaluate() const override {
        return value;
    }
};

class BinaryOpNode : public ExprNode {
    Operation op;
    ExprNode* left;
    ExprNode* right;
    public:
    BinaryOpNode(Operation operation, ExprNode* lhs, ExprNode* rhs)
        : op(operation), left(lhs), right(rhs) {}
    double evaluate() const override {
        switch (op) {
            case MULTIPLY:
                return left->evaluate() * right->evaluate();
            case DIVIDE:
                return left->evaluate() / right->evaluate();
            case ADD:
                return left->evaluate() + right->evaluate();
            case SUBTRACT:
                return left->evaluate() - right->evaluate();
        }
        return 0; // Should never reach here
    }
    ~BinaryOpNode() {
        delete left;
        delete right;
    }
};

struct Token {
    enum Type { NUMBER, OPERATOR, LPAREN, RPAREN, END} type;
    int value;
};

class Tokenizer {
    private:
    std::string expression;
    size_t pos;
    public:
    explicit Tokenizer(const std::string& expr) : expression(expr), pos(0) {}
    ~Tokenizer() = default;
    Token getNextToken() {
        std::cout << "Getting next token at position: " << pos << std::endl;
        Token returnToken;
        while ((pos < expression.size()) && (std::isspace(static_cast<unsigned char>(expression[pos])))) {
            std::cout << "_._";
            pos++;
        }
        if (pos >= expression.size()) {
            returnToken.type = Token::END;
            return returnToken;
        }
        char c = expression.at(pos);
        switch (c){
            case '*':
            std::cout << '*';
                returnToken.type = Token::OPERATOR;
                returnToken.value = 1;
                pos++;
                return returnToken;
            case '/':
            std::cout << '/';
                returnToken.type = Token::OPERATOR;
                returnToken.value = 2;
                pos++;
                return returnToken;         
            case '+':
            std::cout << '+';
                returnToken.type = Token::OPERATOR;
                returnToken.value = 3;
                pos++;
                return returnToken;
            case '-':
            std::cout << '-';
                returnToken.type = Token::OPERATOR;
                returnToken.value = 4;
                pos++;
                return returnToken;
            case '(':
                returnToken.type = Token::LPAREN;
                pos++;
                return returnToken;
            case ')':
                returnToken.type = Token::RPAREN;
                pos++;
                return returnToken;
            default:
                if (std::isdigit(c)){
                    returnToken.type = Token::NUMBER;
                    returnToken.value = std::stoi(std::string(1, c));
                    pos++;
                    return returnToken;
                } 
                throw std::runtime_error("Unknonwn character");
            
        }
    }
};
