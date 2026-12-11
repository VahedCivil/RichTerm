
#pragma once

#include "console.hpp"
#include "unicode.hpp"

#include <cstddef>
#include <list>
#include <string>
#include <utility>

namespace richterm {

class Tree {
public:
    explicit Tree(std::string label = {}) : label_(std::move(label)) {}

    Tree& add(std::string label) {
        children_.emplace_back(std::move(label));
        return children_.back();
    }

    [[nodiscard]] std::string render() const {
        std::string output = label_;

        std::size_t index = 0;
        for (const auto& child : children_) {
            child.append_to(output, {}, ++index == children_.size());
        }

        return output;
    }

private:
    void append_to(std::string& output, const std::string& prefix, bool last) const {
        output += '\n';
        output += prefix;
        output += last ? "└── " : "├── ";
        output += label_;

        const std::string child_prefix = prefix + (last ? "    " : "│   ");

        std::size_t index = 0;
        for (const auto& child : children_) {
            child.append_to(output, child_prefix, ++index == children_.size());
        }
    }

    std::string label_;
    std::list<Tree> children_;
};

inline std::ostream& operator<<(std::ostream& output, const Tree& tree) {
    return output << tree.render();
}

} // namespace richterm
