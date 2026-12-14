# RichTerm 1.0.0

RichTerm 是一个独立的、仅头文件的 C++20 终端输出库，支持彩色控制台、BBCode 标记、格式字符串、表格、面板、树形结构、多列布局、进度条、状态动画和日志记录。

## 构建与测试

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## 快速示例

```cpp
#include <richterm/richterm.hpp>
int main() {
    richterm::Console console;
    console.print("Hello [bold cyan]RichTerm[/]!");
    console.print("number={:,}, ratio={:.1%}", 123456789, 0.875);
}
```

要求 C++20 和 CMake 3.20 或更高版本。无需第三方运行时依赖。完整 API 和格式说明请参阅主 README 与 `docs/`。

## 1.0.0 更新
新增 24 位 RGB/Hex 颜色、Blink、Tree 连接线颜色设置以及矩形 Matrix 显示。完整 API 和安装说明请参阅英文 README。
