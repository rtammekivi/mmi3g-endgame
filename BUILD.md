# Building a card

All you need is Nix and the stock K0257_6 update in the Nix store (`research/SOURCE.md`). Then:

```sh
nix develop
make fw hnav           # the card in out/build-hnav/fw/card: metainfo2.txt, MU9307, MU9308
make fw bnav           # the same for the 3G Basic, in out/build-bnav/fw/card: metainfo2.txt, MU9303, MU9304
```

- `version-hnav.txt` and `version-bnav.txt` set each firmware's `ifs-root` and `efs-system` versions. The car only
  offers a module whose version differs from the installed one, so bump it for every card you flash.
- `make fw hnav ADBLINK_BIN=<file>` packs that adblink instead of the one built from `src/adblink`: a card keeps the
  adblink already proven on the car until the new one ran there from RAM (`DEBUGGING.md`, "adblink from RAM").
- A changed function in a binary that is still partly in asm only takes effect when its object is listed in
  `layout/<binary>.pinned` and the stock function gets a `#: patch FUN_<addr>` line there (`research/WHOLE-BINARY.md`
  section 9).

## CI

`.github/workflows/build.yml` runs `make release` for both units when started by hand (Actions > build > Run workflow, or
`gh workflow run build.yml --ref <branch>`), and attaches the zips to the run as `<release>-<commit>`. The stock updates come from the
[stock release](https://github.com/rtammekivi/mmi3g-endgame/releases/tag/stock) (`tools/stock_release.sh <firmware>
<dir>`, then `FW_PKG=<dir>`), so that release has to stay.
