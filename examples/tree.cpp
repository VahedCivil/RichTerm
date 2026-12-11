#include <richterm/richterm.hpp>

int main() {
    richterm::Console console;
    richterm::Tree tree("[bold cyan]RichTerm[/]");
    tree.add("include").add("richterm").add("console.hpp");
    auto& examples = tree.add("examples");
    examples.add("datetime.cpp");
    examples.add("formatting.cpp");
    examples.add("tree.cpp");
    console.print(tree.render());
}
