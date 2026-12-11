#include <richterm/richterm.hpp>

int main() {
    richterm::Console console;
    richterm::Columns columns(3);
    columns.add("Console").add("Markup").add("Tables").add("Progress").add("Status").add("Logging");
    console.rule("Columns");
    console.print(columns.render(60));

    richterm::Layout layout(60, 4);
    layout.add_row({"[bold cyan]Component[/]", "[bold cyan]State[/]"})
          .add_row({"Tree", "[green]Ready[/]"})
          .add_row({"Columns", "[green]Ready[/]"})
          .add_row({"Layout", "[green]Ready[/]"});
    console.rule("Layout rows");
    console.print(layout.render());
}
