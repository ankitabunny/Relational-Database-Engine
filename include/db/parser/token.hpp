#pragma once

#include <cstddef>
#include <string>
#include <string_view>
#include <optional>

namespace db::parser {
    /*  --------------------------          Token Type          ----------------------------------------
        Define all token category recoginised by SQL lexer
        Lexer read SQL query charecter by charecter into meaningful units

        Provide strongly typed enumarators, preventing accidental conversion and naming conflicts
    */
    enum class TokenType {
        // Special Charecters
        Eof,Error,

        // Identifiers  -   User defined names (Table and column names)
        Identifier,

        // Literals     -  Constant values in SQL 
        Integer, Float, String,
        
        //  ------------------          SQL Keywords        ------------------------
        // Data Define
        Create, Drop, Table, Index, On,
        Unique, Default, If, Exists,
        Primary, Key,

        // Data Manipulation
        Insert, Into, Values, 
        Select, From, Where, Update, Set, Delete,

        // Logical operators
        And, Or, Not, Null, 
        Is, In, Between, Like,
        True, False,

        // Query Clauses
        Order, By, Asc, Desc, Limit, Distinct, Group, As, Having, Offset,

        // Constraint Keywords
        Inner, Outer, Join, Left, Right,

        // Transaction keyword
        Begin, Commit, Rollback,

        // Aggregate Function
        Count, Sum, Avg, Min, Max,

        // SQL Data Type
        IntType, FloatType, VarcharType, BoolType,

        // Comparision Operator
        Eq,Ne,Lt,Gt,Le,Ge,

        // Arethematic Operators
        Plus,Minus, Star, Slash,

        // Punctuation
        LParen, RParen, Comma, Semicolon,Dot
    };

    /*  --------------------------              Token           ----------------------------------------
        Represent one individual token produced by lexer

        It consist of 4 pieces
            Type : Identified by TokenType
            Lexeme : Stores actual text 
            Line : Store line number where text begin
            Column : Store column number where text begin
        
        Tokens are passed from lexer to parser which uses SQL AST to construct
    */
   struct Token {
        // Category of Token -> By default EOF
        TokenType type{TokenType::Eof};

        std::string lexeme;
        std::size_t line{1},column{1};      // 1-based indexing


        bool Is(TokenType t) const {
            return type==t;
        }

        // Readable form of error messgae
        std::string Describe() const;
    };

    // Debug name of the enumerator, e.g. "Select".
    std::string_view TokenTypeName(TokenType type);

    // Case-insensitive keyword lookup; nullopt if `word` is a plain identifier.
    std::optional<TokenType> LookupKeyword(std::string_view word);

    // Classification helpers (used by the parser to keep grammar code readable).
    bool IsKeyword(TokenType type);
    bool IsAggregate(TokenType type);       
    bool IsTypeName(TokenType type);        
    bool IsComparisonOp(TokenType type);    
    bool IsLiteral(TokenType type);         

}
