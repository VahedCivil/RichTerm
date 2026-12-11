#include <richterm/richterm.hpp>

int main() {
    richterm::Console console;
    console.rule("Format strings");
    console.print("Integer: [cyan]{:08d}[/]  grouped: [yellow]{:,}[/]", 314, 123456789);
    console.print("Hex: [magenta]{:#010x}[/]  percentage: [green]{:.1%}[/]", 48879, 0.875);
    console.print("Alignment: |{:<10}| |{:^10}| |{:>10}|", "left", "center", "right");
    console.print("Precision: {:.4f}", 3.141592653589793);
}
