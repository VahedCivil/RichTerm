#include <richterm/richterm.hpp>

int main() {
    richterm::Console console;
    console.SetColor(richterm::Color::bright_white, richterm::Color::black);
    console.rule("Console basics");
    console.print("[b g]✓[/] print() and println() write complete lines.");
    console.write("[y]write()[/] keeps the cursor on this line — ");
    console.println("[green]done[/]");
    console.print("[dim]Color mode:[/] {}", console.color_enabled() ? "enabled" : "disabled");
    console.pause(std::chrono::milliseconds{100});
}
