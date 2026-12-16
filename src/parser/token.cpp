#include "db/parser/token.hpp"
#include <cctype>
#include <unordered_map>

namespace db::parser {
    std::string Token::Describe() const {
        switch (type) {
            case TokenType::Eof : 
                return "End of Input";
            case TokenType::String :
                return "string '" + lexeme + "'";
            case TokenType::Error :
                return "Error: " + lexeme;
            default:
                return "'" +lexeme + "'";
        }
    }

    std::string_view TokenTypeName(TokenType t) {
        switch (t) {

            // Generates a switch case and returns the enum name.
        #define CASE(x) case TokenType::x: return #x;

            // Special tokens
            CASE(Eof) CASE(Error)

            // Literals and identifiers
            CASE(Identifier) CASE(Integer) CASE(Float) CASE(String)

            // DDL keywords
            CASE(Create) CASE(Drop) CASE(Table) CASE(Index) CASE(On)
            CASE(Unique) CASE(Default) CASE(If) CASE(Exists)
            CASE(Primary) CASE(Key)

            // DML keywords
            CASE(Insert) CASE(Into) CASE(Values) CASE(Select)
            CASE(From) CASE(Where) CASE(Update)
            CASE(Set) CASE(Delete)

            // Expressions and predicates
            CASE(And) CASE(Or) CASE(Not) CASE(Null)
            CASE(Is) CASE(True)  CASE(False) CASE(In)
            CASE(Between) CASE(Like)

            // Query clauses
            CASE(Order) CASE(By)
            CASE(Asc) CASE(Desc) CASE(Limit) CASE(Offset)
            CASE(Distinct) CASE(Group) CASE(Having) CASE(As)

            // Join keywords
            CASE(Inner) CASE(Left) CASE(Right)
            CASE(Outer) CASE(Join)

            // Transaction keywords
            CASE(Begin) CASE(Commit) CASE(Rollback)

            // Aggregate functions
            CASE(Count) CASE(Sum) CASE(Avg)
            CASE(Min) CASE(Max)

            // SQL data types
            CASE(IntType) CASE(FloatType) CASE(VarcharType) CASE(BoolType)

            // Comparison operators
            CASE(Eq) CASE(Ne) CASE(Lt) CASE(Le) CASE(Gt) CASE(Ge)

            // Arithmetic operators
            CASE(Plus) CASE(Minus) CASE(Star) CASE(Slash)

            // Punctuation
            CASE(LParen) CASE(RParen) CASE(Comma)
            CASE(Semicolon) CASE(Dot)

            // Avoid leaking the macro definition outside this function.
    #undef CASE
        }

        // Fallback for an unrecognized or newly added token type.
        return "Unknown";
    }

    std::optional<TokenType> LookupKeyword(std::string_view word) {
        static const std::unordered_map<std::string, TokenType> kKeywords = {

            // DDL keywords
            {"create", TokenType::Create},
            {"drop", TokenType::Drop},
            {"table", TokenType::Table},
            {"index", TokenType::Index},
            {"on", TokenType::On},
            {"unique", TokenType::Unique},
            {"default", TokenType::Default},
            {"if", TokenType::If},
            {"exists", TokenType::Exists},
            {"primary", TokenType::Primary},
            {"key", TokenType::Key},

            // DML keywords
            {"insert", TokenType::Insert},
            {"into", TokenType::Into},
            {"values", TokenType::Values},
            {"select", TokenType::Select},
            {"from", TokenType::From},
            {"where", TokenType::Where},
            {"update", TokenType::Update},
            {"set", TokenType::Set},
            {"delete", TokenType::Delete},

            // Expressions and predicates
            {"and", TokenType::And},
            {"or", TokenType::Or},
            {"not", TokenType::Not},
            {"null", TokenType::Null},
            {"is", TokenType::Is},
            {"true", TokenType::True},
            {"false", TokenType::False},
            {"in", TokenType::In},
            {"between", TokenType::Between},
            {"like", TokenType::Like},

            // Query clauses
            {"order", TokenType::Order},
            {"by", TokenType::By},
            {"asc", TokenType::Asc},
            {"desc", TokenType::Desc},
            {"limit", TokenType::Limit},
            {"offset", TokenType::Offset},
            {"distinct", TokenType::Distinct},
            {"group", TokenType::Group},
            {"having", TokenType::Having},
            {"as", TokenType::As},

            // Join keywords
            {"inner", TokenType::Inner},
            {"left", TokenType::Left},
            {"right", TokenType::Right},
            {"outer", TokenType::Outer},
            {"join", TokenType::Join},

            // Transaction keywords
            {"begin", TokenType::Begin},
            {"commit", TokenType::Commit},
            {"rollback", TokenType::Rollback},

            // Aggregate functions
            {"count", TokenType::Count},
            {"sum", TokenType::Sum},
            {"avg", TokenType::Avg},
            {"min", TokenType::Min},
            {"max", TokenType::Max},

            // SQL data types and their aliases
            {"int", TokenType::IntType},
            {"integer", TokenType::IntType},
            {"float", TokenType::FloatType},
            {"double", TokenType::FloatType},
            {"varchar", TokenType::VarcharType},
            {"text", TokenType::VarcharType},
            {"bool", TokenType::BoolType},
            {"boolean", TokenType::BoolType},
        };

        /*      Normalize the input word to lowercase.
        *
            The conversion to unsigned char is important because
            std::tolower() has undefined behavior for negative char
            values other than EOF.
        */
        std::string lower(word);

        for (char& c : lower) {
            c = static_cast<char>(
                std::tolower(static_cast<unsigned char>(c))
            );
        }

        /* Search for the normalized word in the keyword map.
        
            If found, return the associated TokenType.
            Otherwise, the word is not a reserved keyword.
        */
        if (auto it = kKeywords.find(lower); it != kKeywords.end()) {
            return it->second;
        }

        return std::nullopt;
    }   

    bool IsKeyword(TokenType type) {
        return type >= TokenType::Create && type<=TokenType::BoolType;
    }

    bool IsAggregate(TokenType t) {
        return t == TokenType::Count || t == TokenType::Sum || t == TokenType::Avg ||
            t == TokenType::Min || t == TokenType::Max;
    }

    bool IsTypeName(TokenType t) {
        return t == TokenType::IntType || t == TokenType::FloatType ||
            t == TokenType::VarcharType || t == TokenType::BoolType;
    }

    bool IsComparisonOp(TokenType t) {
        return t >= TokenType::Eq && t <= TokenType::Ge;
    } 

    bool IsLiteral(TokenType t) {
        return t == TokenType::Integer || t == TokenType::Float || t == TokenType::String ||
            t == TokenType::Null || t == TokenType::True || t == TokenType::False;
    }
}
