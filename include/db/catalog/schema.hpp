#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace db {

enum class TypeId : uint8_t { Boolean = 1, Integer = 2, BigInt = 3, Double = 4, Varchar = 5 };

const char* TypeName(TypeId t);

struct Column {
  std::string name;          // stored lowercase (identifiers are case-insensitive)
  TypeId type{TypeId::Integer};
  uint32_t max_length{0};    // VARCHAR(n) only
  bool not_null{false};
  bool primary_key{false};   // implies not_null
};

class Schema {
 public:
  static constexpr size_t kMaxColumns = 64;
  static constexpr uint32_t kMaxVarchar = 1024;  // must fit in a 4096B page with slack

  explicit Schema(std::vector<Column> columns);

  const std::vector<Column>& Columns() const { return columns_; }
  size_t ColumnCount() const { return columns_.size(); }
  const Column& GetColumn(size_t i) const { return columns_.at(i); }

  // Case-insensitive lookup.
  std::optional<size_t> FindColumn(const std::string& name) const;
  std::optional<size_t> PrimaryKeyIndex() const;

  // std::nullopt => valid; otherwise the error message.
  std::optional<std::string> Validate() const;

 private:
  std::vector<Column> columns_;
  std::unordered_map<std::string, size_t> name_to_idx_;
};

std::string ToLower(std::string s);

}  // namespace db
