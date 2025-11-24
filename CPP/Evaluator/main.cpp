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


int main() {
    std::cout << "Hello, World!" << std::endl;
    return 0;
}