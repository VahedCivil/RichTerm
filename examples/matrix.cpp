#include <richterm/richterm.hpp>

int main() {
    richterm::Console console;
    richterm::Matrix matrix({
        {"Name", "CPU", "Memory"},
        {"Compiler", "42%", "1.2 GiB"},
        {"Tests", "18%", "320 MiB"}
    }, "System snapshot");
    console.print(matrix);
}
