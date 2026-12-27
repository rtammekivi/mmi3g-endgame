# srv-hddmgr

One component for both firmwares: `src/srv-hddmgr/build.sh` links the High's through `layout/srv-hddmgr.link`, and
hands `bnav` to `src/srv-hddmgr/bnav/build.sh`, a direct C link. Same compiler and flags; `bnav/confparser.c` is the only
unit without `-fno-unit-at-a-time`. The Basic links with `--gc-sections`, so the strings of the removed functions
(`hddMgrLock`, `hddMgrEndProcess`) stay in `.rodata`.
