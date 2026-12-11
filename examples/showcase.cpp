#include <richterm/richterm.hpp>

#include <chrono>
#include <thread>

int main() {
    using namespace richterm;
    Console console;
    console.SetTheme(Theme::OneDarkPro());
    console.rule("RichTerm 0.4.0 — Live terminal showcase");
    console.print("[bold cyan]Modern C++20 terminal UI[/]  [dim]One header-only library[/]");
    console.print("[b g]SUCCESS[/]  [y]WARNING[/]  [bold red]ERROR[/]  [i bl]information[/]");
    console.print("[u]Nested styles[/]: [bold]bold [i]and italic[/] bold[/], [white on bl] background [/]");

    Table table("Release overview");
    table.add_column("Component", Alignment::left)
         .add_column("State", Alignment::center)
         .add_column("Version", Alignment::right)
         .add_row("Console / Themes", "[green]READY[/]", "0.4.0")
         .add_row("BBCode / Formatting", "[green]READY[/]", "C++20")
         .add_row("Progress / Status", "[green]LIVE[/]", "multi-task")
         .set_caption("Styled output with aligned columns");
    console.print(table);

    Panel panel("Custom themes, markup aliases, date/time formatting, tables and live progress.", "What is included");
    panel.set_width(72).set_border_style("cyan").set_padding(1);
    console.print(panel);
    const auto now = std::chrono::system_clock::now();
    console.print("[dim]Local system date:[/] [yellow]{}[/]  [dim]time:[/] [cyan]{}[/]",
                  format_date(now), format_time(now));

    Progress progress(console, 30, true, 15.0);
    progress.set_description_width(19);
    progress.set_description_alignment(ProgressAlignment::right);
    progress.set_time_format("{m}:{s}");
    const auto download = progress.add_task("Download assets", 100.0);
    const auto compile = progress.add_task("Compile modules", 80.0);
    const auto scan = progress.add_task("Scan files", std::nullopt);
    progress.start();
    for (int step = 1; step <= 100; ++step) {
        progress.update(download, static_cast<double>(step));
        if (step <= 80) progress.update(compile, static_cast<double>(step));
        if (step % 4 == 0) progress.advance(scan, 4.0);
        std::this_thread::sleep_for(std::chrono::milliseconds{18});
    }
    progress.stop();

    Status status(console, "Finalizing showcase", 12.0);
    status.start();
    std::this_thread::sleep_for(std::chrono::milliseconds{450});
    status.update("All demonstration tasks completed");
    std::this_thread::sleep_for(std::chrono::milliseconds{350});
    status.stop("Showcase completed — thank you!");
    console.rule("End of showcase");
}
