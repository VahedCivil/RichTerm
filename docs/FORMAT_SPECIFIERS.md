# RichTerm format specifiers

Grammar:

```text
[[fill]align][sign][#][0][width][grouping][.precision][type]
```

| Token | Meaning | Example |
|---|---|---|
| `<` | Left alignment | `{:<10}` |
| `>` | Right alignment | `{:>10}` |
| `^` | Center alignment | `{:^10}` |
| `=` | Pad after sign/base prefix | `{:=+08d}` |
| `fill` | Single fill character before alignment | `{:*>8}` |
| `+` | Always show numeric sign | `{:+d}` |
| space | Leading space for non-negative numbers | `{: d}` |
| `#` | Alternate representation/prefix | `{:#x}` |
| `0` | Sign-aware zero padding | `{:08d}` |
| `,` / `_` | Decimal digit grouping | `{:,}` / `{:_}` |
| `.N` | Precision | `{:.4f}` |

Integer types: `d`, `x`, `X`, `o`, `b`, `B`, `c`.

Floating-point types: `f`, `F`, `e`, `E`, `g`, `G`, `a`, `A`, `%`.

String type: `s`.

Examples:

```cpp
richterm::format("{:d} {:#x} {:#b}", 31, 31, 31);      // 31 0x1f 0b11111
richterm::format("{:+08d}", 42);                       // +0000042
richterm::format("{:,}", 123456789);                   // 123,456,789
richterm::format("{:_}", 123456789);                   // 123_456_789
richterm::format("{:.6f}", 3.141592653589793);          // 3.141593
richterm::format("{:.2%}", 0.875);                      // 87.50%
richterm::format("|{:^8s}|", "C++");                   // |  C++   |
```

`{{` and `}}` produce literal braces. String precision counts bytes. Width calculations for formatting count bytes as well; terminal display width for multibyte glyphs is not fully implemented.


## Limits and behavior

- Replacement fields are automatic (`{}` or `{:spec}`) and consume arguments left-to-right. Positional and named fields are not supported.
- Width is limited to 1,000,000 and precision to 100,000; larger values throw `format_error`.
- String precision and width are measured in bytes, not Unicode grapheme clusters or terminal display cells.
- Integer precision is not supported. Floating-point default precision is 6.
- `#` enables alternate integer prefixes and `showpoint` for floating-point values.
- `{{` and `}}` produce literal braces. Invalid braces, incompatible types, missing arguments and extra arguments throw `richterm::format_error`.
- This is a supported subset, not full Python `str.format`, `std::format`, or `{fmt}` compatibility.


Character presentation `c` accepts only values in the byte range `[0, 255]`. String precision is byte-based and can split a multi-byte UTF-8 sequence; it is not Unicode code-point or grapheme-aware.

- Sign flags are numeric-only. Alternate form is rejected for decimal integers, and integer grouping is supported only for decimal integers. String and character presentation reject numeric-only flags.
