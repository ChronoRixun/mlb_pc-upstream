# mlb_pc-upstream

Engine changes for [victorgbd/mlb_pc](https://github.com/victorgbd/mlb_pc).
All credit for the original project goes to victorgbd and its contributors.

## Topic branches

The original topics start at 0.4.5 (`a8d456f`). The four newer topics start at
0.4.7 (`fd386a7`). The version column shows where each patch applies.

| Branch | Upstream version | What it does |
|---|---|---|
| `fix/rtts-clubhouse-return` | 0.4.7 | Avoids a crash after the Draft Combine when the selected player is no longer available on Show 24 versions 01.00 and 01.21. |
| `fix/fsr4-startup-guard` | 0.4.7 | Switches a saved FSR 4 choice to FSR 3.1 once on slower GPUs and allows for reserved memory on 8 GB cards. |
| `fix/present-mode-fallback` | 0.4.7 | Tries relaxed FIFO before standard FIFO when Mailbox is unavailable and respects an explicit presentation choice. |
| `feature/accumulate-run-settings` | 0.4.7 | Includes the barrier change below and lets other GPUs opt in with `accumulate_runs=1` in `bbport.ini`. |
| `fix/depth-readback-overrun` | 0.4.5 and 0.4.7 | Converts promoted depth data back to D16 so it fits in the readback buffer. |
| `fix/device-lost-reporting` | 0.4.5 and 0.4.7 | Reports a lost graphics device once and identifies the call that detected it. |
| `fix/centroid-interpolation` | 0.4.5 only | Avoids a lineup crash on GPUs without per-vertex inputs, superseded by upstream 0.4.6. |
| `feature/vulkan-binding-reuse` | 0.4.5 and 0.4.7 | Skips repeated pipeline binds and unchanged constants and descriptors. |
| `feature/pipelined-compute-queue` | 0.4.5 and 0.4.7 | Decodes compute work without waiting for the draw recorder to finish. |
| `feature/constant-ring-reuse` | 0.4.5 and 0.4.7 | Reuses recent constant data to keep the batting view from exhausting the buffer. |
| `feature/accumulate-run-barriers` | 0.4.5 and 0.4.7 | Skips unnecessary barriers between consecutive atomic additions on NVIDIA GPUs. |
| `feature/log-buffer` | 0.4.5 and 0.4.7 | Buffers redirected output with `BB_LOG_BUFFER=1` to reduce stalls from slow log writes. |
| `build/relative-source-paths` | 0.4.5 and 0.4.7 | Records relative source paths so release builds omit the build machine's folder names. |

Use just one of the two accumulate branches. When combining the depth readback
and binding reuse changes, call `scheduler.InvalidateGuestBindings()` after
`FlushBarriers()` in `TransferPromotedDepth` so the next draw restores its bindings.
