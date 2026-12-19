# Building a card

All you need is Nix and the stock K0257_6 update in the Nix store (`research/SOURCE.md`). Then:

```sh
nix develop
make fw                # the card in out/build/fw/card: metainfo2.txt, MU9307, MU9308
```

- `version.txt` sets the `ifs-root` and `efs-system` versions. The car only offers a module whose version differs
  from the installed one, so bump it for every card you flash.
- adblink logs in with the unit's own key (`/HBpersistence/adbkey`, made on the unit at its first start); the
  card carries no key, and each phone asks "Allow USB debugging?" once per unit.
- `make fw ADBLINK_BIN=<file>` packs that adblink instead of the one built from `src/adblink`: a card keeps the
  adblink already proven on the car until the new one ran there from RAM (`DEBUGGING.md`, "adblink from RAM").
- A changed function in a binary that is still partly in asm only takes effect when its object is listed in
  `layout/<binary>.pinned` and the stock function gets a `#: patch FUN_<addr>` line there (`research/WHOLE-BINARY.md`
  section 9).
