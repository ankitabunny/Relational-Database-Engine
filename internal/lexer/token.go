package lexer

// TokenType represents the category of a SQL token.
type TokenType string

const (
	// Special token
	EOF TokenType = "EOF"

	// SQL keywords
	SELECT TokenType = "SELECT"
	FROM   TokenType = "FROM"
	WHERE  TokenType = "WHERE"
	AND    TokenType = "AND"
	OR     TokenType = "OR"
	INSERT TokenType = "INSERT"
	INTO   TokenType = "INTO"
	VALUES TokenType = "VALUES"
	UPDATE TokenType = "UPDATE"
	SET    TokenType = "SET"
	DELETE TokenType = "DELETE"

	// General tokens
	IDENTIFIER TokenType = "IDENTIFIER"
	NUMBER     TokenType = "NUMBER"
	STRING     TokenType = "STRING"

	// Operators
	EQUAL         TokenType = "="
	LESS_THAN     TokenType = "<"
	GREATER_THAN  TokenType = ">"
	LESS_EQUAL    TokenType = "<="
	GREATER_EQUAL TokenType = ">="
	NOT_EQUAL     TokenType = "!="

	// Symbols
	STAR        TokenType = "*"
	COMMA       TokenType = ","
	SEMICOLON   TokenType = ";"
	LEFT_PAREN  TokenType = "("
	RIGHT_PAREN TokenType = ")"
)

// Token represents one meaningful unit of SQL.
type Token struct {
	Type     TokenType
	Literal  string
	Position int
}
