#include <richterm/richterm.hpp>

#include <algorithm>
#include <array>
#include <chrono>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

int main() {
    using namespace richterm;
    Console console;

    console.rule("RichTerm 1.0.0 — C++20 terminal presentation");
    console.print("[bold cyan]Header-only terminal UI[/]  [dim]No third-party runtime dependencies[/]");

    console.rule("Styles and colors");
    console.print("[bold]bold[/]  [dim]dim[/]  [italic]italic[/]  [underline]underline[/]  [reverse]reverse[/]  [strike]strike[/]  [blink]blink[/]");
    console.print("[green]success[/]  [yellow]warning[/]  [red]error[/]  [white on blue] background [/]");
    console.print("RGB/Hex: [#FF3B6B]coral[/] [#36CFC9]turquoise[/] [#A78BFA]violet[/]");
    console.write("Spectrum: ");
    constexpr std::array<RGBColor, 12> spectrum{
        rgb(255, 0, 0), rgb(255, 64, 0), rgb(255, 128, 0), rgb(255, 192, 0),
        rgb(192, 255, 0), rgb(64, 255, 0), rgb(0, 255, 64), rgb(0, 255, 192),
        rgb(0, 192, 255), rgb(0, 64, 255), rgb(128, 0, 255), rgb(255, 0, 192)
    };
    for (const auto color : spectrum) console.write("{}  ", color);
    console.print("");

    console.rule("Formatter and markup");
    console.print("decimal={:,}  hex={:#08X}  binary={:#b}", 123456789, 48879, 42);
    console.print("fixed={:.3f}  scientific={:.2e}  percent={:.1%}", 3.1415926, 1234.0, 0.875);
    console.print("[bold cyan]Nested [italic]BBCode[/] markup[/] and short closing tags.");

    console.rule("Table, Panel and Matrix");
    Table table("Build matrix");
    table.add_column("Platform").add_column("Compiler").add_column("Standard", Alignment::center)
         .add_row("Linux", "GCC / Clang", "C++20")
         .add_row("Windows", "MSVC", "C++20")
         .add_row("macOS", "AppleClang", "C++20");
    console.print(table);
    Panel panel("A compact C++20 terminal library with formatted output, structured widgets and live progress.",
                "About RichTerm");
    panel.set_width(72).set_padding(1).set_border_style("cyan");
    console.print(panel);
    Matrix matrix({{"12", "18", "24"}, {"16", "20", "28"}}, "Sample matrix");
    console.print(matrix);

    console.rule("Tree, Columns and Layout");
    Tree tree("RichTerm");
    tree.set_guide_color(rgb(70, 170, 255));
    tree.add("include").add("richterm").add("console.hpp");
    auto& examples = tree.add("examples");
    examples.add("showcase.cpp");
    examples.add("progress.cpp");
    console.print(tree.render());
    Columns columns(3);
    columns.add("Console").add("Formatter").add("Table").add("Panel").add("Tree").add("Progress");
    console.print(columns.render(64));
    Layout layout(64, 4);
    layout.add_row({"[bold cyan]Component[/]", "[bold cyan]Status[/]"})
          .add_row({"CMake package", "[green]Available[/]"})
          .add_row({"C++ standard", "[green]C++20[/]"});
    console.print(layout.render());

    console.rule("Logging and date/time");
    Logger logger(console, "showcase");
    logger.info("Showcase started");
    logger.warning("Blink and RGB support depend on the terminal emulator");
    const auto now = std::chrono::system_clock::now();
    console.print("Date: [yellow]{}[/]  Time: [cyan]{}[/]", format_date(now), format_time(now));

    console.rule("Live Progress");
    Progress progress(console, 28, true, 8.0);
    progress.set_description_width(18);
    progress.set_description_alignment(ProgressAlignment::right);
    const auto download = progress.add_task("Download assets", 100.0);
    const auto compile = progress.add_task("Compile modules", 80.0);
    progress.start();
    for (int step = 0; step <= 20; ++step) {
        progress.update(download, static_cast<double>(step * 5));
        progress.update(compile, static_cast<double>(std::min(step * 4, 80)));
        std::this_thread::sleep_for(std::chrono::milliseconds{140});
    }
    progress.stop();

    console.rule("Live Status");
    Status status(console, "Preparing final report", 5.0);
    status.start();
    std::this_thread::sleep_for(std::chrono::milliseconds{650});
    status.update("Validating output and package metadata");
    std::this_thread::sleep_for(std::chrono::milliseconds{650});
    status.stop("Showcase completed");

    console.rule("End of showcase");
}
