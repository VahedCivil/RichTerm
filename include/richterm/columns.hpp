#pragma once

#include "unicode.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <stdexcept>
#include <utility>
#include <vector>

namespace richterm {

namespace detail {
inline std::string strip_ansi_for_columns(std::string_view text) {
    std::string result;
    result.reserve(text.size());
    for (std::size_t i = 0; i < text.size();) {
        if (text[i] == '\x1b' && i + 1 < text.size() && text[i + 1] == '[') {
            std::size_t end = i + 2;
            while (end < text.size() && (text[end] < '@' || text[end] > '~')) ++end;
            if (end < text.size()) { i = end + 1; continue; }
        }
        result += text[i++];
    }
    return result;
}

inline std::vector<std::string> split_column_lines(std::string_view value) {
    std::vector<std::string> lines;
    std::size_t begin = 0;
    for (;;) {
        const auto end = value.find('\n', begin);
        lines.emplace_back(value.substr(begin, end == std::string_view::npos
            ? value.size() - begin : end - begin));
        if (end == std::string_view::npos) break;
        begin = end + 1;
    }
    return lines;
}
}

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
        const std::size_t usable_width = width - gap * (column_count - 1);
        const std::size_t base_width = usable_width / column_count;
        const std::vector<std::size_t> column_widths(column_count, base_width);

        std::vector<std::string> output;
        const std::size_t row_count = (items_.size() + column_count - 1) / column_count;
        for (std::size_t row = 0; row < row_count; ++row) {
            std::vector<std::vector<std::string>> cells(column_count);
            std::size_t row_height = 1;
            for (std::size_t column = 0; column < column_count; ++column) {
                const std::size_t index = row * column_count + column;
                if (index >= items_.size()) continue;
                cells[column] = detail::split_column_lines(items_[index]);
                row_height = std::max(row_height, cells[column].size());
            }

            for (std::size_t line_index = 0; line_index < row_height; ++line_index) {
                std::string line;
                for (std::size_t column = 0; column < column_count; ++column) {
                    const std::size_t index = row * column_count + column;
                    if (index >= items_.size()) break;
                    if (column > 0) line.append(gap, ' ');
                    const std::string cell_line = line_index < cells[column].size()
                        ? cells[column][line_index] : std::string{};
                    line += cell_line;
                    if (column + 1 < column_count) {
                        const std::size_t visible = detail::utf8_width(
                            detail::strip_ansi_for_columns(cell_line));
                        if (visible < column_widths[column])
                            line.append(column_widths[column] - visible, ' ');
                    }
                }
                output.push_back(std::move(line));
            }
        }

        std::string result;
        for (std::size_t i = 0; i < output.size(); ++i) {
            if (i != 0) result += '\n';
            result += output[i];
        }
        return result;
    }

private:
    std::size_t gap_;
    std::vector<std::string> items_;
};

} // namespace richterm
