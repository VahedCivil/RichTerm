#pragma once

#include "table.hpp"

#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace richterm {

// A small adapter that renders a rectangular string matrix through Table.
class Matrix {
public:
    explicit Matrix(std::vector<std::vector<std::string>> values, std::string title = {})
        : values_(std::move(values)), title_(std::move(title)) {
        if (values_.empty()) return;
        const std::size_t columns = values_.front().size();
        for (const auto& row : values_) {
            if (row.size() != columns)
                throw std::invalid_argument("Matrix rows must all have the same number of columns");
        }
    }

    [[nodiscard]] std::size_t row_count() const noexcept { return values_.size(); }
    [[nodiscard]] std::size_t column_count() const noexcept {
        return values_.empty() ? 0 : values_.front().size();
    }

    [[nodiscard]] std::string render() const {
        if (values_.empty() || column_count() == 0) return {};
        Table table(title_);
        for (std::size_t column = 0; column < column_count(); ++column)
            table.add_column("Column " + std::to_string(column + 1));
        for (const auto& row : values_) table.add_row(row);
        return table.render();
    }

private:
    std::vector<std::vector<std::string>> values_;
    std::string title_;
};

inline void print(Console& console, const Matrix& matrix) { console.print(matrix.render()); }
inline void Console::print(const Matrix& matrix) { print(matrix.render()); }

} // namespace richterm
