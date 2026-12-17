# vpipe WPF UI (milestone 6)

A thin .NET WPF shell over `vpipe.dll`. All video work stays in the C++ core.

Plan:
- P/Invoke bindings for `core/include/vpipe/vpipe.h` (`[DllImport("vpipe.dll")]`).
- Live preview of one stream: poll `vpipe_get_frame` at ~15 FPS into a `WriteableBitmap`
  (`Lock()` -> copy into `BackBuffer` -> `AddDirtyRect` -> `Unlock()`).
- Stats panel from `vpipe_get_stats` (FPS, p50 / p95 latency, dropped frames).
- Any callback from native worker threads is marshalled to the UI thread with `Dispatcher`,
  and the delegate is kept alive in a field so the GC cannot collect it.
