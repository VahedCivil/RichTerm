#include <richterm/richterm.hpp>

int main() {
    richterm::Console console;
    richterm::Table table("Build matrix");
    table.add_column("Platform").add_column("Result", richterm::Alignment::center)
         .add_column("Time", richterm::Alignment::right)
         .add_row("Linux x86_64", "[green]PASS[/]", "0.042 s")
         .add_row("Windows x86_64", "[yellow]CHECK[/]", "0.061 s")
         .add_row("macOS arm64", "[green]PASS[/]", "0.038 s")
         .set_caption("Aligned columns with markup inside cells")
         .set_max_width(58).set_line_style("bright_black").show_lines();
    console.print(table);
}
