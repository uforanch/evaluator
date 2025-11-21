from abc import ABC, abstractmethod
import argparse
from enum import Enum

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
                
        
parser = argparse.ArgumentParser(description="Process some integers.")
parser.add_argument('-e', '--expr', type=str, help='An expression to evaluate')

expr = parser.parse_args().expr

if expr:
    pass 
