# mlb_pc-upstream

Contributions staged for [victorgbd/mlb_pc](https://github.com/victorgbd/mlb_pc).

This fork holds engine changes from our MLB The Show 24 port, each on its own branch so it can be offered
back as a focused pull request. We've reached out to the developer about them.

To see what these changes do in practice, see [ChronoRixun/show24-pc](https://github.com/ChronoRixun/show24-pc),
our port based on mlb_pc, with a local Diamond Dynasty server and releases for the show-pc launcher.

All credit for mlb_pc goes to victorgbd and its contributors.

## Topic branches

Each branch starts from upstream `main` (mlb_pc 0.4.5, `a8d456f`) and builds with upstream's own
`build.sh`.

| Branch | What it does |
|---|---|
| [`build/relative-source-paths`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/build/relative-source-paths) | Release builds record source paths relative to the repository (`./gpu/...`) instead of the build machine's folders; `BB_PREFIX_MAP=OFF` keeps absolute paths |
| [`feature/log-buffer`](https://github.com/ChronoRixun/mlb_pc-upstream/tree/feature/log-buffer) | `BB_LOG_BUFFER=1` block-buffers stdout and stderr, so a slow log redirect no longer holds the frame rate down in timing runs |

More are being prepared and will be added here once they are tested: a GPU fix for a depth readback that may explain device losses some GTX cards report at the start of gameplay, and optional support for answering the game's online services from a server on the same PC.

## Branches here

| Branch | What it is |
|---|---|
| `main` | An exact mirror of upstream `main` |
| `contrib-readme` | This README, on top of upstream `main`; nothing else changed |
| the topic branches above | One pull request each |
