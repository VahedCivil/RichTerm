# RichTerm 1.0.0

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

## 1.0.0 の変更点
24-bit RGB/Hex カラー、Blink、Tree ガイド線の色設定、矩形 Matrix 表示を追加しました。完全な API とインストール手順は英語版 README を参照してください。
