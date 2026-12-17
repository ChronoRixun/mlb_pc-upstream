# mlb_pc-upstream

Contributions staged for [victorgbd/mlb_pc](https://github.com/victorgbd/mlb_pc).

This fork holds engine changes from our MLB The Show 24 port, each on its own branch so it can be offered
back as a focused pull request. We've reached out to the developer about them. (Victor, I reached out on Reddit chat)

To see what these changes do in practice, see [ChronoRixun/show24-pc](https://github.com/ChronoRixun/show24-pc),
our port based on mlb_pc, with a local Diamond Dynasty server and releases for the show-pc launcher.

All credit for mlb_pc goes to victorgbd and its contributors.

## Topic branches

The original topics start from mlb_pc 0.4.5 (`a8d456f`). The four newer topics start from 0.4.7 (`fd386a7`).
The version column shows where each patch applies. Every branch builds with upstream's own `build.sh`.

| Branch | Upstream version | What it does |
|---|---|---|
| [`fix/rtts-clubhouse-return`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/fix/rtts-clubhouse-return) | 0.4.7 | Avoids a crash after the Draft Combine when the selected player is no longer available, on Show 24 versions 01.00 and 01.21 |
| [`fix/fsr4-startup-guard`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/fix/fsr4-startup-guard) | 0.4.7 | Switches a saved FSR 4 choice to FSR 3.1 once on slower GPUs, and allows for reserved memory on 8 GB cards |
| [`fix/present-mode-fallback`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/fix/present-mode-fallback) | 0.4.7 | Tries relaxed FIFO before standard FIFO when Mailbox is unavailable (common on AMD), and respects an explicit presentation choice |
| [`feature/accumulate-run-settings`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/accumulate-run-settings) | 0.4.7 | Includes the barrier change below and lets other GPUs opt in with `accumulate_runs=1` in `bbport.ini` |
| [`fix/depth-readback-overrun`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/fix/depth-readback-overrun) | 0.4.5 and 0.4.7 | Converts promoted D16 depth planes (D24S8/D32S8 on the host) instead of overrunning the staging buffer, which may explain device losses some GTX cards report at the start of gameplay |
| [`fix/device-lost-reporting`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/fix/device-lost-reporting) | 0.4.5 and 0.4.7 | Every Vulkan wait, submit, acquire and present that sees a lost device prints the crash report once and names the call |
| [`fix/centroid-interpolation`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/fix/centroid-interpolation) | 0.4.5 only | Avoided a lineup crash on GPUs without per-vertex fragment inputs; superseded by upstream 0.4.6's own fix |
| [`feature/vulkan-binding-reuse`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/vulkan-binding-reuse) | 0.4.5 and 0.4.7 | Skips repeated pipeline binds and unchanged push constants / push-descriptor writes on the draw recording thread; toggles `1 << 62`, `1 << 63` |
| [`feature/pipelined-compute-queue`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/pipelined-compute-queue) | 0.4.5 and 0.4.7 | Decodes compute-queue registers and dispatches without draining the draw recorder first; toggle `1 << 56` |
| [`feature/constant-ring-reuse`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/constant-ring-reuse) | 0.4.5 and 0.4.7 | Constant ring 96 MiB (`BB_CONSTANT_RING_MB`) with hash-checked reuse of recent copies, so the batting view no longer runs it dry; toggle `1 << 58` |
| [`feature/accumulate-run-barriers`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/accumulate-run-barriers) | 0.4.5 and 0.4.7 | No barriers between consecutive dispatches of the atomic-add-only compute shader 46487ff8, on NVIDIA by default (`BB_ACCUMULATE_RUNS`); toggle `1 << 31` |
| [`feature/log-buffer`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/log-buffer) | 0.4.5 and 0.4.7 | `BB_LOG_BUFFER=1` block-buffers stdout and stderr, so a slow log redirect no longer holds the frame rate down in timing runs |
| [`build/relative-source-paths`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/build/relative-source-paths) | 0.4.5 and 0.4.7 | Release builds record source paths relative to the repository (`./gpu/...`) instead of the build machine's folders; `BB_PREFIX_MAP=OFF` keeps absolute paths |

Each commit message explains the change and ends with how to test it. The performance branches were measured together on an NVIDIA GPU: batting frames 2 to 6 ms shorter, pitching unchanged. Each has a runtime toggle (`BB_TOGGLE_FILE`) for A/B checks.

Use just one of the two accumulate branches. If both `fix/depth-readback-overrun` and `feature/vulkan-binding-reuse` are taken, call `scheduler.InvalidateGuestBindings()` after `FlushBarriers()` in `TransferPromotedDepth` so the next draw restores its bindings (see the binding-reuse commit message).

## Branches here

| Branch | What it is |
|---|---|
| `main` | A mirror of upstream `main` |
| `contrib-readme` | This README, on top of upstream `main`; nothing else changed |
| the topic branches above | One pull request each |
