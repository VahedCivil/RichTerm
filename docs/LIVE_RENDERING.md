# Live rendering in RichTerm 1.0.0

RichTerm provides focused live terminal updates through `Progress` and `Status`. They are deliberately smaller than Python Rich's full-screen `Live` and `Layout` systems.

## Terminal detection and redirected output

Live cursor updates are enabled only when the configured output stream is detected as an interactive terminal. When output is redirected to a file, pipe, or CI log, RichTerm avoids cursor-control sequences and background refresh threads. Progress writes stable snapshots at start/stop and on explicit `refresh()` calls; Status writes ordinary messages.

## Progress

```cpp
richterm::Progress progress(console, 28); // default refresh: 6 frames/second
auto task = progress.add_task("Compile", 100.0);
progress.start();
for (int value = 0; value <= 100; value += 5) {
    progress.update(task, static_cast<double>(value));
    // perform a unit of work
}
progress.stop();
```

The default refresh rate is 6 FPS. Pass a custom positive finite rate in `(0, 1000]` when constructing `Progress`. `auto_refresh=false` disables the worker thread; call `refresh()` to write snapshots. Updates to tasks are synchronized and `tasks()` returns a copy.

## Status

```cpp
richterm::Status status(console, "Preparing report"); // default refresh: 5 FPS
status.start();
status.update("Writing output");
status.stop("Report finished");
```

The default spinner rate is 5 FPS to make frames easier to perceive. A custom positive finite rate in `(0, 1000]` can be supplied. `Status` owns its worker thread and joins it in `stop()` and destruction. Keep the `Console` and its output stream alive until the Status object has stopped or been destroyed.

## Cursor behavior

`Progress` multi-line frames are written into a fixed-height region. After each frame, the cursor is returned to the first row of that region; subsequent frames overwrite the same rows and clear stale rows when the frame becomes shorter. When `Progress::stop()` completes, the final frame remains visible and the cursor moves to the line immediately below it. This behavior relies on ANSI cursor movement and should be checked in the target terminal emulator.

`Status` is a single-line renderer and updates in place using carriage return. Live lines are clipped to one cell less than the configured/current terminal width to avoid terminal auto-wrap; clipping preserves UTF-8 display clusters and ANSI SGR resets. This clipping applies only to live output, not ordinary `Console::print`. Console serializes individual writes, but Progress and Status do not share a live-region manager. **Do not run both live renderers concurrently on the same terminal.** Logger output is also not coordinated with an active live frame. This coordination was intentionally excluded from 1.0.0 to avoid a broad and high-risk renderer rewrite.

## Live output limitations

- This is line-oriented live rendering, not a full-screen terminal application.
- Terminal capability detection depends on the stream and platform; an IDE output pane may not be a TTY.
- A terminal emulator and font with Unicode support are required for spinner and box-drawing glyphs.
- Do not destroy a `Console` or its stream while a live renderer still references it.
