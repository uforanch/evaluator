from main import Tokenizer, token, Parser
import pytest

def test_tokenizer_00():
    s = "(3+54)* (3/\t5)-7"
    s_parsed = [(token.LPAREN, '('),
                (token.NUMBER, '3'),
                (token.PLUS, '+'), 
                (token.NUMBER, '5'),
                (token.NUMBER, '4'),
                (token.RPAREN, ')'),
                (token.TIMES, '*'),
                (token.LPAREN, '('),
                (token.NUMBER, '3'),
                (token.DIVIDE, '/'),
                (token.NUMBER, '5'),
                (token.RPAREN, ')'),
                (token.MINUS, '-'),
                (token.NUMBER, '7'),
                (token.EOF, None)]
    t = Tokenizer(s)
    for i, expected in enumerate(s_parsed):
        assert t.get_next_token() == s_parsed[i]

def test_parser_error_00():
    with pytest.raises(ValueError) as E:
        s = ")"
        t = Tokenizer(s)
        Parser().parse_expression(t)
    assert "Mismatched parentheses" in str(E.value)
    
def test_parser_error_01():
    with pytest.raises(ValueError) as E:
        s = "("
        t = Tokenizer(s)
        Parser().parse_expression(t)
    assert "Unexpected end of expression" in str(E.value)
    with pytest.raises(ValueError) as E:
        s = "(3+45"
        t = Tokenizer(s)
        Parser().parse_expression(t)
    assert "Unexpected end of expression" in str(E.value)
    


def test_parser_error_02():
    with pytest.raises(ValueError) as E:
        s = "3++3"
        t = Tokenizer(s)
        Parser().parse_expression(t)
    assert "Two operators in a row" in str(E.value)


def test_parser_error_03():
    with pytest.raises(ValueError) as E:
        s = "4+53)-2"
        t = Tokenizer(s)
        Parser().parse_expression(t)
    assert "Mismatched parentheses" in str(E.value)
    
def test_parser_error_01():
    with pytest.raises(ValueError) as E:
        s = "("
        t = Tokenizer(s)
        Parser().parse_expression(t)
    assert "Unexpected end of expression" in str(E.value)
    
def test_parser_00():
    s = "()"
    t = Tokenizer(s)
    t_p = Parser().parse_expression(t)
    t_p_expected = [(token.LPAREN, '('), (token.RPAREN, ')'), (token.EOF, None)]
    print(t_p)
    for i, expected in enumerate(t_p_expected):
        assert t_p[i] == t_p_expected[i]

def test_parser_01():
    s = "(3+54)* (3/\t5)-7"
    s_parsed = [(token.LPAREN, '('),
                (token.NUMBER, '3'),
                (token.PLUS, '+'), 
                (token.NUMBER, '54'),
                (token.RPAREN, ')'),
                (token.TIMES, '*'),
                (token.LPAREN, '('),
                (token.NUMBER, '3'),
                (token.DIVIDE, '/'),
                (token.NUMBER, '5'),
                (token.RPAREN, ')'),
                (token.MINUS, '-'),
                (token.NUMBER, '7'),
                (token.EOF, None)]
    t = Tokenizer(s)
    t_p = Parser().parse_expression(t)
    print(t_p)
    for i, expected in enumerate(t_p):
        assert t_p[i] == s_parsed[i]

def test_eval():
    s = "(3+53+1)* (3/\t5)-7"
    x = Parser().evaluate_expression(s)
    assert x == pytest.approx(27.2)