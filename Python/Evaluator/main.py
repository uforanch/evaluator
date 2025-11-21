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
    def evaluate(self):
        pass
    
class BinaryOpNode(ExprNode):
    def evaluate(self):
        pass
    
class Tokenizer:
    def __init__(self, text: str):
        self.text = text
        self.pos = 0
    
    def get_next_token(self):
        if self.pos >= len(self.text):
            return (token.EOF, None)
        c = self.text[self.pos]
        self.pos += 1
        if c == '+':
            return (token.PLUS, c)
        elif c== '-':
            return (token.MINUS, c)
        elif c == '*':
            return (token.TIMES, c) 
        elif c == '/':
            return (token.DIVIDE, c)
        elif c == '(':
            return (token.LPAREN, c)
        elif c == ')':
            return (token.RPAREN, c)
        elif c.isdigit():
            return (token.NUMBER, c)
        elif c.isspace():
            return self.get_next_token()
                
                
def parse_expression(tokenizer: Tokenizer) -> List[Tuple[token, str]]:
    last_token_type = None
    last_token_value = None
    paren_score = 0
    parsed_tokens = []
    while True:
        tok_type, tok_value = tokenizer.get_next_token()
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
            if last_token_type == token.NUMBER:
                if tok_type == token.NUMBER:
                    tok_value = last_token_value + tok_value
                    parsed_tokens.pop()
        parsed_tokens.append((tok_type, tok_value))
        
        
        last_token_type, last_token_value = (tok_type, tok_value)
    
    

parser = argparse.ArgumentParser(description="Process some integers.")
parser.add_argument('-e', '--expr', type=str, help='An expression to evaluate')

expr = parser.parse_args().expr

if expr:
    pass 
