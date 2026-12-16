#include "db/catalog/schema.hpp"

#include <algorithm>
#include <cctype>
#include <utility>

namespace db {
    // Check whether TypeId is supported datatype
    bool isValidType(TypeId type) {
        switch (type) {
            case TypeId::Boolean:
            case TypeId::BigInt:
            case TypeId::Double:
            case TypeId::Integer:
            case TypeId::Varchar:
                return true;
        }
        return false;
    }


    // Converts string to lower case
    std::string ToLower(std::string s) {
        std::transform(s.begin(),s.end(),
            s.begin(), [](unsigned char c) {return std::tolower(c);}
        );

        return s;
    }

    // Return SQL representation of given data type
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

    // Initalize schema
    // Normalize column names and build index for efficient lookup
    Schema::Schema(std::vector<Column> columns) : columns_(std::move(columns)){
        for (size_t i=0; i<columns_.size();i++) {
            auto& c = columns_[i];

            // Normalize for case-sensitive look-up
            c.name = ToLower(c.name);

            // Primary key cannot be NULL values
            // Enforce NOT NULL constraint
            if (c.primary_key) c.not_null=true;

            // Map column names
            name_to_idx_.emplace(c.name,i);
        }
    }

    // Finds a column by name using case-insensitive matching.
    std::optional<size_t> Schema::FindColumn(const std::string& name) const {
        auto it = name_to_idx_.find(ToLower(name));

        // Returns its index if found, otherwise std::nullopt.
        if (it == name_to_idx_.end()) return std::nullopt;

        return it->second;
    }

    // Returns the index of the primary key column, if one exists.
    std::optional<size_t> Schema::PrimaryKeyIndex() const {
        for (size_t i=0;i<columns_.size();i++) {
            if (columns_[i].primary_key) return i;
        }

        return std::nullopt;
    }

    // Validates the schema for structural and constraint violations.
    std::optional<std::string> Schema::Validate() const {
        // Table must contain atleast one column
        if (columns_.empty())
            return "Table must contain atleast one column";

        // Maximum supported columns
        if (columns_.size() > kMaxColumns)
            return "Too many columns";
        
        // Duplicate entries
        if (name_to_idx_.size() != columns_.size()) 
            return "Duplicate column name";
        
        
        int pk_count=0;
        // Validate individual column definition
        for (const auto& c:columns_ ) {
            // Column name cannot be empty
            if (c.name.empty())
                return "Empty Column Name";
            
            // Column uses valid Data Type
            if (! isValidType(c.type))
                return "Invalid data type for column '" + c.name + "'";
            
            // Count number of primary keys
            if (c.primary_key) pk_count++;

            // Validate VARCHAR-specific length constraints.
            if (c.type == TypeId::Varchar) {
                if (c.max_length == 0 || c.max_length > kMaxVarchar)
                    return "VARCHAR length for '" + c.name + "' must be in [1, " + std::to_string(kMaxVarchar) + "]";
                }

            // Non-VARCHAR types must not specify a maximum length.
            else if (c.max_length != 0) {
                return "Length only allowed on VARCHAR column '" + c.name + "'";
            }
        }
        
        // We assume only 1 primary key in this verison
        if (pk_count>1)
            return "Composite Primary Keys are not supported in (v1)";
        
        // All validation passed
        return std::nullopt;
    }
}
