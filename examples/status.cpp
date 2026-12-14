#include <richterm/richterm.hpp>

#include <chrono>
#include <thread>

int main() {
    richterm::Console console;
    richterm::Status status(console, "Preparing report", 5.0);
    status.start();
    std::this_thread::sleep_for(std::chrono::milliseconds{700});
    status.update("Writing output and validating data");
    std::this_thread::sleep_for(std::chrono::milliseconds{700});
    status.update("Finishing up");
    std::this_thread::sleep_for(std::chrono::milliseconds{500});
    status.stop("Report finished");
}
