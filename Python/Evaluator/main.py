from abc import ABC, abstractmethod
import argparse
from enum import Enum

from typing import List, Tuple

token = Enum('token', ['NUMBER', 'PLUS', 'MINUS', 'TIMES', 'DIVIDE', 'LPAREN', 'RPAREN', 'EOF'])

class ExprNode(ABC):
    """_
    A node in the expression tree.
    
    Main plan for C++ implementation would have a destructor, 
    and derived classes would have pointers in their structures.
    (possibly left and right pointers....)
    
    """
    @abstractmethod
    def evaluate(self) -> float:
        """Evaluate the expression represented by this node.
        
        Returns:
            The result of the evaluation.
        """
        return 0
    
class NumberNode(ExprNode):
    def __init__(self, value: float):
        self.value = value
        
    def evaluate(self):
        return self.value
    
class BinaryOpNode(ExprNode):
    def __init__(self, left: ExprNode, op: token, right: ExprNode):
        self.left = left
        self.op = op
        self.right = right

    def evaluate(self):
        if self.op == token.PLUS:
            return self.left.evaluate() + self.right.evaluate()
        elif self.op == token.MINUS:
            return self.left.evaluate() - self.right.evaluate()
        elif self.op == token.TIMES:
            return self.left.evaluate() * self.right.evaluate()
        elif self.op == token.DIVIDE:
            return self.left.evaluate() / self.right.evaluate()
        else:
            raise ValueError("Unknown operator")
                    
def tokenize(expr: str) -> List[Tuple[token, str]]:
    out_str = "" 
    for c in expr:
        if c in '0123456789+-*/().':
            out_str += c
            
    tokens = [] 
    i=0
    while i < len(out_str):
        if out_str[i]=="(":
            tokens.append((token.LPAREN, out_str[i]))
            i+=1
        elif out_str[i]==")":
            tokens.append((token.RPAREN, out_str[i]))
            i+=1
        elif out_str[i]=="+":
            tokens.append((token.PLUS, out_str[i]))
            i+=1
        elif out_str[i]=="-":
            tokens.append((token.MINUS, out_str[i]))
            i+=1
        elif out_str[i]=="*":
            tokens.append((token.TIMES, out_str[i]))
            i+=1
        elif out_str[i]=="/":
            tokens.append((token.DIVIDE, out_str[i]))
            i+=1
        else:
            i_s = i
            i_c = i
            while i_c < len(out_str) and out_str[i_c] in '0123456789.':
                i_c += 1
            tokens.append((token.NUMBER, float(out_str[i_s:i_c])))
            i=i_c
        
    tokens.append((token.EOF, None))
    
    tokens_01 = []
    for i in range(len(tokens)):
        tok_type, tok_value = tokens[i]
        if i>0:
            last_tok_type, last_tok_value = tokens[i-1]
        else:
            last_tok_type, last_tok_value = None, None
        if tok_type == token.MINUS:
            next_tok_type, next_tok_value = tokens[i+1]
            if next_tok_type == token.NUMBER and tokens_01 and tokens_01[-1][0] in (token.PLUS, token.MINUS, token.TIMES, token.DIVIDE, token.LPAREN):
                
                tok_type = token.NUMBER
                tok_value = -next_tok_value
            elif next_tok_type == token.LPAREN and last_tok_type in (token.PLUS, token.MINUS, token.TIMES, token.DIVIDE, None):
                tokens_01.append((token.NUMBER, -1))
                tokens_01.append((token.TIMES, '*'))
                continue
            
                
            
        tokens_01.append((tok_type, tok_value))
    return tokens_01

                
class Parser:
    def parse_expression(self, tokens: List[Tuple[token, str]]) -> List[Tuple[token, str]]:

            
        last_token_type = None
        last_token_value = None
        paren_score = 0
        parsed_tokens = []
        i=0
        while True:
            tok_type, tok_value = tokens[i]
            i+=1
            if tok_type == token.EOF and paren_score==0:
                parsed_tokens.append((tok_type, tok_value))
                return parsed_tokens
            elif tok_type == token.EOF and paren_score!=0:
                raise ValueError("Unexpected end of expression")
            
            if tok_type == token.LPAREN:
                paren_score += 1
                parsed_tokens.append((tok_type, tok_value))
                continue
            elif tok_type == token.RPAREN:
                paren_score -= 1
                if paren_score < 0:
                    raise ValueError("Mismatched parentheses")

                parsed_tokens.append((tok_type, tok_value))
                continue
            
            if last_token_type is None:
                if tok_type in (token.PLUS, token.MINUS, token.TIMES, token.DIVIDE):
                    raise ValueError("Expression cannot start with an operator")
            else:
                if last_token_type in (token.PLUS, token.MINUS, token.TIMES, token.DIVIDE):
                    if tok_type in (token.PLUS, token.MINUS, token.TIMES, token.DIVIDE):
                        raise ValueError("Two operators in a row")
            parsed_tokens.append((tok_type, tok_value))
            
            
            last_token_type, last_token_value = (tok_type, tok_value)
    
    def parse(self, token_list: List[Tuple[token, str]]) -> ExprNode:
            
        token_list = self.parse_expression(token_list)
        
        """
        difficulty - it would be EASY to do this with Python's ability to
        make a list of multiple types and gradually mutate a list of token type value pairs
        into a list of expression nodes.
        
        But instead... we have to make something that I'll be able to implement in other languages.
        """
        stack_of_stacks = [[], []]

        for t in token_list:
            token_type, token_value = t
            if token_type == token.LPAREN:
                stack_of_stacks.append([])
                continue
            elif token_type == token.RPAREN or token_type == token.EOF:
                #pemdas current stack - right to left
                current_stack = stack_of_stacks.pop()
                next_stack = []
                for op in (token.TIMES, token.DIVIDE, token.PLUS, token.MINUS):
                    while current_stack:
                        node = current_stack.pop() 
                        if isinstance(node, BinaryOpNode) and node.op == op and node.left is None:
                            node.left = next_stack.pop()
                            node.right = current_stack.pop()
                            next_stack.append(node)
                        else:
                            next_stack.append(node)
                    current_stack = next_stack
                    next_stack = []
                stack_of_stacks[-1].append(current_stack[0])
                continue
            elif token_type == token.NUMBER:
                stack_of_stacks[-1].append(NumberNode(float(token_value)))
                continue
            elif token_type in (token.PLUS, token.MINUS, token.TIMES, token.DIVIDE):
                stack_of_stacks[-1].append(BinaryOpNode(None, token_type, None))
                continue
        return stack_of_stacks[0][0]
    
    def evaluate_expression(self, expr: str) -> float:
        
        expr_tree = self.parse(tokenize(expr))
        return expr_tree.evaluate()
        
        
#print(Parser().evaluate_expression("(3+53+1)* (3/\t5)-7"))
#print(Parser().evaluate_expression("7-(3+4)"))
#print(Parser().evaluate_expression("-(3+4)"))
print(Parser().evaluate_expression("6/3/2"))
parser = argparse.ArgumentParser(description="Process some integers.")
parser.add_argument('-e', '--expr', type=str, help='An expression to evaluate')

expr = parser.parse_args().expr

if expr:
    pass 
