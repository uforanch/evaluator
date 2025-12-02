#include <iostream>
#include <vector>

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
    public:

    ExprNode* left;
    ExprNode* right;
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

class Parser {
    /*
    NOTE: in a real life implementation, would make a friend class 
    for testing private methods. Here, for simplicity, make them public.
    
    */
    public:
    std::vector<Token> parse_expression(Tokenizer* tokenizer){
        int tokensCollected = 0;
        int parenCount = 0;
        std::vector<Token> outputTokens;
        while (true){
            Token t = tokenizer->getNextToken();
            if ((t.type == Token::END) && (parenCount == 0)){
                outputTokens.push_back(t);
                return outputTokens;
            } else if (t.type == Token::END){
                throw std::runtime_error("Unexpected end of expression");
            } else if (t.type == Token::LPAREN){
                parenCount++;
                outputTokens.push_back(t);
                tokensCollected++;
            } else if (t.type == Token::RPAREN){
                parenCount--;
                if (parenCount < 0){
                    throw std::runtime_error("Mismatched parentheses");
                }
                outputTokens.push_back(t);
                tokensCollected++;
                continue;
            } else if (t.type == Token::NUMBER) {
                if (tokensCollected > 0){
                    Token prevToken = outputTokens.back();
                    if (prevToken.type == Token::RPAREN){
                        throw std::runtime_error("Missing operator between operands");
                    } else if (prevToken.type == Token::NUMBER){
                        t.value = prevToken.value * 10 + t.value;
                        outputTokens.pop_back();
                        outputTokens.push_back(t);
                    }
                }

            } else if (t.type == Token::OPERATOR){
                if (tokensCollected == 0){
                    throw std::runtime_error("Expression cannot start with an operator");
                } else if (tokensCollected > 0){
                    Token prevToken = outputTokens.back();
                    if (prevToken.type == Token::OPERATOR){
                        throw std::runtime_error("Two operators in succession");
                    }
                }
                outputTokens.push_back(t);
                tokensCollected++;
            } else {
                throw std::runtime_error("Unknown token type");
            }
        }
    }

    ExprNode* parseToTree(Tokenizer* tokenizer){
        std::vector<Token> tokens = parse_expression(tokenizer);
        std::vector<std::vector<ExprNode*>> stackOfStacks;
        stackOfStacks.push_back(std::vector<ExprNode*>());
        std::vector<Operation> opPrecedence = {MULTIPLY, DIVIDE, ADD, SUBTRACT};
        for (size_t i =0; i < tokens.size(); i++){
            Token t = tokens.at(i);
            if (t.type == Token::LPAREN){
                stackOfStacks.push_back(std::vector<ExprNode*>());
                continue;
            } else if ((t.type == Token::RPAREN) || (t.type == Token::END)){
                if (stackOfStacks.empty()){
                    throw std::runtime_error("Mismatched parentheses");
                }
                std::vector<ExprNode*> endStack = stackOfStacks.back();
                std::vector<ExprNode*> currentStack;
                std::vector<ExprNode*> nextStack;
                while (!endStack.empty()){
                    currentStack.push_back(endStack.back());
                    //NOTE: Cannot set end of endStack to a variable
                    //as it's a virtual class, but can only be done with pointers
                    endStack.pop_back();
                }

                stackOfStacks.pop_back();
                // process down to one node
                for (Operation op: opPrecedence){
                    /*
                    Can't pop left. 
                    Use reversed stack to process left to right
                    
                    */
                    /*
                    while current stack is not empty:
                    LEFT TO RIGHT - pay ATTENTION!
                    Get left token (pop left) from current stack
                    if it's the correct type of operation - 
                    right pop new stack (last number processed)
                    left pop current stack
                    make op - put on new stack

                    end of this swap the two stackss
                    
                    */
                   /*
                   NOTE: The python program is slighty wrong- 
                   operations performed right to left. Correct later

                   */
                    while (!currentStack.empty()){
                        ExprNode* node = currentStack.back();
                        currentStack.pop_back();
                        if (BinaryOpNode* opNode = dynamic_cast<BinaryOpNode*>(node)){
                            opNode->left = nextStack.back();
                            nextStack.pop_back();
                            opNode->right = currentStack.back();
                            currentStack.pop_back();
                            nextStack.push_back(opNode);

                    } else {
                        nextStack.push_back(node);
                    }}
                    while(!nextStack.empty()){
                        currentStack.push_back(nextStack.back());
                        nextStack.pop_back();
                    }
               
                }


                  

                
                stackOfStacks.back().push_back(currentStack.back());
                currentStack.pop_back();

            }  else if (t.type == Token::NUMBER){
                stackOfStacks.back().push_back(&NumberNode(t.value));

            } else if (t.type == Token::OPERATOR){
                stackOfStacks.back().push_back(&BinaryOpNode(opPrecedence.at(t.value), nullptr, nullptr));
            }
        }


        return stackOfStacks.back().back(); 
    }   

    /*
    Remaining code: Public evalutate expression. 
    ADDITION: Needs to destruct the tokenizer after use!
    ADDITION: need to test if memory is freed properly!
    */
    double evaluateExpression(const std::string& expr){
        Tokenizer* tokenizer = new Tokenizer(expr);
        ExprNode* root = parseToTree(tokenizer);
        double result = root->evaluate();
        delete root;
        delete tokenizer;
        return result;
    }
};
