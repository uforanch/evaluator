from main import tokenize, token, Parser
import pytest

def test_tokenizer_00():
    s = "(3+54)* (3/\t5)-7"
    s_parsed = [(token.LPAREN, '('),
                (token.NUMBER, 3),
                (token.PLUS, '+'), 
                (token.NUMBER, 54),
                (token.RPAREN, ')'),
                (token.TIMES, '*'),
                (token.LPAREN, '('),
                (token.NUMBER, 3),
                (token.DIVIDE, '/'),
                (token.NUMBER, 5),
                (token.RPAREN, ')'),
                (token.MINUS, '-'),
                (token.NUMBER, 7),
                (token.EOF, None)]
    t = tokenize(s)
    for i, expected in enumerate(s_parsed):
        assert t[i] == s_parsed[i]

def test_parser_error_00():
    with pytest.raises(ValueError) as E:
        s = ")"
        t = tokenize(s)
        Parser().parse_expression(t)
    assert "Mismatched parentheses" in str(E.value)
    
def test_parser_error_01():
    with pytest.raises(ValueError) as E:
        s = "("
        t = tokenize(s)
        Parser().parse_expression(t)
    assert "Unexpected end of expression" in str(E.value)
    with pytest.raises(ValueError) as E:
        s = "(3+45"
        t = tokenize(s)
        Parser().parse_expression(t)
    assert "Unexpected end of expression" in str(E.value)
    


def test_parser_error_02():
    with pytest.raises(ValueError) as E:
        s = "3++3"
        t = tokenize(s)
        Parser().parse_expression(t)
    assert "Two operators in a row" in str(E.value)


def test_parser_error_03():
    with pytest.raises(ValueError) as E:
        s = "4+53)-2"
        t = tokenize(s)
        Parser().parse_expression(t)
    assert "Mismatched parentheses" in str(E.value)
    
def test_parser_error_04():
    with pytest.raises(ValueError) as E:
        s = "("
        t = tokenize(s)
        Parser().parse_expression(t)
    assert "Unexpected end of expression" in str(E.value)

def test_parser_error_05():
    with pytest.raises(ValueError) as E:
        s = "7.7.7"
        t = tokenize(s)
        Parser().parse_expression(t)

def test_parser_error_06():
    with pytest.raises(ValueError) as E:
        s = "7---7"
        t = tokenize(s)
        Parser().parse_expression(t)
    
def test_parser_00():
    s = "()"
    t = tokenize(s)
    t_p = Parser().parse_expression(t)
    t_p_expected = [(token.LPAREN, '('), (token.RPAREN, ')'), (token.EOF, None)]
    print(t_p)
    for i, expected in enumerate(t_p_expected):
        assert t_p[i] == t_p_expected[i]


def test_eval00():
    s = "(3+53+1)* (3/\t5)-7"
    x = Parser().evaluate_expression(s)
    assert x == pytest.approx(27.2)


def test_eval01():
    s = "7--7.2"
    x = Parser().evaluate_expression(s)
    assert x == pytest.approx(14.2)

def test_eval02():
    s = "7-(3+4)"
    x = Parser().evaluate_expression(s)
    assert x == pytest.approx(0.0)

def test_eval03():
    s = "-(7+70)"
    x = Parser().evaluate_expression(s)
    assert x == pytest.approx(-77.0)
    

def test_eval04_ltr():
    s = "6/3/2"
    x = Parser().evaluate_expression(s)
    assert x == pytest.approx(1.0)