#include <richterm/richterm.hpp>

int main() {
    richterm::Console console;
    console.rule("BBCode markup");
    console.print("[bold cyan]Full names[/] and [b c]short aliases[/] work together.");
    console.print("[y on bl] Yellow on blue [/y on bl] [i]italic[/] [u]underline[/] [strike]strike[/]");
    console.print("[bold]Nested [i]styles[/] restore the outer style.[/]");
    console.print(richterm::Console::escape_markup("[literal] text is not parsed as markup"));
}
