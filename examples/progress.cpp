#include <richterm/richterm.hpp>

#include <chrono>
#include <thread>

int main() {
    richterm::Console console;
    richterm::Progress progress(console, 28, true, 15.0);
    progress.set_bar_color(richterm::Color::bright_green);
    progress.set_description_width(16);
    progress.set_description_alignment(richterm::ProgressAlignment::right);
    progress.set_time_format("{m}:{s}");
    const auto download = progress.add_task("Download", 100.0);
    const auto inspect = progress.add_task("Inspect files", std::nullopt);
    progress.start();
    for (int value = 0; value <= 100; value += 5) {
        progress.update(download, static_cast<double>(value));
        if (value % 10 == 0) progress.advance(inspect, 2.0);
        std::this_thread::sleep_for(std::chrono::milliseconds{35});
    }
    progress.set_file_progress(768U * 1024U, 1024U * 1024U);
    progress.stop();
}
