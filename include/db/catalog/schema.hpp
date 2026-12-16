#pragma once

#include <cstdint>
#include <cstddef>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace db {
    // Identify supported datatype
    enum class TypeId : uint8_t {
        Boolean =1, Integer =2 , BigInt=3, Double=4, Varchar=5
    };

    // Return readable SQL name of data type
    const char* TypeName(TypeId t);

    // Represents the definition of a single table column.
    struct Column {
        std::string name;           // Column name, stored in lowercase for case-insensitive lookup.
        TypeId type{TypeId::Integer}; // Data type of the column.
        uint32_t max_length{0};     // Maximum length for VARCHAR columns; unused for other types.
        bool not_null{false};       // Whether the column can contain NULL values.
        bool primary_key{false};    // Whether the column is the primary key (implies NOT NULL).
    };

    class Schema {
        public:
            // Maximum number of columns allowed in a table.
            static constexpr size_t kMaxColumns = 64;

            // Maximum allowed length for a VARCHAR column.
            static constexpr uint32_t kMaxVarchar = 1024;

           // Constructs a schema from the provided column definitions.
            explicit Schema(std::vector<Column> columns);

            // Returns a read-only reference to all column definitions.
            const std::vector<Column>& Columns() const {
                return columns_;
            }

            // Returns the total number of columns in the schema.
            size_t ColumnCount() const {
                return columns_.size();
            }

            // Returns the column at the specified index.
            // Throws std::out_of_range if the index is invalid.
            const Column& GetColumn(size_t i) const {
                return columns_.at(i);
            }

            // Finds a column by name using case-insensitive matching.
            // Returns its zero-based index, or std::nullopt if not found.
            std::optional<size_t> FindColumn(const std::string& name) const;

            // Returns the zero-based index of the primary key column, if one exists.
            // Returns std::nullopt if the schema has no primary key.
            std::optional<size_t> PrimaryKeyIndex() const;

            // Validates the schema for structural and constraint violations.
            // Returns std::nullopt if valid, otherwise returns an error message.
            std::optional<std::string> Validate() const;


        private:
            // Stores column definitions in declaration order.
            std::vector<Column> columns_;

            // Maps lowercase column names to their corresponding indices.
            // Provides efficient column lookup.
            std::unordered_map<std::string, size_t> name_to_idx_;
    };

    // Converts a string to lowercase for case-insensitive identifier handling.
    std::string ToLower(std::string s);
}
