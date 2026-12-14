package lexer

import "testing"

func types(t *testing.T, input string) []TokenType {
	t.Helper()
	toks, err := Tokenize(input)
	if err != nil {
		t.Fatalf("unexpected error for %q: %v", input, err)
	}
	out := make([]TokenType, len(toks))
	for i, tk := range toks {
		out[i] = tk.Type
	}
	return out
}

func equal(a, b []TokenType) bool {
	if len(a) != len(b) {
		return false
	}
	for i := range a {
		if a[i] != b[i] {
			return false
		}
	}
	return true
}

func TestCreateTable(t *testing.T) {
	got := types(t, "CREATE TABLE students (id INT PRIMARY KEY, name TEXT);")
	want := []TokenType{CREATE, TABLE, IDENTIFIER, LEFT_PAREN, IDENTIFIER, INT, PRIMARY, KEY, COMMA, IDENTIFIER, TEXT, RIGHT_PAREN, SEMICOLON, EOF}
	if !equal(got, want) {
		t.Errorf("got %v want %v", got, want)
	}
}

func TestQualifiedNameAndArithmetic(t *testing.T) {
	got := types(t, "students.id = marks.sid + 1 - 2 / 3")
	want := []TokenType{IDENTIFIER, DOT, IDENTIFIER, EQUAL, IDENTIFIER, DOT, IDENTIFIER, PLUS, NUMBER, MINUS, NUMBER, SLASH, NUMBER, EOF}
	if !equal(got, want) {
		t.Errorf("got %v want %v", got, want)
	}
}

func TestComparisonOperators(t *testing.T) {
	got := types(t, "< > <= >= <> != =")
	want := []TokenType{LESS_THAN, GREATER_THAN, LESS_EQUAL, GREATER_EQUAL, NOT_EQUAL, NOT_EQUAL, EQUAL, EOF}
	if !equal(got, want) {
		t.Errorf("got %v want %v", got, want)
	}
}

func TestEscapedQuote(t *testing.T) {
	toks, err := Tokenize("'it''s'")
	if err != nil || toks[0].Literal != "it's" {
		t.Errorf("got %v, %v", toks, err)
	}
}

func TestEmptyAndWhitespace(t *testing.T) {
	for _, in := range []string{"", "   \n\t "} {
		if got := types(t, in); !equal(got, []TokenType{EOF}) {
			t.Errorf("%q: got %v", in, got)
		}
	}
}

func TestCaseInsensitiveKeywords(t *testing.T) {
	got := types(t, "select SeLeCt SELECT")
	if !equal(got, []TokenType{SELECT, SELECT, SELECT, EOF}) {
		t.Errorf("got %v", got)
	}
}

func TestLineColumn(t *testing.T) {
	toks, _ := Tokenize("SELECT a\nFROM t")
	if toks[2].Type != FROM || toks[2].Line != 2 || toks[2].Column != 1 {
		t.Errorf("FROM position wrong: %v", toks[2])
	}
	if toks[1].Line != 1 || toks[1].Column != 8 {
		t.Errorf("a position wrong: %v", toks[1])
	}
}

func TestCommentAtEndWithoutNewline(t *testing.T) {
	got := types(t, "SELECT a -- trailing")
	if !equal(got, []TokenType{SELECT, IDENTIFIER, EOF}) {
		t.Errorf("got %v", got)
	}
}

func TestErrors(t *testing.T) {
	for _, in := range []string{"!", "123abc", "SELECT 'x", "a @ b", "#"} {
		if _, err := Tokenize(in); err == nil {
			t.Errorf("expected error for %q", in)
		}
	}
}

func FuzzTokenize(f *testing.F) {
	f.Add("SELECT * FROM t WHERE a = 'x''y';")
	f.Fuzz(func(t *testing.T, input string) {
		tokens, err := Tokenize(input)
		if err != nil {
			return
		}
		if tokens[len(tokens)-1].Type != EOF {
			t.Fatalf("missing EOF")
		}
	})
}
