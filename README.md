# mlb_pc-upstream

Contributions staged for [victorgbd/mlb_pc](https://github.com/victorgbd/mlb_pc).

This fork holds engine changes from our MLB The Show 24 port, each on its own branch so it can be offered
back as a focused pull request. We've reached out to the developer about them. (Victor, I reached out on Reddit chat)

To see what these changes do in practice, see [ChronoRixun/show24-pc](https://github.com/ChronoRixun/show24-pc),
our port based on mlb_pc, with a local Diamond Dynasty server and releases for the show-pc launcher.

All credit for mlb_pc goes to victorgbd and its contributors.

## Topic branches

Each branch starts from upstream `main` (mlb_pc 0.4.5, `a8d456f`) and builds with upstream's own
`build.sh`.

| Branch | What it does |
|---|---|
| [`fix/depth-readback-overrun`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/fix/depth-readback-overrun) | Promoted D16 depth planes (D24S8/D32S8 on the host) are converted instead of overrunning the staging buffer, which may explain device losses some GTX cards report at the start of gameplay |
| [`fix/device-lost-reporting`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/fix/device-lost-reporting) | Every Vulkan wait, submit, acquire and present that sees a lost device prints the crash report (some asserted before) and names the call; one report from one thread |
| [`fix/centroid-interpolation`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/fix/centroid-interpolation) | GPUs without per-vertex fragment inputs (GTX 10-series and older) no longer assert at the lineup introduction: hand-written centroid interpolation becomes a hardware centroid read; with a unit test |
| [`feature/vulkan-binding-reuse`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/vulkan-binding-reuse) | Repeated pipeline binds and unchanged push constants / push-descriptor writes are skipped on the draw recording thread; toggles `1 << 62`, `1 << 63` |
| [`feature/pipelined-compute-queue`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/pipelined-compute-queue) | Compute-queue registers and dispatches are decoded without draining the draw recorder first; toggle `1 << 56` |
| [`feature/constant-ring-reuse`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/constant-ring-reuse) | Constant ring 96 MiB (`BB_CONSTANT_RING_MB`) with hash-checked reuse of recent copies, so the batting view no longer runs it dry; toggle `1 << 58` |
| [`feature/accumulate-run-barriers`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/accumulate-run-barriers) | No barriers between consecutive dispatches of the atomic-add-only compute shader 46487ff8, on NVIDIA by default (`BB_ACCUMULATE_RUNS`); toggle `1 << 31` |
| [`feature/log-buffer`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/log-buffer) | `BB_LOG_BUFFER=1` block-buffers stdout and stderr, so a slow log redirect no longer holds the frame rate down in timing runs |
| [`build/relative-source-paths`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/build/relative-source-paths) | Release builds record source paths relative to the repository (`./gpu/...`) instead of the build machine's folders; `BB_PREFIX_MAP=OFF` keeps absolute paths |

Each commit message explains the change and ends with how to test it. The performance branches were measured together on an NVIDIA GPU: batting frames 2 to 6 ms shorter, pitching unchanged. Each has a runtime toggle (`BB_TOGGLE_FILE`) for A/B checks. All branches merge cleanly together; if both `fix/depth-readback-overrun` and `feature/vulkan-binding-reuse` are taken, `TransferPromotedDepth` needs one `scheduler.InvalidateGuestBindings()` call (see the binding-reuse commit message).

## Branches here

| Branch | What it is |
|---|---|
| `main` | An exact mirror of upstream `main` |
| `contrib-readme` | This README, on top of upstream `main`; nothing else changed |
| the topic branches above | One pull request each |
