# vdev-logvolmgr

Harman's logical volume manager (`usr/bin/vdev-logvolmgr`): serves `/dev/lvm` and `/mnt/lvm`, installs, checks and
mounts the navigation database packages. `make vdev-logvolmgr` links firmware asm with the C objects of
`layout/vdev-logvolmgr.cobjects`.

## Build facts

- Link: ld 2.16.1, `hashorder split`; libgcc's objects sit between `libsocket.so.2` and `libc.so.2` (`@SOCKET`,
  `@LIBC`), QNX's static slog behind `libc.so.2`.
- Harman's C is GCC 3.4.4 `-O3 -fno-regmove -fomit-frame-pointer` (`lvmflags` in `src/vdev-logvolmgr/build.sh`). Without
  `-fno-regmove`, functions of any size keep a wrong copy or two (`mov r9,r3; add #21,r3` against `add #21,r9`).
- `layout/vdev-logvolmgr.cobjects` holds `split` lines: one source per original file, one object per function, so
  `-O3` inlines static helpers as the original did. A function gets its address from its `__asm__("FUN_<address>")`
  declaration; one without an address is compiled but dropped.
- Every function starts on 32 bytes; `layout/vdev-logvolmgr.bodies` has the real starts (Ghidra had put many behind
  their first pool load).
- `LVM_TRACE(level, line, ...)` is the original's debug macro with its source line; `__FUNCTION__` gives the names.
  `lvm_loglevel` is an enum: its load moves over `int` stores, which an `unsigned` would not.
- `LVM_BADPTR` compares with `NULL` and `-1`.
- Files link in alphabetical order of their source names (`io_close`, `io_dir`, `io_hello`, `io_lseek`, ...), so a new
  function's neighbours tell which file it belongs to.
- `-O3` turns on `-frename-registers`: a function that differs only in scratch registers has its if/else arms in the
  other order in the source.

## Parked

- `io_open` (`0x080443c0`), 37 of 224 halfwords: the code matches, the registers from the `st` copies on differ
  (`st.st_mode` in `r0` against `r13`) and in the last trace block. Needed: `msg->connect.path` without a local, `ret =
  ENOENT` as initialiser, `attr->obj = obj` before the null test, `if (attr != NULL) {...} else { io_dir_close_file(obj); ret
  = ENOMEM; }`, and `if (attr != NULL && ret == EOK)` inside the first arm (a plain `ret == EOK` gets threaded). Ruled
  out: every order of the six copies, the null arm first, `ret == EOK && attr != NULL`, `obj == NULL` first.
- `res_comm_check_input` (`0x0804cf60`), 71 of 224 halfwords, all register choice (`c` in `r11` against `r12`) plus the
  `return 0` of the inner exit. Needed: the `sem_wait` loop and the read loop inside an outer loop whose condition can
  never hold (`do { while (sem_wait...) ; do {...} while (c >= 0); } while (c >= 0)`), which hoists both buffer
  addresses to the entry. Ruled out: no outer loop, `do {} while (0)`, a local pointer to the input buffer.
- `res_filedef_check_integrity` (`0x08052120`): the frame matches, the registers do not: the firmware keeps `ret` on the
  stack and the two check flags in `r13`/`r14`, ours has `ret` in `r14` and one flag on the stack; everything else that
  differs follows from it. An `asm` that keeps `ret` live over the check area loops gives the firmware's allocation, so
  the original reads `ret` there in a way that leaves no code. Needed: a chain of `if (ret == 0)` blocks (`dir != NULL
  && ret == 0` first, `(checks & 0x40) && ret == 0` last), both flags `= 0` at the top, set by the two strings and cleared
  with `if (!(checks & 2))`, `percent = done; if (total / 100 != 0) percent = done / (total / 100)`, the limit read three
  times, `areas[i][k++] = strtol(...)` with `j += 2`. Ruled out: ten loop forms, 48 ways to set and mask the flags.
- `res_filedef_if_ctl` (`0x080531e0`): about 190 of 1410 instructions, nearly all block layout; registers and frame match.
  Needed: `return X` in every case and `return -1` behind the switch, `owner->ctl` in the write enable/disable arm with a
  `break` for no owner, `ret = trylock; if (ret != 0) {...} if (ret == 0) locks++`, `if (ok) return 0; return -8` after the
  chunk check. Left: the exits of the thorough check, the position of the digest and `0x8055` arms, the polarity of
  `0x8055`, `0x4395`, `0x8058` and `0x1010`. Ruled out: about 10000 mixes of case order, arm order and `break` exits.
- `res_filedb_if_ctl` (`0x0804f4c0`): frame 4 bytes too large (3212 against 3208), about 70 of 243 blocks differ. The
  firmware keeps `from` of the `WRITE_ENABLE` arm in `r14` and `to` on the stack, ours the reverse; its package helper keeps
  the signature target in `r8`, ours spills it. Needed: four inlined static helpers (unload by name, unload, integrate
  foreign package, integrate foreign filedef), `ret = 0` before the buffers, `to`/`from`/`dir` local to the arm. Ruled
  out: order of the declarations, assignments inside the tests, order and form of the type `switch`, about 5000 case orders.
- `res_get_objects_by_specification` (08056180), `res_find_resource_by_name` (08056540): the inlined `res_get_name`
  puts its valid-name arm before the loop's main path in the firmware, after it in the draft (195 halfwords in the
  second). Ruled out: `continue` against nested tests for the empty slot and the lock, five shapes of the name compare.
- `res_recalculate_dependencies` (08056f80): same instructions, but the two `RES_CTL_..._RECALC` arms sit after the
  second loop in the firmware and inline in the draft. Ruled out: `switch`, `continue` and inverted type tests, three
  loop headers, inline-function iterators.
- `res_cb_on_recalc_dependencies` (08047e40): 7 halfwords, the control pointer's register (r8/r9) swapped between the
  two exits. Ruled out: nesting and duplicating the two exits.
- `res_if_replicate_acios_db` (08059400): 137 halfwords, `&lvm_loglevel` and the constant 5 trade r13/r14 and the
  address is loaded again after `rename`. Ruled out: both arm orders, the null tests and error codes in other places.
- `res_delete_file_definition_by_name` (0805a360): 24 halfwords, all registers and the order of the arguments in the
  storage device lookup. Ruled out: both arm orders, `goto` exits, where `dev` is declared, a separate result.
- `tool_auth_dvd` (0805f1e0): 242 halfwords; `opened` lives on the stack in the firmware, in `r14` in the draft. Needed:
  `if (id != NULL) return -1`, a `do {} while (0)` body, separate `case 0` and `case -1`/`-2` arms.
- `tool_cam_scsi_command` (0805f620): 2 halfwords, the load order of the stack parameters (`sense_len` before `size` and
  `data`). Ruled out: declaration orders, parameter types.
- `tool_scramble_file` (0805fe20): 42 halfwords at the exact size, scratch registers from the `error = 1` of the reading
  trace on; the firmware stores it as `@(r0,r15)`, ours as `@(48,rN)` because the value takes `r0`. One more reload between
  the `write` error and that store fixes all but the store itself (`error |= 1`). Needed: `init == 0` and `to != NULL` nested
  with `return -1` last, both `lseek` on the written file, `from_fd > -1` but `to_fd >= 0`, both `close` arms first. Ruled
  out: arm orders, loop forms, declaration orders, a separate read count, other forms of the store and of the tests.
- `tool_calc_md5` (08061580): 94 halfwords, only the seek error arm: the firmware returns `ret` from its register, ours the
  constant -18. Needed: `buf` and a copy of `size` as initialisers, `count = -1` after the seek, `count > -1`, a loop on
  `count != 0 && (size != 0 && ret == 0)`. A jump to the final `return` fixes the arm but moves two other blocks.
- `tool_forced_delete_directory` (08060420): 26 halfwords, the argument order of the last trace.
- `tool_fsys_dismount` (08060e40): 60 halfwords; the firmware ends in `neg r1,r8; add #0,r8` for `-(x != 0)`. Ruled out:
  `?:`, `if`/`else`, early returns, `-!!x`.
- `tools_copy_status_thread` (08062220): 7 halfwords; `p_env->done` is loaded into `r8` in the firmware, `r7` in the
  draft. Ruled out: `volatile`, loop forms, sharing the variable with other results.
- `tool_get_checkpoint_name_path` (08062540): 25 halfwords, `r11`/`r13` swapped between `lvm_join_path` and `free`.
  Ruled out: early returns, separate locals for the directory and the length.
- `main` (08064200): 157 halfwords, all registers and the entry of the third inlined label lookup loop. Needed: the
  lookup's `end` after its `strlen`, a separate index for the `W` option. The switch in flag order matches.
- `res_filedef_alloc_filename` (08051840): 11 halfwords, scratch registers only. Needed: a separate `free` on each failure
  path. Ruled out: nesting orders, `path` or `NULL` as the result.
- `res_filedef_if_dismount` (08054a00): 36 halfwords; renamed registers only (`r0` for the `tool_dbc_terminate` address,
  `r6`/`r7`/`r9` in the second event). Ruled out: `memset` or initialiser for the events, field order, early return,
  `ret`, a `volatile` pid.
- `res_if_show_resources` (08058440): 134 halfwords; the firmware recomputes the address of `line` in the loop and keeps
  `&res_recalc_blocked` in `r14`, ours keeps `line` there. Needed: `char line[0x201] = { 0 }` in the block, `flags = NULL`, `if
  (RES_BADOBJ(flags)) flags = NULL;`. Ruled out: loop forms, inline helpers, `memset`, condition orders.
- `res_storagedev_if_ctl` (0805c780): 3264 bytes, drafted to about 0.91 similarity, registers and block order differ.
- `loader_filedef_read` (08045400): 566 halfwords at the exact size; stack slots, block order and the calls match, the scratch
  registers and the loop after `res_config_expand_newlines` differ. The firmware keeps a dead loop there that counts up to
  `len` and tests its entry against a second zero register. Needed: `fopen` in both arms of the global flag test,
  `struct stat` inside the `fd != -1` block, the `case 12` arrays declared without braces, no NULL test in the item
  lookup. Ruled out for the loop: empty body, sum, xor and count accumulators, an inline counting helper, a test of the sum.
- `loader_pkgdesc_read` (08046280): 43 halfwords at the exact size, all of them scratch registers from the CRC item (`case
  15`) on. The firmware's rename pass has given out `r1` once more between the end of `case 14` and `case 15`; no code
  shows where. Needed: set items in the order 11, 12, 13, 4, the file definition item directly before the CRC list item (`case
  14`), two copy items between that and `case 15`, `filedefs[nfiledefs++]` in the call, an unused first `malloc`. Ruled
  out: all other case orders (1100 samples), pointer and length locals in the copy items, the forms of `found`, statement
  orders and temporaries in `case 15`, a skip flag or a second cleanup in place of the `goto`.
- `res_storagedev_if_mount` (0805d440): 107 halfwords at the exact size, spill slots and registers only. Needed: the hex dump
  as an inline function with `p < data + size`, the retry loop as `while (ret != 0 && tries--)` with `ret = 0` in the other
  arm, `tries--` before `while (tries > 0 && ret != 0)`, `putchar` as a call, the result in the last event's `f00`,
  `tool_fsys_check(device, 3)`. 28 unused locals fix the slots (99 left), so the original has more pseudos before the loop;
  the address of the `anon_filedb` arguments then still gets a register, the firmware recomputes it for each store. Ruled
  out: scope, order, initialiser, literal and `volatile` forms of the arguments, eleven forms of the hex dump.
- `tool_do_qkcp` (080627e0, `tool_copy` in `tool.h`): 3488 of 3552 bytes, 0.80 similarity; prologue, frame, all calls and
  line numbers match. The firmware puts the final error trace in line after the `-18` result, ours after the `-25` one.
  Needed: `env = { 0 }` and the buffers declared after the flags trace, `status` and `shared` set after the `memset`, both
  arms of the `-25` and `-18` results assigned, `tool_has_checkpoint` inlined (same file as `tool_shmem.c`). Ruled out: eight
  forms of the final test, eight of the shared memory creation, twelve of the trailing `*` strip.
