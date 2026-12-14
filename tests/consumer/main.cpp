#include <RichTerm.hpp>

#include <iostream>

int main() {
    richterm::Console console(std::cout, {richterm::ColorMode::never, 80, true});
    console.print("RichTerm consumer {}", RICHTERM_VERSION);
    return RICHTERM_VERSION_MAJOR == 1 && RICHTERM_VERSION_MINOR == 0 && RICHTERM_VERSION_PATCH == 0
        ? 0 : 1;
}
