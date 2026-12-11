#include <richterm/richterm.hpp>

#include <chrono>

int main() {
    richterm::Console console;
    console.rule("Date and time");
    const auto now = std::chrono::system_clock::now();
    console.print("[dim]Date:[/] [yellow]{}[/]", richterm::format_date(now));
    console.print("[dim]Time:[/] [cyan]{}[/]", richterm::format_time(now));
    console.print("[dim]Elapsed:[/] [green]{}[/]",
                   richterm::format_duration(std::chrono::seconds{93784}));
}
