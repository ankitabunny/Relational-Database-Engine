package lexer

import (
	"fmt"
	"strings"
	"unicode"
)

// Lexer reads SQL input and converts it into tokens.
type Lexer struct {
	input []rune
	pos   int
	line  int // 1-based
	col   int // 1-based
}

// New creates a Lexer for the given SQL input.
func New(input string) *Lexer {
	return &Lexer{
		input: []rune(input),
		pos:   0,
		line:  1,
		col:   1,
	}
}

// isLetter reports whether ch can start an identifier.
// Identifiers are ASCII-only so catalog lookups stay deterministic.
func isLetter(ch rune) bool {
    return (ch >='a' && ch<='z') || (ch>='A' && ch<='Z') || (ch=='_')
}

// isDigit reports whether ch is an ASCII digit.
func isDigit(ch rune) bool {
	return ch >= '0' && ch <= '9'
}

// current returns the character at the current position, or 0 at the end.
func (l *Lexer) current() rune {
	if l.pos >= len(l.input) {
		return 0
	}

	return l.input[l.pos]
}

// peek returns the character after the current one, or 0 at the end.
func (l *Lexer) peek() rune {
	if l.pos+1 >= len(l.input) {
		return 0
	}

	return l.input[l.pos+1]
}

// advance moves to the next character and updates line/column.
func (l *Lexer) advance() {
	if l.pos >= len(l.input) {
		return
	}

	if l.input[l.pos] == '\n' {
		l.line++
		l.col = 1
	} else {
		l.col++
	}

	l.pos++
}

// skipWhitespace skips whitespace and SQL single-line comments.
func (l *Lexer) skipWhitespace() {
	for l.pos < len(l.input) {
		if unicode.IsSpace(l.current()) {
			l.advance()
			continue
		}

		// SQL comments begin with --
		if l.current() == '-' && l.peek() == '-' {
			for l.pos < len(l.input) && l.current() != '\n' {
				l.advance()
			}

			continue
		}

		break
	}
}

// readIdentifier reads an identifier or keyword.
func (l *Lexer) readIdentifier() string {
	start := l.pos

	for l.pos < len(l.input) {
		ch := l.current()

		if isLetter(ch) || isDigit(ch) {
			l.advance()
		} else {
			break
		}
	}

	return string(l.input[start:l.pos])
}

// readNumber reads an integer number.
func (l *Lexer) readNumber() string {
	start := l.pos

	for l.pos < len(l.input) && isDigit(l.current()) {
		l.advance()
	}

	return string(l.input[start:l.pos])
}

// readString reads a single-quoted SQL string.
// Two consecutive single quotes represent one quote.
func (l *Lexer) readString() (string, error) {
	startLine, startCol := l.line, l.col

	l.advance() // Skip opening quote

	var value strings.Builder

	for l.pos < len(l.input) {
		ch := l.current()

		if ch == '\'' {
			l.advance()

			// Handle escaped single quote: ''
			if l.current() == '\'' {
				value.WriteRune('\'')
				l.advance()
				continue
			}

			return value.String(), nil
		}

		value.WriteRune(ch)
		l.advance()
	}

	return "", fmt.Errorf(
		"line %d, column %d: unterminated string",
		startLine,
		startCol,
	)
}

// NextToken reads the next SQL token.
func (l *Lexer) NextToken() (Token, error) {
	l.skipWhitespace()

	start, line, col := l.pos, l.line, l.col

	tok := func(t TokenType, literal string) Token {
		return Token{
			Type:     t,
			Literal:  literal,
			Position: start,
			Line:     line,
			Column:   col,
		}
	}

	// End of input
	if l.pos >= len(l.input) {
		return tok(EOF, ""), nil
	}

	ch := l.current()

	// Identifiers and keywords
	if isLetter(ch) {
		literal := l.readIdentifier()
		return tok(LookupIdent(literal), literal), nil
	}

	// Numbers
	if isDigit(ch) {
		literal := l.readNumber()

		// Reject things like 123abc
		if isLetter(l.current()) {
			return Token{}, fmt.Errorf(
				"line %d, column %d: invalid number %q",
				line,
				col,
				literal+string(l.current()),
			)
		}

		return tok(NUMBER, literal), nil
	}

	// Strings
	if ch == '\'' {
		literal, err := l.readString()

		if err != nil {
			return Token{}, err
		}

		return tok(STRING, literal), nil
	}

	// Operators and symbols
	l.advance()

	switch ch {
	case '=':
		return tok(EQUAL, "="), nil

	case '*':
		return tok(STAR, "*"), nil

	case '+':
		return tok(PLUS, "+"), nil

	case '-':
		return tok(MINUS, "-"), nil

	case '/':
		return tok(SLASH, "/"), nil

	case '.':
		return tok(DOT, "."), nil

	case ',':
		return tok(COMMA, ","), nil

	case ';':
		return tok(SEMICOLON, ";"), nil

	case '(':
		return tok(LEFT_PAREN, "("), nil

	case ')':
		return tok(RIGHT_PAREN, ")"), nil

	case '<':
		if l.current() == '=' {
			l.advance()
			return tok(LESS_EQUAL, "<="), nil
		}

		if l.current() == '>' {
			l.advance()
			return tok(NOT_EQUAL, "<>"), nil
		}

		return tok(LESS_THAN, "<"), nil

	case '>':
		if l.current() == '=' {
			l.advance()
			return tok(GREATER_EQUAL, ">="), nil
		}

		return tok(GREATER_THAN, ">"), nil

	case '!':
		if l.current() == '=' {
			l.advance()
			return tok(NOT_EQUAL, "!="), nil
		}
	}

	return Token{}, fmt.Errorf("line %d, column %d: unexpected character %q",line,col,ch,)
}

// Tokenize reads all tokens until EOF.
func Tokenize(input string) ([]Token, error) {
	l := New(input)

	var tokens []Token

	for {
		token, err := l.NextToken()

		if err != nil {
			return nil, err
		}

		tokens = append(tokens, token)

		if token.Type == EOF {
			break
		}
	}

	return tokens, nil
}
