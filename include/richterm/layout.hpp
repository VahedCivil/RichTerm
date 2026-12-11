#pragma once

#include "columns.hpp"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace richterm {

// A small row-oriented layout helper. Each row is rendered as aligned columns.
class Layout {
public:
    explicit Layout(std::size_t width = 80, std::size_t gap = 2)
        : width_(width), gap_(gap) {}

    Layout& add_row(std::vector<std::string> cells) {
        rows_.push_back(std::move(cells));
        return *this;
    }

    [[nodiscard]] std::string render() const {
        std::string result;
        for (const auto& row : rows_) {
            Columns columns(gap_);
            for (const auto& cell : row) columns.add(cell);
            if (!result.empty()) result += '\n';
            result += columns.render(width_);
        }
        return result;
    }

private:
    std::size_t width_;
    std::size_t gap_;
    std::vector<std::vector<std::string>> rows_;
};

} // namespace richterm
