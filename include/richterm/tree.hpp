#pragma once

#include "console.hpp"
#include "unicode.hpp"

#include <cstddef>
#include <list>
#include <iterator>
#include <optional>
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

    Tree& set_guide_color(Color color) noexcept {
        guide_color_ = color;
        guide_rgb_.reset();
        return *this;
    }

    Tree& set_guide_color(RGBColor color) noexcept {
        guide_rgb_ = color;
        guide_color_.reset();
        return *this;
    }

    Tree& clear_guide_color() noexcept {
        guide_color_.reset();
        guide_rgb_.reset();
        return *this;
    }

    [[nodiscard]] std::string render() const {
        std::string output = label_;
        std::size_t index = 0;
        for (const auto& child : children_)
            child.append_to(output, {}, ++index == children_.size(), guide_tag());
        return output;
    }

private:
    [[nodiscard]] std::string guide_tag() const {
        if (guide_rgb_) {
            constexpr char hex[] = "0123456789ABCDEF";
            std::string tag{"[#"};
            for (const auto channel : {guide_rgb_->red, guide_rgb_->green, guide_rgb_->blue}) {
                tag += hex[channel >> 4];
                tag += hex[channel & 0x0F];
            }
            tag += ']';
            return tag;
        }
        if (guide_color_) {
            static constexpr const char* names[] = {
                "black", "red", "green", "yellow", "blue", "magenta", "cyan", "white",
                "bright_black", "bright_red", "bright_green", "bright_yellow", "bright_blue",
                "bright_magenta", "bright_cyan", "bright_white", "default"
            };
            const auto value = static_cast<std::size_t>(*guide_color_);
            if (value < std::size(names)) return "[" + std::string(names[value]) + "]";
        }
        return {};
    }

    void append_to(std::string& output, const std::string& prefix, bool last,
                   const std::string& guide) const {
        output += '\n';
        output += prefix;
        const std::string connector = last ? "└── " : "├── ";
        if (!guide.empty()) output += guide + connector + "[/]";
        else output += connector;
        output += label_;

        const std::string child_prefix = prefix + (last ? "    " : "│   ");
        const std::string own_guide = guide_tag();
        const std::string& child_guide = own_guide.empty() ? guide : own_guide;
        std::size_t index = 0;
        for (const auto& child : children_)
            child.append_to(output, child_prefix, ++index == children_.size(), child_guide);
    }

    std::string label_;
    std::list<Tree> children_;
    std::optional<Color> guide_color_;
    std::optional<RGBColor> guide_rgb_;
};

inline std::ostream& operator<<(std::ostream& output, const Tree& tree) {
    return output << tree.render();
}

} // namespace richterm
