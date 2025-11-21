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
        
    def gen(self):
        last_token_type = None
        last_token_value = None
        while last_token_type != token.EOF:
            tok_type, tok_value = self.get_next_token()
            yield (tok_type, tok_value)
            last_token_type, last_token_value = (tok_type, tok_value)
                
class Parser:
    def parse_expression(self,tokenizer: Tokenizer) -> List[Tuple[token, str]]:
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
    
    def parse(self, tokenizer: Tokenizer) -> ExprNode:
            
        token_list = self.parse_expression(tokenizer)
        
        """
        difficulty - it would be EASY to do this with Python's ability to
        make a list of multiple types and gradually mutate a list of token type value pairs
        into a list of expression nodes.
        
        But instead... we have to make something that I'll be able to implement in other languages.
        """
        stack_of_stacks = [[], []]
        last_token_type = None
        last_token_value = None
        i = 0
        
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
                        if isinstance(node, BinaryOpNode) and node.op == op:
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
        tokenizer = Tokenizer(expr)
        expr_tree = self.parse(tokenizer)
        return expr_tree.evaluate()
        
        
print(Parser().evaluate_expression("(3+53+1)* (3/\t5)-7"))
parser = argparse.ArgumentParser(description="Process some integers.")
parser.add_argument('-e', '--expr', type=str, help='An expression to evaluate')

expr = parser.parse_args().expr

if expr:
    pass 
