#pragma once

#include "unicode.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace richterm {

class Columns {
public:
    explicit Columns(std::size_t gap = 2) : gap_(gap) {}

    Columns& add(std::string value) {
        items_.push_back(std::move(value));
        return *this;
    }

    [[nodiscard]] std::string render(std::size_t width) const {
        if (items_.empty()) return {};
        if (width == 0) throw std::invalid_argument("Columns width must be greater than zero");
        const std::size_t gap = std::min(gap_, width - 1);
        const std::size_t maximum_columns = 1 + (width - 1) / (gap + 1);
        const std::size_t column_count = std::min(items_.size(), maximum_columns);
        const std::size_t column_width = (width - gap * (column_count - 1)) / column_count;
        std::vector<std::string> output;
        for (std::size_t row = 0; row < (items_.size() + column_count - 1) / column_count; ++row) {
            std::string line;
            for (std::size_t column = 0; column < column_count; ++column) {
                const std::size_t index = row * column_count + column;
                if (index >= items_.size()) break;
                if (!line.empty()) line.append(gap, ' ');
                line += items_[index];
                const std::size_t used = detail::utf8_width(items_[index]);
                if (column + 1 < column_count && used < column_width)
                    line.append(column_width - used, ' ');
            }
            output.push_back(std::move(line));
        }
        std::string result;
        for (const auto& line : output) {
            if (!result.empty()) result += '\n';
            result += line;
        }
        return result;
    }

private:
    std::size_t gap_;
    std::vector<std::string> items_;
};

} // namespace richterm
