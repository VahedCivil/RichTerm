# RichTerm 0.5.0

RichTerm は、色付きターミナル出力のための独立したヘッダーオンリー C++20 ライブラリです。Console、BBCode マークアップ、書式文字列、テーブル、パネル、ツリー、複数列、レイアウト、Progress、Status、Logging を提供します。

## ビルドとテスト

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## クイックスタート

```cpp
#include <richterm/richterm.hpp>
int main() {
    richterm::Console console;
    console.print("Hello [bold cyan]RichTerm[/]!");
    console.print("number={:,}, ratio={:.1%}", 123456789, 0.875);
}
```

C++20 と CMake 3.20 以降が必要です。サードパーティの実行時依存はありません。詳細な API と書式仕様はメイン README および `docs/` を参照してください。
