#include "db/parser/token.hpp"

#include <cctype>
#include <unordered_map>

namespace db::parser {

std::string Token::Describe() const {
    switch (type) {
        case TokenType::Eof:    return "end of input";
        case TokenType::String: return "string '" + lexeme + "'";
        default:                return "'" + lexeme + "'";
    }
}

std::string_view TokenTypeName(TokenType t) {
    switch (t) {
#define CASE(x) case TokenType::x: return #x;
        CASE(Eof) CASE(Error)
        CASE(Identifier) CASE(Integer) CASE(Float) CASE(String)
        CASE(Create) CASE(Drop) CASE(Table) CASE(Index) CASE(On) CASE(Unique)
        CASE(Default) CASE(If) CASE(Exists) CASE(Primary) CASE(Key)
        CASE(Insert) CASE(Into) CASE(Values) CASE(Select) CASE(From)
        CASE(Where) CASE(Update) CASE(Set) CASE(Delete)
        CASE(And) CASE(Or) CASE(Not) CASE(Null) CASE(Is) CASE(True) CASE(False)
        CASE(In) CASE(Between) CASE(Like)
        CASE(Order) CASE(By) CASE(Asc) CASE(Desc) CASE(Limit) CASE(Offset)
        CASE(Distinct) CASE(Group) CASE(Having) CASE(As)
        CASE(Inner) CASE(Left) CASE(Outer) CASE(Join)
        CASE(Begin) CASE(Commit) CASE(Rollback)
        CASE(Count) CASE(Sum) CASE(Avg) CASE(Min) CASE(Max)
        CASE(IntType) CASE(FloatType) CASE(VarcharType) CASE(BoolType)
        CASE(Eq) CASE(Ne) CASE(Lt) CASE(Le) CASE(Gt) CASE(Ge)
        CASE(Plus) CASE(Minus) CASE(Star) CASE(Slash)
        CASE(LParen) CASE(RParen) CASE(Comma) CASE(Semicolon) CASE(Dot)
#undef CASE
    }
    return "Unknown";
}

std::optional<TokenType> LookupKeyword(std::string_view word) {
    static const std::unordered_map<std::string, TokenType> kKeywords = {
        {"create", TokenType::Create}, {"drop", TokenType::Drop},
        {"table", TokenType::Table},   {"index", TokenType::Index},
        {"on", TokenType::On},         {"unique", TokenType::Unique},
        {"default", TokenType::Default}, {"if", TokenType::If},
        {"exists", TokenType::Exists}, {"primary", TokenType::Primary},
        {"key", TokenType::Key},       {"insert", TokenType::Insert},
        {"into", TokenType::Into},     {"values", TokenType::Values},
        {"select", TokenType::Select}, {"from", TokenType::From},
        {"where", TokenType::Where},   {"update", TokenType::Update},
        {"set", TokenType::Set},       {"delete", TokenType::Delete},
        {"and", TokenType::And},       {"or", TokenType::Or},
        {"not", TokenType::Not},       {"null", TokenType::Null},
        {"is", TokenType::Is},         {"true", TokenType::True},
        {"false", TokenType::False},   {"in", TokenType::In},
        {"between", TokenType::Between}, {"like", TokenType::Like},
        {"order", TokenType::Order},   {"by", TokenType::By},
        {"asc", TokenType::Asc},       {"desc", TokenType::Desc},
        {"limit", TokenType::Limit},   {"offset", TokenType::Offset},
        {"distinct", TokenType::Distinct}, {"group", TokenType::Group},
        {"having", TokenType::Having}, {"as", TokenType::As},
        {"inner", TokenType::Inner},   {"left", TokenType::Left},
        {"outer", TokenType::Outer},   {"join", TokenType::Join},
        {"begin", TokenType::Begin},   {"commit", TokenType::Commit},
        {"rollback", TokenType::Rollback},
        {"count", TokenType::Count},   {"sum", TokenType::Sum},
        {"avg", TokenType::Avg},       {"min", TokenType::Min},
        {"max", TokenType::Max},
        {"int", TokenType::IntType},   {"integer", TokenType::IntType},
        {"float", TokenType::FloatType}, {"double", TokenType::FloatType},
        {"varchar", TokenType::VarcharType}, {"text", TokenType::VarcharType},
        {"bool", TokenType::BoolType}, {"boolean", TokenType::BoolType},
    };
    std::string lower(word);
    for (char& c : lower) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (auto it = kKeywords.find(lower); it != kKeywords.end()) return it->second;
    return std::nullopt;
}

bool IsKeyword(TokenType t) { return t >= TokenType::Create && t <= TokenType::BoolType; }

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

}  // namespace db::parser
