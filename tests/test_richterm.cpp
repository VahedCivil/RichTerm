#include <richterm/richterm.hpp>

#include <cmath>
#include <chrono>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
template <typename Function>
void require_throws(Function&& function, const char* message) {
    bool thrown = false;
    try { function(); } catch (const std::exception&) { thrown = true; }
    require(thrown, message);
}
}

int main() {
    using namespace richterm;

    static_assert(static_cast<unsigned>(Style::reset) == 6,
                  "Existing Style enum values must remain stable");
    require(detail::truncate_ansi("abcdef", 4) == "abcd",
            "ANSI-aware truncation must respect the requested display width");
    require(detail::truncate_ansi("\x1b[31m界ab\x1b[0m", 2) == "\x1b[31m界\x1b[0m",
            "ANSI-aware truncation must preserve wide UTF-8 clusters and reset styles");
    // Format strings: braces, width, alignment, numeric bases, signs and precision.
    require(format("{} {} {{ok}}", "RichTerm", 17) == "RichTerm 17 {ok}", "Basic formatting failed");
    require(format("{:#08x}", 48879) == "0x00beef", "Alternate hexadecimal or zero padding failed");
    require(format("{:+d} {:,}", 42, 123456789) == "+42 123,456,789", "Sign or digit grouping failed");
    require(format("{:.3f}", 3.141592653589793) == "3.142", "Fixed floating-point precision failed");
    require(format("{:.2e}", 1234.0) == "1.23e+03", "Scientific formatting failed");
    require(format("|{:<6}|{:^6}|{:>6}|", "a", "b", "c") == "|a     |  b   |     c|", "Text alignment failed");
    require(format("{:*>6}", "OK") == "****OK", "Custom fill character failed");
    require(format("{:.3s}", "console") == "con", "String precision failed");
    const std::string owned_text = "owned string";
    require(format("|{:>14s}|", owned_text) == "|  owned string|", "std::string formatting failed");
    require(format("{:_}", 1234567) == "1_234_567", "Underscore digit grouping failed");
    require(format("{:X} {:#b}", 255, 10) == "FF 0b1010", "Uppercase hexadecimal or binary format failed");
    require(format("{:b} {:#o}", 10, 8) == "1010 0o10", "Binary or octal formatting failed");
    require(format("{:.1%}", 0.125) == "12.5%", "Percentage format failed");
    require(format("{:#.3g}", 12.0) == "12.0", "Alternate general floating format failed");
    require(format("{:.2a}", 1.5).find("0x") == 0, "Hexadecimal floating format failed");
    require_throws([] { (void)format("{:1000001}", 1); }, "Excessive width must throw without overflow");
    require_throws([] { (void)format("{:.100001f}", 1.0); }, "Excessive precision must throw without overflow");
    require_throws([] { (void)format("{"); }, "Unmatched opening brace must throw");
    require_throws([] { (void)format("}"); }, "Unmatched closing brace must throw");
    require_throws([] { (void)format("{}", 1, 2); }, "Extra arguments must throw");
    require_throws([] { (void)format("{} {}"); }, "Missing arguments must throw");
    require_throws([] { (void)format("{:d}", "wrong"); }, "Incompatible type must throw");
    const char* null_text = nullptr;
    require_throws([&] { (void)format("{}", null_text); }, "Null C string must throw");

    // Console output and BBCode-style tags. Use forced color to inspect exact escape sequences.
    std::ostringstream sink;
    Console console(sink, ConsoleOptions{ColorMode::always, 80, true});
    console.print("Where there is a [bold cyan]Will[/bold cyan] there [u]is[/u] a [i]way[/i].");
    const auto markup = sink.str();
    require(markup.find("\x1b[36;1mWill\x1b[0m") != std::string::npos, "Bold cyan markup failed");
    require(markup.find("\x1b[4mis\x1b[0m") != std::string::npos, "Underline markup failed");
    require(markup.find("\x1b[3mway\x1b[0m") != std::string::npos, "Italic markup failed");
    sink.str({}); sink.clear();
    console.print("{{literal bracket}} [red]red[/red]");
    require(sink.str().find("{literal bracket}") != std::string::npos, "Escaped markup bracket failed");
    require(sink.str().find("\x1b[31mred\x1b[0m") != std::string::npos, "Basic color markup failed");
    sink.str({}); sink.clear();
    console.print("[bold]top-level close[/] plain");
    require(sink.str().find("\x1b[1mtop-level close\x1b[0m plain") != std::string::npos,
            "Short closing BBCode tag failed");
    sink.str({}); sink.clear();
    console.print("[bold][red]nested[/] outer[/]");
    require(sink.str().find("\x1b[31;1mnested\x1b[0m") != std::string::npos &&
            sink.str().find("\x1b[1m outer\x1b[0m") != std::string::npos,
            "Nested short BBCode closing tags failed");
    sink.str({}); sink.clear();
    console.print(Console::escape_markup("[red]literal[/red]"));
    require(sink.str().find("[red]literal[/red]") != std::string::npos &&
            sink.str().find("\x1b[") == std::string::npos, "Markup escaping helper failed");
    sink.str({}); sink.clear();
    console.write_live_line("status update");
    require(sink.str().find("\rstatus update\x1b[K") != std::string::npos &&
            sink.str().find("\x1b[2K") == std::string::npos,
            "Live line update should write then erase trailing characters, not clear before drawing");
    std::ostringstream narrow_sink;
    Console narrow_console(narrow_sink, {ColorMode::never, 5, true});
    narrow_console.write_live_line("abcdef");
    require(narrow_sink.str() == "\rabcd\x1b[K",
            "Live line output must reserve the last terminal cell to avoid wrapping");
    sink.str({}); sink.clear();
    console.write_live_frame("first\nsecond", 0);
    const auto first_frame = sink.str();
    require(first_frame.find("first\n") != std::string::npos &&
            first_frame.find("second") != std::string::npos &&
            first_frame.ends_with("\x1b[1A\r"),
            "Multi-line live frame must restore cursor to the first row");
    sink.str({}); sink.clear();
    console.write_live_frame("updated", 2);
    require(sink.str().find("\r\x1b[2Kupdated") == 0 &&
            sink.str().find("\x1b[2Kupdated") != std::string::npos &&
            sink.str().find("\n\r\x1b[2K") != std::string::npos,
            "Live frame update must clear stale rows and keep cursor anchored");
    sink.str({}); sink.clear();
    console.finish_live_frame(3);
    require(sink.str() == "\x1b[2B\r\n", "Finishing a live frame must leave the cursor below it");
    sink.str({}); sink.clear();
    console.print("[b y]short aliases[/]");
    require(sink.str().find("\x1b[33;1mshort aliases\x1b[0m") != std::string::npos,
            "Short bold/yellow markup aliases failed");
    sink.str({}); sink.clear();
    console.print("Date: [yellow]{}[/]", "2026-12-12");
    require(sink.str().find("\x1b[33m2026-12-12\x1b[0m") != std::string::npos &&
            sink.str().find("[/]") == std::string::npos,
            "Markup tags spanning format arguments must preserve style state");
    sink.str({}); sink.clear();
    console.print("[cyan]{:08d}[/] [green]{:.1%}[/]", 314, 0.875);
    require(sink.str().find("\x1b[36m00000314\x1b[0m") != std::string::npos &&
            sink.str().find("\x1b[32m87.5%\x1b[0m") != std::string::npos &&
            sink.str().find("[/]") == std::string::npos,
            "Formatted numeric fields must retain surrounding markup");
    console.SetColor(Color::green);
    sink.str({}); sink.clear(); console.print("default color");
    require(sink.str().find("\x1b[32mdefault color\x1b[0m") != std::string::npos,
            "Console default color failed");

    // Colorma-style formatting tokens.
    sink.str({}); sink.clear();
    console.print("{}green {}red{}", Color::green, Color::red, Style::reset);
    require(sink.str().find("\x1b[32mgreen \x1b[0m") != std::string::npos, "Foreground token failed");
    require(sink.str().find("\x1b[31mred\x1b[0m") != std::string::npos, "Color switch token failed");
    sink.str({}); sink.clear();
    console.print("{}OK{}", Color::black + on(Color::bright_green) + Style::bold, Style::reset);
    require(sink.str().find("\x1b[30;102;1mOK\x1b[0m") != std::string::npos, "Combined style token failed");
    sink.str({}); sink.clear();
    require_throws([&] { console.print("prefix {}", 7, 8); }, "Extra Console arguments must throw");
    require(sink.str().empty(), "Format errors must not partially write to Console");

    // Automatic color mode remains plain when writing to an in-memory stream.
    std::ostringstream plain;
    Console plain_console(plain, ConsoleOptions{ColorMode::automatic, 80, true});
    plain_console.print("[red]plain[/red]");
    require(plain.str() == "plain\n", "Automatic mode must not color redirected streams");
    const auto automatic_colorized = colorize("plain", Color::red, ColorMode::automatic);
    require(automatic_colorized == "plain", "Standalone automatic colorize must respect redirected stdout");

    const auto rgb_value = rgb(255, 41, 162);
    StyleState rgb_foreground_state;
    rgb_foreground_state.foreground_rgb = rgb_value;
    const auto rgb_ansi = to_ansi(rgb_foreground_state, "rgb", ColorMode::always);
    require(rgb_ansi.find("\x1b[38;2;255;41;162m") == 0, "RGB foreground ANSI encoding failed");
    StyleState rgb_background_state;
    rgb_background_state.background_rgb = rgb(1, 2, 3);
    const auto rgb_background = to_ansi(rgb_background_state, "bg", ColorMode::always);
    require(rgb_background.find("\x1b[48;2;1;2;3m") == 0, "RGB background ANSI encoding failed");
    const auto rgb_helper = colorize("color", rgb(9, 8, 7), std::optional<RGBColor>{rgb(6, 5, 4)},
                                     {Style::bold}, ColorMode::always);
    require(rgb_helper.find("\x1b[38;2;9;8;7;48;2;6;5;4;1m") == 0,
            "RGB colorize helper failed");
    require(parse_hex_color("#FF29A2") == std::optional<RGBColor>{rgb(255, 41, 162)},
            "Six-digit hexadecimal color parsing failed");
    require(!parse_hex_color("#FF29A") && !parse_hex_color("#GG0000") && !parse_hex_color("FF0000"),
            "Invalid hexadecimal colors must be rejected");
    require_throws([] { (void)rgb(256, 0, 0); }, "RGB channels above 255 must be rejected");
    require_throws([] { (void)rgb(0, -1, 0); }, "Negative RGB channels must be rejected");
    console.set_default_style({});
    sink.str({}); sink.clear();
    console.print("[#FF29A2]hex[/] [white on #010203]rgb background[/] [blink]blink[/]");
    require(sink.str().find("\x1b[38;2;255;41;162mhex\x1b[0m") != std::string::npos,
            "Hex markup foreground failed");
    require(sink.str().find("\x1b[37;48;2;1;2;3mrgb background\x1b[0m") != std::string::npos,
            "Hex markup background failed");
    require(sink.str().find("\x1b[5mblink\x1b[0m") != std::string::npos,
            "Blink markup failed");

    // Tree, Columns, Layout and structured logging.
    Tree tree("root");
    tree.add("first");
    auto& branch = tree.add("branch");
    branch.add("leaf");
    require(tree.render() == "root\n├── first\n└── branch\n    └── leaf",
            "Tree rendering failed");
    require(Tree{}.render().empty(), "Empty Tree must render an empty label");
    Tree single_tree("single");
    require(single_tree.render() == "single", "Single-node Tree rendering failed");
    Tree colored_tree("root");
    colored_tree.add("child").add("leaf");
    colored_tree.set_guide_color(rgb(12, 34, 56));
    require(colored_tree.render().find("[#0C2238]└── [/]") != std::string::npos,
            "Tree guide RGB style failed");
    Tree nested_styled_tree("root");
    auto& nested_styled_branch = nested_styled_tree.add("branch");
    nested_styled_branch.set_guide_color(Color::yellow).add("leaf");
    require(nested_styled_tree.render().find("[yellow]└── [/]") != std::string::npos,
            "Tree child guide style must apply to its descendants");
    Tree stable_tree("stable");
    auto& stable_child = stable_tree.add("child");
    for (int i = 0; i < 32; ++i) stable_tree.add("sibling");
    stable_child.add("nested");
    require(stable_tree.render().find("└── nested") != std::string::npos,
            "Tree child references must remain stable when siblings are appended");
    Columns columns(2);
    columns.add("one").add("two").add("three");
    require(columns.render(20) == "one    two    three",
            "Columns rendering failed");
    Columns multiline_columns(2);
    multiline_columns.add("A\nB").add("界").add("C");
    require(multiline_columns.render(20).find("A") == 0 &&
            multiline_columns.render(20).find("\nB") != std::string::npos,
            "Columns must preserve multi-line cells");
    Columns ansi_columns(2);
    ansi_columns.add("\x1b[31mred\x1b[0m").add("x");
    require(ansi_columns.render(12).find("red") != std::string::npos,
            "Columns must retain ANSI styled content");
    Columns unicode_columns(1);
    unicode_columns.add("東京").add("A");
    require(unicode_columns.render(12).find("東京") == 0,
            "Columns must preserve Unicode cell content");
    require_throws([&] { (void)columns.render(0); }, "Zero-width Columns must throw");

    Matrix matrix({{"1", "2"}, {"3", "4"}}, "Values");
    require(matrix.row_count() == 2 && matrix.column_count() == 2 &&
            matrix.render().find("Column 1") != std::string::npos &&
            matrix.render().find("4") != std::string::npos,
            "Matrix table rendering failed");
    sink.str({}); sink.clear();
    console.print(matrix);
    require(sink.str().find("Values") != std::string::npos,
            "Console::print(Matrix) overload failed");
    require(Matrix({}).render().empty(), "Empty Matrix should render empty output");
    require(Matrix({{"only row"}}).row_count() == 1, "Single-row Matrix must be accepted");
    require(Matrix({{"1"}, {"2"}}).column_count() == 1, "Single-column Matrix must be accepted");
    require_throws([] { (void)Matrix({{"1", "2"}, {"3"}}); },
                   "Ragged Matrix input must be rejected");
    Layout layout(20, 2);
    layout.add_row({"Name", "State"}).add_row({"Build", "Ready"});
    require(layout.render() == "Name       State\nBuild      Ready",
            "Layout rendering failed");
    std::ostringstream log_sink;
    Console log_console(log_sink, ConsoleOptions{ColorMode::never, 80, true});
    Logger logger(log_console, "tests");
    logger.set_level(LogLevel::warning);
    logger.info("hidden");
    logger.warning("visible");
    require(log_sink.str().find("visible") != std::string::npos &&
            log_sink.str().find("hidden") == std::string::npos &&
            log_sink.str().find("WARN") != std::string::npos,
            "Logger severity filtering failed");
    const auto forced_colorized = colorize("white", Color::bright_white, Color::red,
                                            {Style::bold, Style::underline}, ColorMode::always);
    require(forced_colorized.find("\x1b[") != std::string::npos &&
            forced_colorized.find("white\x1b[0m") != std::string::npos,
            "Foreground/background colorize helper failed");

    // Table layout and consistency checks.
    Table table("Numbers");
    table.add_column("Name").add_column("Value", Alignment::right)
         .add_row("pi", "3.14159").add_row("integer", "42");
    const auto table_text = table.render();
    require(table_text.find("Numbers") != std::string::npos, "Table title missing");
    require(table_text.find("┏") != std::string::npos && table_text.find("┗") != std::string::npos, "Table frame missing");
    sink.str({}); sink.clear();
    console.print(table);
    require(sink.str().find("Numbers") != std::string::npos, "Console::print(Table) overload failed");
    sink.str({}); sink.clear();
    console.rule("Section");
    require(sink.str().find("Section") != std::string::npos, "Console rule rendering failed");
    sink.str({}); sink.clear();
    console.clear();
    require(sink.str().empty(), "Console clear should not emit control sequences to redirected streams");
    require_throws([&] { console.pause(-0.1); }, "Negative pause duration must throw");
    require_throws([&] { console.pause(1e100); }, "Out-of-range pause duration must throw");
    require_throws([&] { console.pause(std::chrono::duration<double>{std::numeric_limits<double>::infinity()}); },
                   "Infinite chrono pause duration must throw");
    bool table_error = false;
    try { table.add_row("only one cell"); } catch (const std::invalid_argument&) { table_error = true; }
    require(table_error, "Mismatched table row must throw");
    Table unicode_table;
    unicode_table.add_column("Name").add_column("Value")
        .add_row("東京", "界")
        .add_row("[bold cyan]long text wraps[/bold cyan]", "e\u0301 😀");
    unicode_table.set_max_width(24).set_line_style("yellow").show_lines();
    const auto unicode_rendered = unicode_table.render();
    require(unicode_rendered.find("long text") != std::string::npos, "Wrapped Unicode table content missing");
    require(detail::display_width("東京") == 4, "East Asian wide-character width failed");
    require(detail::display_width("[bold]x[/]") == 1, "Matched short closing tag width failed");
    require(detail::display_width("[/]") == 3, "Unmatched short closing tag must remain visible");
    require(detail::display_width("e\u0301") == 1, "Combining-mark width failed");
    require(detail::display_width("👩‍💻") == 2, "Emoji ZWJ sequence width failed");
    require(detail::display_width("🇩🇪") == 2, "Regional-indicator flag width failed");
    require(detail::display_width("©️") == 2, "Emoji variation-selector width failed");
    require(unicode_rendered.find("[yellow]") != std::string::npos, "Table separator line style failed");
    const auto wrapped_plain = detail::wrap_cell("abcdef", 3);
    require(wrapped_plain.size() == 2 && wrapped_plain[0] == "abc" && wrapped_plain[1] == "def",
            "Long-word table cell wrapping failed");
    const auto wrapped_words = detail::wrap_cell("alpha beta gamma", 10);
    require(wrapped_words.size() == 2 && wrapped_words[0] == "alpha beta" && wrapped_words[1] == "gamma",
            "Table word wrapping failed");
    const auto wrapped_styled = detail::wrap_cell("[bold]abcdef[/bold]", 3);
    require(wrapped_styled.size() == 2 && wrapped_styled[0].find("[/bold]") != std::string::npos &&
            wrapped_styled[1].find("[bold]") == 0, "Markup styles must survive table wrapping");

    Panel panel("A panel with content that wraps", "Details");
    panel.set_width(22).set_padding(1).set_border_style("blue");
    const auto panel_rendered = panel.render();
    require(panel_rendered.find("Details") != std::string::npos &&
            panel_rendered.find("┌") != std::string::npos &&
            panel_rendered.find("└") != std::string::npos, "Panel rendering failed");
    const auto empty_panel_lines = detail::split_lines(Panel{}.render());
    require(empty_panel_lines.size() == 3 &&
            detail::display_width(empty_panel_lines[0]) == detail::display_width(empty_panel_lines[1]) &&
            detail::display_width(empty_panel_lines[1]) == detail::display_width(empty_panel_lines[2]),
            "Empty panel borders and body must have equal terminal widths");

    // Progress and Status animate on TTYs, and use predictable snapshots in redirected streams.
    std::ostringstream progress_sink;
    Console progress_console(progress_sink, ConsoleOptions{ColorMode::never, 80, true});
    Progress progress(progress_console, 10, true, 30.0);
    const auto id = progress.add_task("Download", 10.0, 2.0);
    progress.advance(id, 3.0);
    require(progress.tasks().at(id).completed == 5.0, "Progress advance failed");
    require(progress.render().find("50.0%") != std::string::npos, "Progress percentage render failed");
    progress.set_bar_color(Color::magenta);
    require(progress.render().find("[magenta]") != std::string::npos, "Progress bar color customization failed");
    progress.start();
    require(progress.active(), "Progress start failed");
    progress.advance(id, 1.0);
    progress.refresh();
    require(progress_sink.str().find("60.0%") != std::string::npos,
            "Progress refresh must show the latest redirected snapshot");
    require_throws([&] { progress.advance(100); }, "Unknown progress task must throw");
    require_throws([&] { (void)progress.add_task("invalid", std::numeric_limits<double>::infinity()); },
                   "Non-finite progress totals must throw");
    require_throws([&] { progress.update(id, std::numeric_limits<double>::quiet_NaN()); },
                   "Non-finite progress completion must throw");
    const auto empty_task = progress.add_task("No work required", 0.0);
    (void)empty_task;
    const auto indeterminate_task = progress.add_task("Indeterminate");
    (void)indeterminate_task;
    progress.set_bar_width(16);
    progress.set_description_width(18);
    progress.set_description_alignment(ProgressAlignment::right);
    progress.set_time_format("{m}m {s}s");
    progress.set_file_info("download.bin | 1.2 MiB / 2.0 MiB | 240 KiB/s");
    require(progress.render().find("download.bin") != std::string::npos,
            "Progress file information failed");
    progress.set_file_progress(512U * 1024U, 1024U * 1024U);
    require(progress.render().find("/s") != std::string::npos,
            "Progress file transfer speed formatting failed");
    require_throws([&] { progress.set_file_progress(2, 1); },
                   "File progress beyond total bytes must throw");
    progress.set_pulse_color(Color::yellow);
    require(progress.render().find("[bold yellow]") != std::string::npos,
            "Progress pulse color customization failed");
    require(progress.render().find("100.0%") != std::string::npos,
            "Zero-total progress tasks should render as complete");
    progress.stop();
    require(!progress.active(), "Progress stop failed");

    Status status(progress_console, "Working", 30.0);
    status.start();
    require(status.active(), "Status start failed");
    status.update("Almost done");
    status.stop("Done");
    require(!status.active(), "Status stop failed");
    require(progress_sink.str().find("Almost done") != std::string::npos, "Status update missing");
    require(progress_sink.str().find("Done") != std::string::npos, "Status final message missing");
    require_throws([&] { Progress invalid_rate(progress_console, 10, true, 0.0); },
                   "Progress refresh rate must be validated");
    require_throws([&] { Status invalid_status_rate(progress_console, "x", 1001.0); },
                   "Status refresh rate must be validated");

    const auto epoch = std::chrono::system_clock::from_time_t(0);
    require(format_date(epoch).find("1970") != std::string::npos, "Chrono date formatting failed");
    require(format_time(epoch).size() == 8, "Chrono time formatting failed");
    require(format_duration(std::chrono::seconds{3661}) == "1:01:01", "Duration formatting failed");
    require(format_duration(std::chrono::seconds{-61}) == "-1:01", "Negative duration formatting failed");
    require_throws([] { (void)format_duration(std::chrono::duration<long double>{
        std::numeric_limits<long double>::infinity()}); }, "Infinite duration formatting must throw");

    std::cout << "All RichTerm tests passed.\n";
    return 0;
}
