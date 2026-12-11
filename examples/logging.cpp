#include <richterm/richterm.hpp>

int main() {
    richterm::Console console;
    richterm::Logger logger(console, "build");
    logger.set_level(richterm::LogLevel::debug);
    logger.debug("Configuring compiler");
    logger.info("Build started");
    logger.warning("Optional documentation tool was not found");
    logger.error("Example error entry");
}
