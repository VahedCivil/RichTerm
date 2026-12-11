#include <richterm/richterm.hpp>

#include <chrono>
#include <thread>

int main() {
    richterm::Console console;
    richterm::Status status(console, "Preparing report");
    status.start();
    std::this_thread::sleep_for(std::chrono::milliseconds{450});
    status.update("Writing output and validating data");
    std::this_thread::sleep_for(std::chrono::milliseconds{450});
    status.stop("[green]✓[/] Report finished");
}
