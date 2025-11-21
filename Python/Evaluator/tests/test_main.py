from main import Tokenizer, token
def test_tokenizer_00():
    s = "(3+5)* (3/\t5)-7"
    s_parsed = [(token.LPAREN, '('),
                (token.NUMBER, '3'),
                (token.PLUS, '+'), 
                (token.NUMBER, '5'),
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