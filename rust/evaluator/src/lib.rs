use assert_approx_eq::assert_approx_eq;
#[derive(Clone, Debug, PartialEq)]
enum Operation {
    MULTIPLY,
    DIVIDE,
    ADD,
    SUBTRACT
}

#[derive(Clone, Debug)]
enum Token {
    NUMBER(f64),
    OPERATION(Operation),
    LPAREN,
    RPAREN,
    END
}

/*
Binary op node - left right nodes set to none 

A lot of the following structure I'm having trouble
deciding on because I'm not sure of implementation details - 
whether ownership will be from two items (the vec and node), etc.

We'll start here and modify. 
*/

enum Node {
    NUMBER(f64),
    BINARY_OP(Box<Option<Node>>, Box<Option<Node>>, Operation)
}

fn evaluateNodeTree(node: Node) -> f64 {
    match node {
        Node::NUMBER(value) => value,
        Node::BINARY_OP(left, right, operation) => {
            let left_value = evaluateNodeTree(left.unwrap());
            let right_value = evaluateNodeTree(right.unwrap());
            match operation {
                Operation::MULTIPLY => left_value * right_value,
                Operation::DIVIDE => left_value / right_value,
                Operation::ADD => left_value + right_value,
                Operation::SUBTRACT => left_value - right_value
            }
        }
    }
}




/*
In my other code - I made a single get_next_token, 
and two token run throughs.

I could do that but I'd need a specific struct just to keep 
our place in the original string and it seems... unnecessary?

I'd consider doing this other implementation in my previous codebases...
but I don't think it would actually make my code simpler in C++

*/


fn tokenize(input: &str)-> Vec<Token> {
    
    let mut tokensFirstPass = Vec::new();
    let mut i = 0;
    while i < input.len() {
        let c = input.chars().nth(i).unwrap();
        match c {
            '+' => tokensFirstPass.push(Token::OPERATION(Operation::ADD)),
            '-' => tokensFirstPass.push(Token::OPERATION(Operation::SUBTRACT)),
            '*' => tokensFirstPass.push(Token::OPERATION(Operation::MULTIPLY)),
            '/' => tokensFirstPass.push(Token::OPERATION(Operation::DIVIDE)),
            '(' => tokensFirstPass.push(Token::LPAREN),
            ')' => tokensFirstPass.push(Token::RPAREN),
            '0'..='9' | '.'=> {
                let mut s = String::new();
                while i < input.len() {
                    let c_inner = input.chars().nth(i).unwrap();
                    if c_inner.is_digit(10) || c_inner == '.' {
                        s.push(c_inner);
                        i += 1;
                    } else {
                        break;
                    }
                }
                let value: f64 = s.parse().unwrap();
                tokensFirstPass.push(Token::NUMBER(value));
                continue;
            },
            _ => {}
        }
        i += 1;
    }
    tokensFirstPass.push(Token::END);

    let mut tokensMinusPass = Vec::new();
    let mut j = 0;
    while  j<=tokensFirstPass.len()-1 {
        let currentToken = &tokensFirstPass[j];
        if let Token::OPERATION(Operation::SUBTRACT) = currentToken {
            if let Token::NUMBER(val) = tokensFirstPass[j + 1]{
                if (j == 0 || matches!(tokensFirstPass[j - 1], Token::OPERATION(_))) {
                    tokensMinusPass.push(Token::NUMBER(-1.0 * val));
                    j+=1;

                } else {
                    tokensMinusPass.push(currentToken.clone());
                }
            } else if matches!(tokensFirstPass[j + 1], Token::LPAREN) {

                if (j == 0 || matches!(tokensFirstPass[j - 1], Token::OPERATION(_))) {
                    tokensMinusPass.push(Token::NUMBER(-1.0));
                    tokensMinusPass.push(Token::OPERATION(Operation::MULTIPLY));
                } else {
                    tokensMinusPass.push(currentToken.clone());
                }
            } else {
                tokensMinusPass.push(currentToken.clone());
            }
        } else {
            tokensMinusPass.push(currentToken.clone());
        }
        j+=1;
    } 

    let mut tokensFinal = Vec::<Token>::new();
    let mut parenCount = 0;
    let mut tokensStack  = Vec::<Token>::new();
    while tokensMinusPass.len() > 0 {
        tokensStack.push(tokensMinusPass.pop().unwrap());
    }
    let mut lastToken: Option<Token> = None;
    while tokensStack.len() > 0 {
        let currentToken = tokensStack.pop().unwrap();
        
        match currentToken {
            Token::NUMBER(_value) =>{
                if let Some(Token::NUMBER(value)) = lastToken {
                    panic!("Number cannot follow another number")
                } else if let Some(Token::RPAREN) = lastToken {
                    panic!("Invalid syntax: number cannot follow a closing parenthesis");
                } else {
                    tokensFinal.push(currentToken);
                }

            }
            Token::RPAREN | Token::END =>{
                if let Some(Token::LPAREN) = lastToken {
                    panic!("Invalid syntax: empty parentheses");
                } 
                if let Token::RPAREN = currentToken {
                    parenCount -= 1;
                    if parenCount < 0 {
                        panic!("Unmatched closing parenthesis");
                    } else if let Some(Token::OPERATION(_)) = lastToken {
                        panic!("Invalid syntax: closing parenthesis cannot follow an operator");
                    }
                } else if let Token::END = currentToken {
                    if parenCount != 0 {
                        panic!("Unmatched opening parenthesis");
                    }
                }
                tokensFinal.push(currentToken);
            }
            Token::LPAREN =>{
                parenCount += 1;
                if let Some(Token::NUMBER(_)) = lastToken {
                    panic!("Invalid syntax: opening parenthesis cannot follow a number");
                } else if let Some(Token::RPAREN) = lastToken {
                    panic!("Invalid syntax: opening parenthesis cannot follow a closing parenthesis");
                }
                tokensFinal.push(currentToken);
            }
            Token::OPERATION(_) =>{
                if let Some(Token::OPERATION(_)) = lastToken {
                    panic!("Invalid syntax: two consecutive operators");
                } else if let Some(Token::LPAREN) = lastToken {
                    panic!("Invalid syntax: operator cannot follow an opening parenthesis");
                }
                tokensFinal.push(currentToken);
            }
            _ => {
                panic!("Unexpected token encountered");
            }

        }
        lastToken = Some(tokensFinal.last().unwrap().clone());


    }
    tokensFinal   

}

fn parseExpression(tokens: &Vec<Token>)-> f64 {

    let mut stackOfStacks = Vec::<Vec<Node>>::new();
    stackOfStacks.push(Vec::new());
    let opPrecedence = [
        Operation::MULTIPLY,
        Operation::DIVIDE,
        Operation::ADD,
        Operation::SUBTRACT
    ];
    for i in 0..tokens.len()+1 {
        let mut currentToken: &Token;
        if i<=tokens.len()-1 {
            currentToken = &tokens[i];
        } else {
            currentToken = &Token::END;
        }
        match currentToken {
            Token::NUMBER(value) => {
                let numberNode = Node::NUMBER(*value);
                if let Some(stack) = stackOfStacks.last_mut(){
                    stack.push(numberNode);
                } else {
                    panic!("No stack available to push number node");
                }
            }
            Token::OPERATION(op) => {
                // Handle operation
                let opNode = Node::BINARY_OP(Box::new(None), Box::new(None), op.clone());
                if let Some(stack) = stackOfStacks.last_mut(){
                    stack.push(opNode);
                } else {
                    panic!("No stack available to push operation node");
                }
            }
            Token::LPAREN => {
                stackOfStacks.push(Vec::new());
            }
            Token::RPAREN  | Token::END => {
                let mut completedStack = stackOfStacks.pop().unwrap();
                // Handle completed sub-expression
                let mut currentStack = Vec::<Node>::new();
                let mut endStack = Vec::<Node>::new();
                while completedStack.len()> 0 {
                    currentStack.push(completedStack.pop().unwrap());
                }
                for op in opPrecedence.iter() {
                    while currentStack.len() > 0 {
                        let node = currentStack.pop().unwrap();
                        match node {
                            Node::BINARY_OP(l,_, operation) if operation == *op && l.is_none() => {
                                let right = currentStack.pop().unwrap();
                                let left = endStack.pop().unwrap();
                                let newOpNode = Node::BINARY_OP(
                                    Box::new(Some(left)),
                                    Box::new(Some(right)),
                                    operation.clone()
                                );
                                endStack.push(newOpNode);
                            }
                            _ => {
                                endStack.push(node);
                            }
                        }
                            
                            
                        
                    }
                    while endStack.len() > 0 {
                        currentStack.push(endStack.pop().unwrap());
                    }

                }
                if stackOfStacks.len() == 0 {
                    stackOfStacks.push(currentStack);
                } else {
                    
                    stackOfStacks.last_mut().unwrap().append(currentStack.as_mut());
                }
 
            }

        }
    }
    let out = evaluateNodeTree(stackOfStacks.pop().unwrap().pop().unwrap());
    
    out
}

pub fn evaluate(input: &str) -> f64 {
    let tokens = tokenize(input);
    let result = parseExpression(&tokens);
    result
}


#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn tokenize01() {
        let input = "12 + 34 * (56 - 78) / 90";
        let tokens = tokenize(input);
        let expected_tokens = vec![
            Token::NUMBER(12.0),
            Token::OPERATION(Operation::ADD),
            Token::NUMBER(34.0),
            Token::OPERATION(Operation::MULTIPLY),
            Token::LPAREN,
            Token::NUMBER(56.0),
            Token::OPERATION(Operation::SUBTRACT),
            Token::NUMBER(78.0),
            Token::RPAREN,
            Token::OPERATION(Operation::DIVIDE),
            Token::NUMBER(90.0),
            Token::END
        ];
        assert_eq!(tokens.len(), expected_tokens.len());
        for (token, expected_token) in tokens.iter().zip(expected_tokens.iter()) {
            match (token, expected_token) {
                (Token::NUMBER(a), Token::NUMBER(b)) => assert_eq!(a, b),
                (Token::OPERATION(a), Token::OPERATION(b)) => assert_eq!(a, b),
                (Token::LPAREN, Token::LPAREN) => {},
                (Token::RPAREN, Token::RPAREN) => {},
                (Token::END, Token::END) => {},
                _ => panic!("Tokens do not match"),
            }
        }

    }

    #[test]
    #[should_panic]
    fn tokenize_panic00() {
        let input = "(1 + 2";
        let _tokens = tokenize(input);
    }


    #[test]
    #[should_panic]
    fn tokenize_panic01() {
        let input = "(+ 2)";
        let _tokens = tokenize(input);
    }

    #[test]
    #[should_panic]
    fn tokenize_panic02() {
        let input = "(1 + 2))";
        let _tokens = tokenize(input);
    }

    #[test]
    #[should_panic]
    fn tokenize_panic03() {
        let input = "(1 + )";
        let _tokens = tokenize(input);
    }

    #[test]
    #[should_panic]
    fn tokenize_panic04() {
        let input = "(1 + * 2)";
        let _tokens = tokenize(input);
    }


    #[test]
    #[should_panic]
    fn tokenize_panic05() {
        let input = "()";
        let _tokens = tokenize(input);
    }

    #[test]
    #[should_panic]
    fn tokenize_panic06() {
        let input = "(1 + 2)(2)";
        let _tokens = tokenize(input);
    }
    
    
    #[test]
    fn evaluate01() {
        let input = "33 + 5 * (2 - 8)";
        let tokens = tokenize(input);
        let result = parseExpression(&tokens);
        assert_eq!(result, 3.0);
    }

    #[test]
    fn evaluate02() {
        let input = "(500)";
        let tokens = tokenize(input);
        let result = parseExpression(&tokens);
        assert_eq!(result, 500.0);
    }
    #[test]
    fn evaluate03() {
        let input = "7-(3.1+4)";
        let tokens = tokenize(input);
        let result = parseExpression(&tokens);
        assert_approx_eq!(result, -0.1);
    }

    #[test]
    fn evaluate04() {
        let input = "-(7--7)";
        let tokens = tokenize(input);
        let result = parseExpression(&tokens);
        assert_eq!(result, -14.0);
    }

}