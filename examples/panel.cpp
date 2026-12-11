#include <richterm/richterm.hpp>

int main() {
    richterm::Console console;
    richterm::Panel panel("[green]Build succeeded[/]. All targets compiled with C++20.\n"
                          "[dim]Install:[/] cmake --install build",
                          "Release summary");
    panel.set_width(56).set_padding(1).set_border_style("cyan");
    console.print(panel);
}
