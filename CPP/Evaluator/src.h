#include <iostream>
#include <vector>
#include <map>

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
   
    public:
 Operation op;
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
    std::string value = "";
};

class Tokenizer {
    private:
    std::string expression;
    size_t pos;
    public:
    explicit Tokenizer(const std::string& expr) : expression(expr), pos(0) {}
    ~Tokenizer() = default;
    Token getNextToken() {
        //std::cout << "Getting next token at position: " << pos << std::endl;
        Token returnToken;
        while ((pos < expression.size()) && (std::isspace(static_cast<unsigned char>(expression[pos])))) {
            pos++;
        }
        if (pos >= expression.size()) {
            returnToken.type = Token::END;
            return returnToken;
        }
        char c = expression.at(pos);
        switch (c){
            case '*':
            //std::cout << '*';
                returnToken.type = Token::OPERATOR;
                returnToken.value = "*";
                pos++;
                return returnToken;
            case '/':
            //std::cout << '/';
                returnToken.type = Token::OPERATOR;
                returnToken.value = "/";
                pos++;
                return returnToken;         
            case '+':
            //std::cout << '+';
                returnToken.type = Token::OPERATOR;
                returnToken.value = "+";
                pos++;
                return returnToken;
            case '-':
           //std::cout << '-';
                returnToken.type = Token::OPERATOR;
                returnToken.value = "-";
                pos++;
                return returnToken;
            case '(':
                returnToken.type = Token::LPAREN;
                returnToken.value = "(";
                pos++;
                return returnToken;
            case ')':
                returnToken.type = Token::RPAREN;
                returnToken.value = ")";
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
    std::vector<Token> tokenize(const std::string& expr){
        std::string out_str= "";
        for(int i=0; i<expr.size(); i++){
            char c = expr.at(i);
            if (std::isspace(static_cast<unsigned char>(c))){
                continue;
            } else if (std::isdigit(c) || (c == '(') || (c == ')') || (c == '+') || (c == '-') || (c == '*') || (c == '/')){
                out_str += c;
            } else {
                throw std::runtime_error("Unknown character in expression");
            }
        }
        std::vector<Token> tokens;
        int i = 0;
        while (i < out_str.size()){

            Token returnToken;
                if (i >= out_str.size()) {
                returnToken.type = Token::END;
                tokens.push_back(returnToken);
                i++;
                continue;
            }

            char c = out_str.at(i);

            switch (c){
            case '*':
            //std::cout << '*';
                returnToken.type = Token::OPERATOR;
                returnToken.value = "*";
                i++;
                tokens.push_back(returnToken);
                continue;
            case '/':
            //std::cout << '/';
                returnToken.type = Token::OPERATOR;
                returnToken.value = "/";     
                i++;
                tokens.push_back(returnToken);
                continue;   
            case '+':
            //std::cout << '+';
                returnToken.type = Token::OPERATOR;
                returnToken.value = "+";
                i++;
                tokens.push_back(returnToken);
                continue;
            case '-':
           //std::cout << '-';
                returnToken.type = Token::OPERATOR;
                returnToken.value = "-";
                i++;
                tokens.push_back(returnToken);
                continue;
            case '(':
                returnToken.type = Token::LPAREN;
                returnToken.value = "(";
                i++;
                tokens.push_back(returnToken);
                continue;
            case ')':
                returnToken.type = Token::RPAREN;
                returnToken.value = ")";
                i++;
                tokens.push_back(returnToken);
                continue;
            default:
                int i_s = i;
                int i_f = i;
                returnToken.type = Token::NUMBER;
                returnToken.value = "";
                while (i_f < out_str.size()){
                    char c_n = out_str.at(i_f);
                    if (std::isdigit(c_n) || (c_n == '.')){
                        returnToken.value += c_n;
                        i_f++;
                    } else {
                        break;
                    }
                }
                tokens.push_back(returnToken);
                i = i_f;
                continue;
            }       
        }
        std::vector<Token> endTokenVec;
        for (int i =0; i< tokens.size()-1; i++){
            std::string lastTokenVal = (i > 0) ? tokens.at(i-1).value : "";
            Token::Type lastTokenType = (i > 0) ? tokens.at(i-1).type : Token::END;
            Token::Type currTokenType = tokens.at(i).type;
            std::string currTokenVal = tokens.at(i).value;
            if  (currTokenVal == "-"){
                Token::Type nextTokenType = tokens.at(i+1).type;
                std::string nextTokenVal = tokens.at(i+1).value;
                if (nextTokenType==Token::NUMBER && lastTokenType == Token::OPERATOR){
                    Token newToken;
                    newToken.type = Token::NUMBER;
                    newToken.value = "-" + nextTokenVal;
                    endTokenVec.push_back(newToken);
                    i++;
                    continue;
                } else if (nextTokenType==Token::NUMBER && lastTokenType == Token::LPAREN){
                    Token newToken;
                    newToken.type = Token::NUMBER;
                    newToken.value = "-" + nextTokenVal;
                    endTokenVec.push_back(newToken);
                    i++;
                    continue;
                } else {
                    endTokenVec.push_back(tokens.at(i));
                    continue;
                }
            } else {
                endTokenVec.push_back(tokens.at(i));
            }
        }


        return endTokenVec;
    }

    std::vector<Token> parse_expression(std::string expression){
        int tokensCollected = 0;
        int parenCount = 0;
        std::vector<Token> outputTokens = tokenize(expression);
        int i = 0;


        for (Token t : outputTokens){
            if ((t.type == Token::END) && (parenCount == 0)){
                outputTokens.push_back(t);
                //std::cout << "End of expression reached with balanced parentheses." << std::endl;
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
                if (tokensCollected>0){
                    Token prevToken = outputTokens.back();
                    if (prevToken.type == Token::OPERATOR){
                        throw std::runtime_error("Missing operand before right parenthesis");
                    } else if (prevToken.type == Token::LPAREN){
                        throw std::runtime_error("Empty parentheses");
                    }
                }
                outputTokens.push_back(t);
                tokensCollected++;
                continue;
            } else if (t.type == Token::NUMBER) {
                if (tokensCollected > 0){
                    Token prevToken = outputTokens.back();
                    if (prevToken.type == Token::RPAREN){
                        throw std::runtime_error("Missing operator between operands");
                        tokensCollected ++;
                    } else {
                        outputTokens.push_back(t);
                        tokensCollected++;
                        continue;
                    }
                }else {
                        outputTokens.push_back(t);
                        tokensCollected++;
                        continue;
                    }

            } else if (t.type == Token::OPERATOR){
                if (tokensCollected == 0){
                    throw std::runtime_error("Expression cannot start with an operator");
                } else if (tokensCollected > 0){
                    Token prevToken = outputTokens.back();
                    if (prevToken.type == Token::OPERATOR){
                        throw std::runtime_error("Two operators in succession");
                    } else if (prevToken.type == Token::LPAREN){
                        throw std::runtime_error("Operator cannot follow left parenthesis");
                    }
                }
                outputTokens.push_back(t);
                tokensCollected++;
            } else {
                throw std::runtime_error("Unknown token type");
            }
        }
    }

    ExprNode* parseToTree(std::string expression){
        
        std::vector<Token> tokens = tokenize(expression);
        std::vector<std::vector<ExprNode*>> stackOfStacks;
        stackOfStacks.push_back(std::vector<ExprNode*>());
        std::vector<Operation> opPrecedence = {MULTIPLY, DIVIDE, ADD, SUBTRACT};
        std::map<std::string, Operation> opMap = {
            {"*", MULTIPLY},
            {"/", DIVIDE},
            {"+", ADD},
            {"-", SUBTRACT}
        };
        for (size_t i =0; i < tokens.size(); i++){
            //std::cout << "Processing token " << i << std::endl;
            Token t = tokens.at(i);
            //std::cout << "Token type: " << t.type << ", value: " << t.value << std::endl;
            if (t.type == Token::LPAREN){
                //std::cout << "Pushing new stack for LPAREN" << std::endl;
                stackOfStacks.push_back(std::vector<ExprNode*>());
                
            } else if ((t.type == Token::RPAREN) || (t.type == Token::END)){
                //std::cout << "Processing end of parenthesis or end of expression" << std::endl;
                if (stackOfStacks.empty()){
                    throw std::runtime_error("Mismatched parentheses");
                }
                std::vector<ExprNode*> endStack = stackOfStacks.back();
                stackOfStacks.pop_back();
                std::vector<ExprNode*> currentStack;
                std::vector<ExprNode*> nextStack;
                while (!endStack.empty()){
                    currentStack.push_back(endStack.back());
                    //NOTE: Cannot set end of endStack to a variable
                    //as it's a virtual class, but can only be done with pointers
                    endStack.pop_back();
                }
                //std::cout << "End stack processed " << std::endl;

                // process down to one node
                for (Operation op: opPrecedence){
                    /*
                    Can't pop left. 
                    Use reversed stack to process left to right
                    
                    */

                    while (!currentStack.empty()){
                        ExprNode* node = currentStack.back();
                        currentStack.pop_back();
                        if (BinaryOpNode* opNode = dynamic_cast<BinaryOpNode*>(node)){
                            if (opNode->op != op){
                                nextStack.push_back(node);
                                continue;
                            }
                            if (opNode->left == nullptr || opNode->right == nullptr){
                                nextStack.push_back(node);
                                continue;
                            }
                            //std::cout << "Processing operation node" << std::endl;
                            opNode->left = nextStack.back();
                            nextStack.pop_back();
                            opNode->right = currentStack.back();
                            currentStack.pop_back();
                            nextStack.push_back(opNode);
                            //std::cout << "Pushed operation node to next stack" << std::endl;

                        } else {
                            nextStack.push_back(node);
                        }
                    }
                    //std::cout << "Processed operation for current stack" << std::endl;
                    while(!nextStack.empty()){
                        currentStack.push_back(nextStack.back());
                        nextStack.pop_back();
                    }
                    //std::cout << "Swapped stacks for next operation" << std::endl;
                    
               
                }


                  

                //std::cout << "Finished processing all operations in stack" << std::endl;
               //std::cout << stackOfStacks.size() << " stacks remaining." << std::endl;
                //std::cout << "Current stack size: " << currentStack.size() << std::endl;
                if (stackOfStacks.size() > 0){
                stackOfStacks.back().push_back(currentStack.back());
                } else {
                    stackOfStacks.push_back(currentStack);
                }
                //std::cout << "Merged root into last stack for RPAREN/END" << std::endl;

            }  else if (t.type == Token::NUMBER){
                //std::cout << "Creating number node for value: " << t.value << std::endl;
                ExprNode* numberNode = new NumberNode(std::stod(t.value));
                stackOfStacks.back().push_back(numberNode);

            } else if (t.type == Token::OPERATOR){
                //std::cout << "Creating operator node for operator: " << t.value << std::endl;
                ExprNode* opNode = new BinaryOpNode(opMap.at(t.value), nullptr, nullptr);
                stackOfStacks.back().push_back(opNode);
            }
            //std::cout << "Current stack size: " << stackOfStacks.back().size() << std::endl;
            for (int i =0; i<stackOfStacks.size(); i++){
                //std::cout << "Stack " << i << " size: " << stackOfStacks.at(i).size() << std::endl;
            }

            
        }

        //std::cout << "end of parse tree";
        return stackOfStacks.back().back(); 
    }   

    /*
    Remaining code: Public evalutate expression. 
    ADDITION: Needs to destruct the tokenizer after use!
    ADDITION: need to test if memory is freed properly!
    */
    double evaluateExpression(const std::string& expr){
        //Tokenizer* tokenizer = new Tokenizer(expr);
        ExprNode* root = parseToTree(expr);
        double result = root->evaluate();
        delete root;
        //delete tokenizer;
        return result;
    }
};
