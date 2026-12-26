# srv-hddmgr

One component for both firmwares: `src/srv-hddmgr/build.sh` links the High's through `layout/srv-hddmgr.link`, and
hands `bnav` to `src/srv-hddmgr/bnav/build.sh`, a direct C link. Same compiler and flags; `bnav/confparser.c` is the only
unit without `-fno-unit-at-a-time`. The Basic links with `--gc-sections`, so the strings of the removed functions
(`hddMgrLock`, `hddMgrEndProcess`) stay in `.rodata`.

## Parked (Basic)

- `hddMgrAttach` (08042144, 604 bytes; body from `layout/srv-hddmgr.park`): same size, 12 halfwords differ, all
  scheduling before the first `resmgr_attach`. The firmware stores `attr.attached` right after the `attr.path`
  address, and loads the `attr.f164` index and stores it last, just before `mgr->dpp` goes into r4; the C does the
  `f164` index first and `attached` later. Ruled out: every order of the four stores, `mgr->` against `hddMgr.` per
  access, a local `attr` pointer, `strcpy`/`memset`/chained stores, `-fno-gcse`, `-fno-peephole2`, `-fno-regmove`,
  `-fno-cse-skip-blocks`. The `f164` store as a comma expression in the path argument with `attached` before
  `path` gets to 7.
