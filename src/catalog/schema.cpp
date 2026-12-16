
#include "db/catalog/schema.hpp"
#include <algorithm>
#include <cctype>

namespace db {

std::string ToLower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return s;
}

const char* TypeName(TypeId t) {
  switch (t) {
    case TypeId::Boolean: return "BOOLEAN";
    case TypeId::Integer: return "INTEGER";
    case TypeId::BigInt:  return "BIGINT";
    case TypeId::Double:  return "DOUBLE";
    case TypeId::Varchar: return "VARCHAR";
  }
  return "UNKNOWN";
}

Schema::Schema(std::vector<Column> columns) : columns_(std::move(columns)) {
  for (size_t i = 0; i < columns_.size(); ++i) {
    auto& c = columns_[i];
    c.name = ToLower(c.name);
    if (c.primary_key) c.not_null = true;
    name_to_idx_.emplace(c.name, i);  // first occurrence wins; Validate() reports dups
  }
}

std::optional<size_t> Schema::FindColumn(const std::string& name) const {
  auto it = name_to_idx_.find(ToLower(name));
  if (it == name_to_idx_.end()) return std::nullopt;
  return it->second;
}

std::optional<size_t> Schema::PrimaryKeyIndex() const {
  for (size_t i = 0; i < columns_.size(); ++i)
    if (columns_[i].primary_key) return i;
  return std::nullopt;
}

std::optional<std::string> Schema::Validate() const {
  if (columns_.empty()) return "table must have at least one column";
  if (columns_.size() > kMaxColumns) return "too many columns";
  if (name_to_idx_.size() != columns_.size()) return "duplicate column name";
  int pk_count = 0;
  for (const auto& c : columns_) {
    if (c.name.empty()) return "empty column name";
    if (c.primary_key) ++pk_count;
    if (c.type == TypeId::Varchar) {
      if (c.max_length == 0 || c.max_length > kMaxVarchar)
        return "VARCHAR length for '" + c.name + "' must be in [1, " +
               std::to_string(kMaxVarchar) + "]";
    } else if (c.max_length != 0) {
      return "length only allowed on VARCHAR column '" + c.name + "'";
    }
  }
  if (pk_count > 1) return "composite primary keys are not supported (v1)";
  return std::nullopt;
}

}  // namespace db
