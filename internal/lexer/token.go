package lexer

import "fmt"

// TokenType represents the category of a SQL token.
type TokenType string

const (
	// Special tokens
	EOF     TokenType = "EOF"
	ILLEGAL TokenType = "ILLEGAL"

	// Keywords: queries
	SELECT TokenType = "SELECT"
	FROM   TokenType = "FROM"
	WHERE  TokenType = "WHERE"
	AND    TokenType = "AND"
	OR     TokenType = "OR"
	NOT    TokenType = "NOT"
	INSERT TokenType = "INSERT"
	INTO   TokenType = "INTO"
	VALUES TokenType = "VALUES"
	UPDATE TokenType = "UPDATE"
	SET    TokenType = "SET"
	DELETE TokenType = "DELETE"
	JOIN   TokenType = "JOIN"
	INNER  TokenType = "INNER"
	ON     TokenType = "ON"
	ORDER  TokenType = "ORDER"
	BY     TokenType = "BY"
	ASC    TokenType = "ASC"
	DESC   TokenType = "DESC"
	LIMIT  TokenType = "LIMIT"
	AS     TokenType = "AS"
	IS     TokenType = "IS"

	// Keywords: schema
	CREATE  TokenType = "CREATE"
	DROP    TokenType = "DROP"
	TABLE   TokenType = "TABLE"
	INDEX   TokenType = "INDEX" // CREATE INDEX is how users trigger the B+ tree
	PRIMARY TokenType = "PRIMARY"
	KEY     TokenType = "KEY"

	// Keywords: types and literals
	INT   TokenType = "INT"
	TEXT  TokenType = "TEXT"
	BOOL  TokenType = "BOOL"
	TRUE  TokenType = "TRUE"
	FALSE TokenType = "FALSE"
	NULL  TokenType = "NULL"

	// Keywords: transactions and tooling
	BEGIN    TokenType = "BEGIN"
	COMMIT   TokenType = "COMMIT"
	ROLLBACK TokenType = "ROLLBACK"
	EXPLAIN  TokenType = "EXPLAIN" // prints the plan; great for demos and viva

	// General tokens
	IDENTIFIER TokenType = "IDENTIFIER"
	NUMBER     TokenType = "NUMBER"
	STRING     TokenType = "STRING"

	// Comparison operators
	EQUAL         TokenType = "="
	LESS_THAN     TokenType = "<"
	GREATER_THAN  TokenType = ">"
	LESS_EQUAL    TokenType = "<="
	GREATER_EQUAL TokenType = ">="
	NOT_EQUAL     TokenType = "!="

	// Arithmetic operators
	PLUS  TokenType = "+"
	MINUS TokenType = "-"
	SLASH TokenType = "/"
	STAR  TokenType = "*" // also SELECT * and COUNT(*)

	// Symbols
	COMMA       TokenType = ","
	SEMICOLON   TokenType = ";"
	DOT         TokenType = "."
	LEFT_PAREN  TokenType = "("
	RIGHT_PAREN TokenType = ")"
)

// Token represents one meaningful unit of SQL.
type Token struct {
	Type     TokenType
	Literal  string
	Position int // rune offset from start of input
	Line     int // 1-based
	Column   int // 1-based
}

func (t Token) String() string {
	return fmt.Sprintf("%s(%q) at %d:%d", t.Type, t.Literal, t.Line, t.Column)
}

// keywords maps upper-case words to their token types.
var keywords = map[string]TokenType{
	"SELECT": SELECT, "FROM": FROM, "WHERE": WHERE,
	"AND": AND, "OR": OR, "NOT": NOT,
	"INSERT": INSERT, "INTO": INTO, "VALUES": VALUES,
	"UPDATE": UPDATE, "SET": SET, "DELETE": DELETE,
	"JOIN": JOIN, "INNER": INNER, "ON": ON,
	"ORDER": ORDER, "BY": BY, "ASC": ASC, "DESC": DESC,
	"LIMIT": LIMIT, "AS": AS, "IS": IS,
	"CREATE": CREATE, "DROP": DROP, "TABLE": TABLE, "INDEX": INDEX,
	"PRIMARY": PRIMARY, "KEY": KEY,
	"INT": INT, "TEXT": TEXT, "BOOL": BOOL,
	"TRUE": TRUE, "FALSE": FALSE, "NULL": NULL,
	"BEGIN": BEGIN, "COMMIT": COMMIT, "ROLLBACK": ROLLBACK,
	"EXPLAIN": EXPLAIN,
}

// LookupIdent returns the keyword type for word, or IDENTIFIER.
func LookupIdent(word string) TokenType {
	if tt, ok := keywords[strings.ToUpper(word)]; ok {
		return tt
	}
	return IDENTIFIER
}
