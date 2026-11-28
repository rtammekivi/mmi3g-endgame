# PSSBSSProcess

Build facts and open functions of the PSSBSSProcess whole link (`PLAN.md`). The procedure and the general source
shapes are in `WHOLE-BINARY.md`.

## Build

`make PSSBSSProcess` links the firmware file (ifs-root executable, 3.8 MB) byte for byte from real objects plus the
asm generated from the firmware file for the code not yet in C.

| Part | Source | Built with |
|---|---|---|
| SQLite 3.3.7 (two runs of objects: `legacy`..`where`, `analyze`..`date`) | GitHub tag `version-3.3.7`, generated files rebuilt; `opcodes.[ch]` from the 3.3.7 source zip (no awk reproduces their numbering) | GCC 3.4.4 **i686-hosted** `-Os -fno-gcse -ffunction-sections -fdata-sections -fdelayed-branch -DSQLITE_DISABLE_LFS -DTEMP_STORE=3`, QNX 6.3.2 headers, gas `--isa=sh4 --no-pad-data-sections` |
| Harman/Temic code in C | `layout/PSSBSSProcess.cobjects`, one C file per function with its `cflags:` comment | GCC 3.4.4 `-Os -fno-gcse` (`-gcc=3.4`) |
| io-char | `src/PSSBSSProcess/io-char/` | QNX's GCC 2.95.3 `-O -fno-delayed-branch` (`-gcc=2.95`) |
| QNX libpm/libps after io-char | `src/PSSBSSProcess/libpm/` | qnx-nto GCC 2.95.3 `-O -fno-function-cse`, delay slots on (`-gcc=nto2.95`) |
| libc's `_salloc.c` and `slog.c` (unit4, after `-lc`) | `src/PSSBSSProcess/libc/` (openQNX 6.4.0 source, unifdef'd for the threaded non-`__NEUTRINO__` build) | GCC 2.95.3 `-O2 -fno-delayed-branch -msmallpools` (`-gcc=2.95`); `-msmallpools` drops the label alignment after barriers |
| libgcc's `__set_fpscr` and `__fpscr_values` | `src/PSSBSSProcess/libgcc/set_fpscr.s`: `qnx/libgcc/lib1funcs-3.4.s` with `L_set_fpscr` (a `.s` in cobjects is assembled with its `asflags:` comment) | gas `--isa=sh3e` |
| `__ashldi3`/`__ashrdi3` (neither SDK `libgcc.a`) | `src/PSSBSSProcess/libgcc/ashldi3.c` (`libgcc2.c`) | GCC 3.4.4 `-O2 -fno-delayed-branch` |
| code not yet in C, remaining QNX static code and libgcc pieces | `tools/fwasm.sh` asm from the firmware file, assembled into an image, `tools/linkasm.py` units from it (`layout/PSSBSSProcess.link`) | gas `--no-pad-sections` |
| runtime | `crt1`, `crti crtbegin crtend crtn` with `SHARED=1` | ld 2.16.1 `-z now --gc-sections` |
| libraries | the firmware's own `.so` files with section headers put back (`tools/soshdr.py --sizes-from`) | |
| ifs-root form | `QNX_usage` from `src/PSSBSSProcess/PSSBSSProcess.use` | `tools/qnx_info.py --fill-bss --load-paddr --usage-raw` |

- Link order: `crt1 crti crtbegin unit0 sqlite1 unit1 sqlite2 unit2 -lpal_core ... -lsocket unit3 -lc unit4 crtend crtn`.
  unit3 is statically linked QNX code (32-byte aligned functions from `0x82321a0`, then libgcc's `__set_fpscr`,
  `__ashldi3`, `__ashrdi3`), unit4 the allocator pieces (`_Salloc_*`, `_curbrk`, `_mmap`) that come after `-lc`.
  This order is what `.dynsym`/`.dynstr` record: ld 2.16 numbers dynamic symbols in its hash order, the hash key of a
  symbol from a versioned library is `name@@VERSION`, and `.dynstr` follows the order symbols became dynamic, i.e.
  when the library defining them, or an object after it, was read.
- Everything below `.text` (ELF and program headers, `.interp`, `.hash`, `.dynsym`, `.dynstr`, `.gnu.version*`,
  `.rela.dyn`, `.rela.plt`, `.init`, the 380-entry `.plt` at 080466f4..08049360), `entry` (crt1's `_start`) and
  `.fini` are what ld 2.16.1 and the SDK crt objects produce from the link; the unit sections start at 080493dc. The
  asm image has none of it: linkasm takes its segments from the `part` lines of `gen/layout.txt` when the image has
  no ELF header, and the import sizes `soshdr.py` puts into the libraries' `.dynsym` come from the firmware
  executable. Words in asm data that point at a PLT slot are `import` addresses in the link description. In seg1,
  `.ctors`, `.dtors`, `.dynamic` and `.got` are linker output too but still sit inside the asm data block
  `data_0839def0`.
- Five imports have `.dynsym` entries but no PLT slot (`puts`, `putchar`, ...): their only references were in code
  `--gc-sections` removed. A `gcref` line in the link description emits such references in a discarded section.
- Firmware code nobody references (io-char's `iochar_regdrv_power`) still has to stay: once C objects split the
  units finely, such a unit would be collected. Each unit section starts with a global `__unitN_<section>` label and
  the link passes `-u` for all of them and for every global function of the C objects that is not an export, which
  makes them GC roots. A `-u` enters its symbol into ld's hash table before any object, and an export that shares a
  hash chain with another dynamic symbol then swaps places with it in `.dynsym` (`StarRec_UTF8_strncmp` and `close`).
  The C objects go into the link order by their `.text` address, not by their first section.
- Linking against stubs reorders each library's `.dynsym` and changes `.dynstr`; the firmware libraries themselves
  (with section headers restored) reproduce it. The SDK's `libc.so.2` has other symbol sizes than the link-time one.
- Unused SQLite functions and their static data are gone (`--gc-sections` with function and data sections). The GCC
  and binutils changes SQLite needed are in `WHOLE-BINARY.md` section 3.
- To move Harman code into C, compile the object (`ccmatch.sh -g 3.4 ... -Os -fno-gcse`), add its cobjects line,
  and keep `cmp` clean.

## Gotchas

- A new C file is only built when `layout/PSSBSSProcess.cobjects` has its `address path` line (kept sorted). Without
  it the build stays identical from the asm and proves nothing.
- A load the original keeps behind a store of another type (the function matches with `-fno-strict-aliasing`) reads
  a union member, which has alias set 0: sml_SetSession's `s->u.d`.
- Data at its own firmware address can be an `extern ... __asm__("d_<address>")` instead of a `bt_glob` member; the
  original's constant loads show which. The RFCOMM loops run over 7 muxes and bt_muxAlloc touches a list at `mux[m] -
  8`, so the real array is probably `mux[7]` of 0x760 at 0xf0a8 with the 16 DLC slots at `mux + 8`; `btstack.h` still
  models a union at 0xf0b0 plus `mux[m - 1].lnk`.
- A function can start inside the asm data block before it (ATResp_CPMSRead at 0811a828 inside `d_0811a818`): drop
  those words from the data block, register the C at the real start, and delete the following `FUN_` stub by hand.
- A callee that `bodies` already names (StarRec_UTF8_strlen) links only under that name, not `FUN_<address>`:
  use the name in `__asm__`.
- MediaRm_io_devctl carries `__asm__ volatile ("" : : "r" (msg))` before the iofunc_devctl_default call: `msg` has 31
  references in the C and needs 32 (`floor_log2` steps from 4 to 5) to rank above the per-case base pointers in
  global allocation and keep r13. The use emits no code. Where the original's 32nd reference is has not been found;
  an inline wrapper around the call, `&msg->i` and a dead `msg->i.nbytes` read don't add one.
- Two zero bytes before a 4-aligned function (an asm `d_` block of `.byte 0x00,0x00`) mark an object boundary: the
  C objects are one `.text` section each with 2-byte function alignment, so a function after such a gap needs its own
  C file (Unidb_Free after Unidb_MapResult). A `.byte 0x09,0x00` gap is padding inside one object.
- C code calls SQLite by its real names (`sqlite3_step`): `cplace.py --real` gets the names the SQLite objects define
  and leaves those references to the final link.
- An 8-byte local struct whose address is passed on is an ADDRESSOF candidate: GCC gives it a DImode pseudo and its
  stack slot only at the end of the frame, accessed through `r0` = frame + 64 style bases. The original keeping such
  a struct at a callee-saved base register (`r13` = frame + 104, VCard_DAOpen_Call) means BLKmode, which a flexible
  array member (`char end[];`) gives.
- `tools/fnrefs.py` lists the functions not yet converted. Not started in the channel code: 081f307c (state machine),
  081f3950 (connect), 081f4ba0.

## Names

The service table at 0x083b57b0 (28-byte rows) holds init, deinit and the profile name (A2DP_SOURCE, AVRCP_CONTROLLER,
BTHS, FBUS_RFCOMM, HSP, IrMC, OPP, SDAP, SPPCRD, ...); the io node list at 0x083b59fc names the devices (a2dpctrl,
avrcpdev, bthsctrl, fbus, ...). Name string-less functions from these two tables. The SDP database (literal 0x83e5728,
`@(12)`) is the `bt_glob` member at 0xe9c0, not a separate object at 0x83e572c.

Each phone driver's string pool ends with its `P001:<model>` string, which its Create logs. The functions named `Iphone_`
(08199750..0819bcc0) use the `P001:HFP10CCAP` pool; the IPHONE driver (Create 0819e78c) is `AppleIphone_`, the
ECALL one after it `Ecall_`.

## Parked functions

Functions tried and left in asm, with what differs and what was ruled out. Their near-miss C is in `out/wip/` unless
noted. Halfword and line counts are the size of the difference.

- sOA_Ready_Event (0806c1a0, C in out/wip/l4): 11 halfwords; the original branches from `r != 0 && r != 3` straight
  to a shared SendError block placed after the ready store, and copies `m` to r2 for the +72 store. switch, goto,
  nested-if and empty-case shapes are further off.
- sOA_CmplxType_GetFields_SysCallResp (0806d2e4, C in out/wip/l4): the field loop is neither strength-reduced (`mul.l`
  by 108 and the constant load stay in the loop) nor rotated; its exit test runs `cmp/pl` on entry and `cmp/gt` at the
  bottom, sharing the `movt; and; tst` tail. `for`/`while` rotate and strength-reduce, a `goto` loop keeps one test;
  condition order and forms don't change it.
- sOA_OICmplx_Add_SysCallCB (0807162c, C in out/wip/l4): 11 halfwords; `call` and the `&sc->fields` base swap r10/r11.
  A `void *` call parameter and a `fields` local don't change it.
- DA_vcExport_Type_TERMINATE (080bd8c8, 15 halfwords): matches except that `ret` and the `self + 124` base for the
  SysCallMgr fields swap r11/r12 (the original gives `ret` r11). Declaration order, `register`, storing a literal 0 to
  the parser result, `gcf = ret` and an extra parser pointer tried.
- DA_vcExport_Encode_strcatFold (080be48c, 80 halfwords): appends src to dst, inserting "\r\n " every 75 characters. The
  original keeps `ret` and the character count in frame slots reloaded on every use (volatile-like), saves r9/r10
  without using them, and gives the two `ret = 1` arms separate registers (r1, r0); volatile locals reproduce the frame
  but not the prologue or the unmerged arms. Separate returns and volatile ordering tried.
- DA_vcExport_Key_NICKNAME (080be8c8, 50 halfwords; KEY, AGENT, LOGO, TITLE, URL, EMAIL, LABEL, PHOTO, TEL and FNAME
  share its head): with `ret = Extract_PropParam(...)`, `param` and `buf` locals and `else return 1` for the self test
  the body matches. The original fills the first `bt.s` delay slot with `ret = 1` (stolen from the target, which lets
  reorg drop the pData and parser arms' `ret = 1`) and keeps the `value = 0` store before the branch; ours puts that
  store in the slot. `&&` or `||` heads, `return 1`, an uninitialised or `ret = 1` start and declaration orders tried.
- DataAccess_DeviceData_VCExportEvent (080c0874, 57 halfwords): the original sets `ret = 1` in the first null test's
  delay slot, relies on it in the no-destination arm, and still sets `ret = 1` again in the toStr and CreateEvnt arms;
  ours either drops those as known or crossjumps the arms into a shared `ret = 1` tail. `ret = 1` up front, `||` and
  split null tests, a comma in the condition tried.
- fbusl2cTransport_Close (080c19c4, 31 halfwords) and fbusTransport_Close (080c2820, same body at 0x58/0x364/0x8e0):
  the original sets `ret = 4` in a delay slot, then branches over an out-of-line `return 3` block that the failing
  close call jumps back to. Early returns, a single `ret`, nested ifs and a `for (;;)` with breaks all lay it out
  straight.
- fbusl2cTransport_ReadCb (080c1f70) and fbusTransport_ReadCb (080c2de4), 2 halfwords each: the original keeps `r` in
  r6 (`mov r4,r6`) for the MsgQ_Put arm, ours in r2. Early returns, `void *` parameters, a local copy, `&queue[0]` and
  cse/regmove flags tried.
- fbusTransport_Deinit (080c26cc, 3 halfwords) and fbusl2cTransport_Deinit (080c25cc, 34 halfwords): with a `void *`
  parameter copied into a zero-initialised local after the null test (as in the matched Open/Init functions) the fbus
  copy matches except that the original loads -1 into r2 and then reuses r2 for `t + 64`, while ours loads it into r1;
  the l2c copy still reorders its w[16..23] stores. Store orders, an unsigned -1 and storing through the parameter
  tried.
- fbusTransport_Write (080c2d58, 4 halfwords) and fbusl2cTransport_Write (080c1ed4, 9 halfwords): the original moves
  `len` into r0 in the delay slot before the `< 0` test and clears r0 on failure; ours clears `len` (r10) and copies
  it. The `fd` local is needed for the schedule and the `void *ctx` parameter for the registers; `return 0`/`return
  len` arms and a `ret` local swap len and t or break the layout. In the l2c copy an `fd` local fixes the schedule but
  swaps `t` and `t + 124` (r13/r12); without it the registers match and the stores of `cmd` and the states schedule
  differently.
- FbusPhonet_Request (080c3608, 4 halfwords): in case 4 the original keeps `msg` in r5 (`mov r5,r1; add #4,r1`) and
  the state byte in r3, moved to r5 at the call; ours loads the state straight into r5. State locals as char,
  unsigned char, int and unsigned, function-scope locals and inline helpers all keep ours.
- smlc_AddMapItem (080c5cd0, 2 halfwords long): with the uri chosen by an if/else on `s->tgt` the head matches; the
  original keeps `&smlc_map` (d_083d4ccc) in r11 and reloads the ArenaAlloc address before each call, while ours keeps
  ArenaAlloc in r11 and reloads the global's address. A local `struct *m = &smlc_map`, folding the length store into the
  memcpy argument and a `luidLen` reload tried.
- smlc_CmdMap (080c5f5c, 16 halfwords): body after ArenaGrow matches; the original computes `&it->src.len` and
  `&it->tgt.len` into r11/r13 at entry, spills `it` to the frame and adds the two aligned sizes as `(u16)(src + 12) +
  tgt + 12`. Inline size helpers give the sum but reload `it` from the frame for the pointers; `unsigned short *` locals
  give the pointers but drop the spill and move memcpy out of r11.
- wbxml_PopByte (080c75c0, 10 halfwords): the original loads `stack[pos]` before it stores `pos + 1`, keeps `c` in r2
  and zero-extends at the end; ours stores `pos` first. Pre/post increment, a local `t`, and `if`/ternary forms all
  keep our order.
- wbxml_Feed (080c7a18, 7-17 halfwords, draft `wbxml_Feed_080c7a18_draft.c`): only `m` and the type-table base swap
  r10/r11. 080c7770 (DecodeTable, 536 bytes) is not started.
- sml_b64Encode (080d76dc): the original re-reads `in->len`/`in->pos` after the `len <= pos` return and computes the
  copy count as an int `min(len - pos, 3 - cnt)` before narrowing; ours keeps `out` in r8 instead of r9 and does not
  rotate the copy loop. Ternary, int temporary, MIN macro, `while (n)` and `for` loops all tried.
- bths_xmRecv (08101790, 21 halfwords, C in `bths_xm_08101790_08101844.c`): the original keeps `i = 0` in r9 for the
  `n <= 0` test and threads into the loop, with the `first` argument left in r7 (`int`, narrowed per call); ours
  re-tests `n > 0`. `n <= i`, `for`/`while`/`do` loops tried.
- bths_process (08101844, 2 halfwords, same file): the original moves `data` (r5) into r0 for `data[len] = 0`, ours
  `len` (r6); parameter order, `*(len + data)`, unsigned and `unsigned char` types change nothing.
- bths_parseImage (081019e8, 20 halfwords, registers only): with a `name = s + 8` local and the digit loop as `for (; n
  < strlen(s); n++) { if (isdigit(s[n]) == 0) break; ... }` the code matches but the allocation differs: the original
  puts `name` in r10 (and reuses it for the digit count), the index in r11 and the quote pointer in r13; ours gives r10
  to the index and r11 to the quote pointer and count. Declaration orders, signedness of the counters, and an
  uninitialised or late `q = 0` tried.
- bths_parseProgress (08101ae0, 1 halfword short): with the digit loop as an inline `bths_atoi` everything matches
  except the join after it: the original returns the number in r2 and copies it to r3 (`mov r2,r3; add #-1,r2`) before
  the `n - 1 > 99` test; ours keeps one register. Ret locals, `n = -1; break`, unsigned temporaries and folded or split
  range tests tried.
- Base64_Encode (08104fc4, C in out/wip): 25/164 halfwords, block layout only: the original places the shared
  `return
  4` block of the main and pad loops inside the pad loop and the pad loop's `dst++` in a delay slot before its
  latch;
  it also reloads the spilled `i` before `src` after the EncodeChar call. Pad-loop forms and tail nesting
  don't move
  it. Reading `*src` in each case instead of a `c` local and a `char *q = dst++` copy fixed the rest.
- Utf8_ToUtf16 (08106758, 14 halfwords, C in out/wip): only the surrogate arithmetic is scheduled differently (the
  original issues `t << 6` and `cp & 0x3ff` before the `(cp >> 10) & 63` part). Statement orders, `|` for `+`, types
  of `t` and all declaration orders tried.
- Utf16_ToUtf8 (08106834, 50 halfwords, C in out/wip): the original places the shared `return 4` block inside the copy
  loop (before its latch) and ORs the surrogate parts in another order. `else if`/early-return arms, incremental `|=`
  forms and `(char)src[1] >> 6` (gives the `exts.b`) tried.
- smlc_CmdAlert (080d8e74, 5 halfwords, C in out/wip): with `((src.len + 3) & ~3) + smlc_StrSize(&tgt) + 12` (a
  pointer helper) only the `&tgt.len` copy (`mov r5,r12`, ours `mov r11,r12`) and one `add #12` slot differ. Helper
  bodies and operand orders tried; the same form gives smlc_CmdMap 21 halfwords.
- smlc_BuildStatus (080c5a44, 4 instructions, C in out/wip): the original addresses `smlc+0x790` from the smlc base
  (`mov.w #0x790,r4; add r6,r4`); ours derives it from the `0x791` address in r0 (`add #-1,r0`) and is 2 bytes short.
  All 120 orders of the five stores, `volatile` and a byte-pointer form tried. The item reload after the challenge
  store needs the data field typed like the item pointer.
- sPhone_PeikerWriteThread (081335c4, 18 instructions, C in out/wip): only the registers of `p` (r10) and the
  `p+0xebc` base (r9) are swapped. The loop test needs `while ((quit ^ 1) & (err ^ 1))`. All 120 declaration orders,
  a `void *` parameter with a local `p` and a block-local copy tried.
- Sermux_SendVersion (0815dcd4, C in out/wip): the original keeps `ret` in r11 and spills `l` and `process` to the
  frame, and it keeps the `div != 0` entry test of the digit loop although `div` is known to be 100. `ver < div * 10`
  gives the `cmp/hs` against 1000. Declaration orders, early returns and the loop forms tried.
- smlc_BuildChal (080d8b74, C in out/wip): the original spills the `code == 1225` flag (reused by the switch) to a
  frame slot and keeps `size` in r10; ours keeps both flags in registers, which shifts every register after it.
  Named flag variables and all declaration orders tried.
- sml_B64Decode (080d8738, 8 halfwords, C in out/wip): the original holds `in` in r0 before copying it to r8, and
  the final `out->len = p - out->data` has `data` in r1 and `&out->len` in r2 (ours the reverse). The quad store
  needs a `q = st->q` set inside the loop and the decode through `st->q`. Length casts, loop forms and declaration
  orders tried.
- sPhone_ReadSubscriberNumberListCallback (08126230, 4 halfwords, C in out/wip): only the order of the zeroing stores
  for `resp` (r12) and `&maxCount` (r11) in the prologue differs. `cmd.max` must be typed `void *` so that
  `p->respMgr` is loaded after it. All declaration orders of the zeroed locals tried.
- sPhone_ReadOperatorListCallback (081265c4, 34 halfwords, C in out/wip): same C shape as the subscriber list
  callback (no `max_count < 0` test, four lists, `result` in a frame slot); `err` and `msg` swap r9/r10, as in
  sRcCtrl_SysCallSwdlReqCallback. Moving any one declaration doesn't change it.
- StarRec_UTF8_strlen (08106a3c, 27 halfwords): the original copies `s` to r1 before the null test and enters the
  loop past a duplicated `mov.b @r1,r1`; ours loads `*s` from r4 directly. Declaration order, `p == 0` tests and
  for/while forms change nothing. StarRec_UTF8_strsize after it is in C on its own.
- bin2hex (081201ec, 31 halfwords) with hex2bin: the original keeps `-4`, `9` and `15` in r3/r2/r7 and branches
  `bt.s` over `add #48`/`add #55`, storing the high nibble before the low compare; ours CSEs the nibble arithmetic
  and computes both before storing. Inline helpers and unsigned char, int or char nibbles did not help; hex2bin is
  not started.
- GRemoteCtrl_AbortCmd (08107394, 8 halfwords): `grc` (r9) and the `grc + 0x8ebc` base of `cmd` (r8) are swapped.
  Their `.lreg` priorities are 0.286 and 0.278 (6 refs over 42 insns, 5 over 36); declaration orders, an early
  return, a `cmd` local, a `void *` parameter and `abort = f() != 0` don't flip them.
- RcssMsgHandleEvent (08107d0c, 5 halfwords): `s` and `msg` swap r9/r10; `void *` parameters copied into typed
  locals and declaration orders don't move them.
- RcssMsgReceive_ReadFile (081081e8): ends `tst r11; subc r0,r0; add #1` for `if (ok) return 1; return 0;`, where
  ours returns `ok` as is because combine knows it is 0 or 1; other types of `ok`, a `ret` local and a ternary give
  the same.
- RcssMsgReceive_SignalQuality (0810850c, 4 halfwords): sched2 loads `*ber` before `s->grc` where the original loads
  `s->grc` first; a `grc` local (needed: the byte stores would reload it), store order, a `ber` value local and a
  data pointer don't change it.
- RcssMsgReceive_PowerState (08108710, 2 halfwords): sched2 puts the `old` spill store and the enum-table load
  before the `mode` store, which the original does first. It needs `old` read before `mode` and `goto out` for the
  early exit. Declaration orders, operand order, casts and an unsigned `mode` don't change it.
- RcssMsgReceive_LockState (081089f0): matches except for `-fno-cse-skip-blocks`. The original recomputes `s->grc`
  after the GREMOTE_CMD_LockState error block and keeps the `s != 0` checks in the RegisterState and Network error
  paths. In ours, cse skips that block and keeps both. Already tried: `if (ok)` nesting instead of `goto out`, moving
  the body out of the else, and the error-block shapes (`!`, empty then, order of `ok = 0`, an `s` check).
- RcssMsgReceive_SmsGetStorageProp (081096bc, 2 halfwords): the original loads `*total` and the 0xa0 command after
  the `storage` store. Closest is stores in the order used, total, storage with `storage`/`mem` declared first. All
  six store orders, a pointer local, unsigned `mem`/`storage` and `x[0]` reads don't change it.
- RcssMsgReceive_SmsReadStorages (081098f8): the original reloads the GetNextFV4Name address for total_list instead
  of reusing the cse'd register, and its loop loads `usedL->next` before the stores. Closest: `if (s != 0)` checks
  in all three GetNextFV4Name error blocks and the rest after the first exit wrapped in `if (ok != 0)`, which fixes
  that exit's delay slot. Already tried: the order of the next-pointer updates, a `usedL->next` local, the lookups
  under their own `if (ok != 0)`, and `-fno-cse-*`.
- RcssMsgReceive_AbProfileGetInfo (0810cff8, C in out/wip): 146/652 off, only registers: the original gives the
  cse'd `&imeiL` frame address r11, `s` r12 and `ok` r13; ours has `s` r11, `ok` r12, `&imeiL` r13. A pointer loop
  (worse) and `ok` declared first don't change it.
- RcssMsgSend_CallBarring (08110318, C in out/wip): 73/192 off, registers only: the original has `ok` in r10 and
  `req` in r11 and copies `req` to r1 before adding 2 for the last field read; ours swaps them and adds to `req`.
  Declaration orders, a typed local for `req`, `||` vs per-append `else if`, nesting, a `cls` temp and other casts
  don't change it.
- RcssMsgSend_CallForward (08110498, C in out/wip): only the last read of `req->time` (offset 49): the original
  does `mov r9,r1; add #49,r1`, ours `add #49,r9`. In both functions the original keeps `req` live past its last
  visible use; casts and the CallBarring variants don't change it.
- AT_Process (08114d48, C in out/wip): control flow matches, 118/140 halfwords off in registers: the original has
  `at` r8, `len` r9, `line` r10 and builds `line+1` in a temporary on the `len <= 2` path, so `line` stays live; ours
  increments `line` in place. An if/else chain instead of the switch, a single return, goto vs nesting, line/len
  types, `*(line+1)`, a `line` copy and a hand-inlined helper don't change it.
- AT_strtoul (08117080, draft C in out/wip): unfinished, 180 of 222 halfwords differ; not yet worked on properly.
- Phone_Init (081206a0): not started, 2246 bytes, probably with sPhone_CheckDefValues and sPhone_RegisterCallbacks
  inlined (their log strings are in its pool).
- RcssAddrBookSend_Details (08118194, C in out/wip): the inner flag loop; the original keeps an unfolded top test
  `k >= 13` as `cmp/ge` against a register holding 13, ours folds it or uses `cmp/gt` against 12. `len` is unsigned,
  the table `d_083a0907+0xff69`. while/for/goto, const bound, inline helper, flag after the loop don't change it.
- RcCtrl_GcfMsgMgr_Ctrl_ResetCB (0811c670, C in out/wip; sRcCtrl_CtrlResetCallback.c calls it sRcCtrl_ResetEvent):
  the original copies the parameter to r2 in the prologue for the first `rc->nRcData` test in the closing==1 loop.
- RcCtrl_GcfMsgMgr_Event_ServiceConnectCB (0811c974): not started, 0x69c bytes, a 17-state jump table after the
  closing@8 check.
- sPhone_SMS_ReadStoragesCallback (08126c84, 5 halfwords) and sPhone_GetPhonebooksCallback (08133828, 6 halfwords, one
  list and a `short` command argument): the battery-charge callback template plus a paused test and three
  `GCFStruct_InitListFV` calls (the first failing one only reports; the other two set `err` in separate arms) matches
  except for the order of the entry stores: the original zeroes rd, wr, resp, respId, rx and computes `&respId` between
  resp and respId; ours (rd, wr, resp, rx, respId declared in that order) stores resp before computing `&respId`
  (GetPhonebooks: the original computes `&resp`, `&respId` and `&list` before any of the three stores). All orders of
  the five list/response locals and of err/cmd/result around them, a `void *list[3]` array and declaring the lists after
  `p` tried.
- sPhone_CloseCallback (08129280, C in out/wip): 6 halfwords after the 8-channel clear loop; the original loads the
  p+0xebc base before storing `p->notOpen = 2` (swapping the 0xebc/0xe0 pool entries). Loop forms, store order,
  temps, volatile and reading `p->diag` first don't change it.
- sPhone_SendGetRadioBandsResp (0812a470, C in out/wip): 5 halfwords in the last `bands & 4` test; the original keeps
  `bands` live (`mov r10,r0; and #4,r0`), ours does `and r1,r10`. Comparison forms, casts, copies and nesting don't
  change it.
- 081294f4 (~2680 bytes): not started.
- sPhone_SwitchOFFCallback (0813043c, C in out/wip): 8 halfwords of prologue scheduling (`mov #0,r10` before the
  handle `tst`, result store before `add #76,r5`); ~20 init-order variants don't change it.
- 0812b470 (4528 bytes), 0812c620 (~13 KB), 0812f964 (2644 bytes): not started.
- From an interrupted wave, C drafts in out/wip with no notes yet: sPhone_DummyCallback, ReadOperatorListCallback,
  ReadSubscriberNumberListCallback, SMS_ReadStoragesCallback, AbortCallback, GetPhonebooksCallback, GetWriteError,
  PeikerWriteFunc, PeikerWriteThread (19 halfwords), ReadPhonebookEntryCallback, AppendEvSignalQuality,
  CradleSelfTestCallback, sPhone_GcfMsgMgr_Call_DiagOpenCB.
- sPhone_AppendEvSignalQuality (08137278, 24 halfwords): the original copies `ev` (r5) to r2 and adds 20 and 21 to two
  copies for the rssi and ber loads; ours reuses r5 for +21. rssi/ber locals as signed char, char or int, a `sq[2]`
  array, load order and cse/scheduling flags tried.
- sPCtrl_GetInstanceNames (0813f394, C in out/wip): far off; the original spills the two stack arguments into frame
  slots (frame 228 vs 220) and swaps err/context in r12/r10. Logic is complete.
- PhoneCtrl_Init (0813f644, ~3.1 KB): not started.
- sPhone_GetSupportedFeaturesCallback (0813bf14, C in out/wip): 6 halfwords of prologue scheduling of the zeroed
  frame slots (resp@76, respId@80, list@84; `mov.l r9,@r12` too early); init-order permutations don't change it.
- sPhone_ProcessNADPower (0813c9e4, C in out/wip, GetNADIODump and ProcessEvent inlined): EventMgr_Send argument
  scheduling in the OFF branch and r10/r11 swapped in the IODump part; FUN_0804855c named Timer_Stop is a guess.
- sPhone_ModemWriteDataCallback (0813e6e0, C in out/wip): `cmd.len = len` store lands after `add #76,r8`.
- 0813ce14 (~5.3 KB): not started.
- sPhone callbacks parked on frame-local store order or scheduling (C in out/wip): SMS_DeleteAllCallback (08139a00),
  SetRadioBandsCallback (0813b5b4) and ReadEmergencyNumbersCallback (0813b1f4) on the prologue zero-store order of
  four address-taken locals (all 120 declaration orders tried; WriteSCA matched with `result, resp, respId, number,
  numberType`); DeletePhonebookEntryCallback (0813a37c) and SetRingtoneCallback (0813afe0) on cmd stores around a
  call; SMS_WritePDUCallback (08139260) reloads `buf`/`statusVal` from the frame; EditPhonebookEntryCallback
  (0813a670) keeps `entry` in r13 and `result` on the stack where ours swaps them.
- sPCtrl_Connect (08141828, 3612 bytes): not started.
- PCtrl SysCall `*_Call` parked on scheduling (C in out/wip): SimServiceOpen_Call (081462fc, 2 halfwords; keep-alives
  for pInstData/pPhone fix allocation but block the `add #68,r14` delay-slot fill), PhoneConnected_Event (08146a58,
  `add #124,r5` in place where the original copies first).
- PCtrl_BssHfpRemoteFeaturesGet_Call (0814910c, C in out/wip): the original copies the 5th (stack) argument into a
  frame slot at entry (frame 56 vs 52), as sPCtrl_GetInstanceNames does; local copies, volatile and `+r` asm don't
  reproduce it.
- sNetAccess_GetStatCallback (0814e734, C in out/wip): the original has an 8-entry byte jump table and three separate
  NADStatusToString call blocks; ours has no table or merges the blocks. Case labels, distinct bodies, inline helper
  tried.
- sNetAccess_SendVersionResponse (0814ec28, C in out/wip): register allocation only (`err` r12 vs r9, function
  addresses shifted); pinning `err` to r9 breaks the shared zero.
- 0814c194 (1668 bytes): not started.
- AT parser (C in out/wip): AT_ArgsAppend (08158244, 11 halfwords) with `a == 0`/`a->buf == 0` as separate else-if
  arms and the `pos + 16 > size` failure first: `more` and `len` swap r11/r12; declaration orders, `more` types and a
  `len` copy don't move them. AT_ParamString (08158330) copies its stack argument `outlen` into a frame slot. AT_Parse (08157908) has a `negc id; cmp/eq #1` loop test. AT_ParseParam (08157a40) is a
  first draft (frame 16 vs 12); 08157e34 is its near-duplicate, not started. 08156f60 (2084 bytes) not started.
- sNetAccess_RecvSermuxPorts (08151234, C in out/wip): 3 instructions of scheduling in the descriptor fill (`q`
  reload early and `x->link.prev` before `x->port`; one or the other, not both).
- sNetAccess_WriteCallback (08150bb0, 1248 bytes, C in out/wip): partial; frame-init zeros and `ret = 1` tails split
  between r0 and r1 where the original uses r0 throughout, which also stops its crossjumping.
- Not started: 0814f688 (4956 bytes), sNetAccess_ProcessThread (08151344, 1768 bytes), 08151cb4 (~10 KB).
- GPhoneSrv_SyncLines (0815bbd8, ~1512 bytes): not started.
- MsgQ_Peek (08159640, C in out/wip): 11 halfwords of register numbering in `(head + idx) % count` (original r3 divide
  address, r7 sum, r2 count).
- SmsPdu_EncodeDeliver (08159848) and SmsPdu_InitString (08159bcc, first draft), C in out/wip: the original keeps
  copies of the PDU index (`mov r3,r2`) before storing `idx[4]`/`addrIdx` and adds `(len + 1) >> 1` to the saved
  index; GCC folds ours into constant offsets on one pseudo.
- SmsPdu_DecodeAddress (0815a568, C in out/wip): the BCD digit loop; the original keeps the nibbles in frame slots
  (16-byte frame), stores the low one only after the loop and reloads the converter address each iteration.
- SmsPdu_Pack7bit (0815a908, C in out/wip): acc/bits and src/-1 register swaps plus an `extu.b` before the store.
- TTYdev_Start (0815f874, C in out/wip): 15 halfwords of callee-saved register choice (original ret r11, strcpy
  r12, strlen r13; ours strcpy r11, strlen r12, ret r13); declaration orders and pins don't change it.
- SIMClient_callback (0815ebe8, C in out/wip): event/client swapped between r9/r8; local copies, comma form, flag
  and wrapper shapes don't change it.
- Sermux_Receive (0815cf18, 612 bytes, C in out/wip): the GSM 07.10 frame state machine; the original spills both
  `len` and `step` to frame slots (frame 200), ours keeps `step` in r13 (frame 196). Buffer sizes, volatile and
  address-taken `step` don't reproduce it.
- MuxChan_BuildUIHFrame (0815d3cc, C in out/wip, ring names swapped vs muxchan.h): frame length in r6 instead of r3,
  which moves the `extu.b` delay-slot fill and drops the original's `mov r3,r6` before MuxRing_Read.
- Sermux_HandleCtrl, Sermux_HandleResponse, Sermux_SendVersion,
  Sermux_SetLinkState: drafts in out/wip from an interrupted agent, no notes.
- GPhoneLoader_Poll (08162d2c, 1148 bytes, C in out/wip): first drafts; the original frame (0x128) holds two
  128-byte trace buffers and address-taken `line`/`code` from an inlined ReadLine. Flat C gives 0x118, static inline
  helpers 0x144 with extra spills.
- GPhoneSrv_LookupOperName (0816233c, C in out/wip): one delay slot; ours fills the `bf.s` after the fread test with
  `mov r14,r1`, the original uses plain `bf`.
- GPhoneLoader_Start (0816265c, C in out/wip): partial; the `started` bitfield test (`and #1; tst` vs `cmp/eq #1`)
  and a `clrt; movt` zero.
- 08161f20 (AT+CGDCONT? parser, ~890 bytes): not started.
- GPhoneTask_Process (0816364c, C in out/wip): 2 halfwords; `state3 = 0` before the third loop is stored from i's
  fresh zero register (r10) in the original, from ret's (r11) or after the `*out` load in ours.
- GPhoneParse_QuotedText (08163c4c, C in out/wip): n/sep swapped and `quoted`/`ret` not spilled; backtrack loop test
  order and the `**p != '"'` fail path still open.
- ATResp_CPBRSet (08119b28, C in out/wip): 8 halfwords in the loop tail: the original stores the spilled `i` to its
  slot before reloading the limit (`e+40`), leaves the `bt` slot empty and zeroes `buf[0]` through r0; ours loads the
  limit first and puts the store in a `bt.s` slot. Declaration orders, loop forms, volatile and type variants don't
  change it.
- callA2dpAcceptCb (`fail` needs to outrank `ret` in global allocation), pmd_power on a crossjump direction,
  sap_getGcfParamCodec (081d2554) on the entry-block zero for `codec = 0` landing in r1 instead of r0 (7 halfwords),
  SAP_callback (081d3740, 159 halfwords) on its inlined sap_handle* helpers: the original keeps `inst` and
  sap_prepareStoreData's `fail` in stack slots (36-byte frame, ours 32), SAP_abortReadCb (081d3be0, 35 halfwords) on
  `ret` getting r8 ahead of `req` and `m`, AudioPP_callSetParamCb (081d4554) and AudioPP_callGetParamCb (081d46a4) on
  the `pending[] = 0` stores: only the `id > 8` one reuses the zero in `ret`'s register, ours share one tail.
- AudioPP_callSetModeCb (081d47dc, 94 halfwords) keeps a redundant `else if (INVALID) id = 4` after a default of 4;
  ours drops that test.
- audiopp_cvc_callback (081d4d58, 153 halfwords) on its byte-accumulate loop: the original strength-reduces the shift
  to a register stepping by -8 after a `bytes != 0` guard and counts with `dt`; no source form tried reproduces both.
- AUDIOPP_Init (081d3e24, 216 halfwords, first draft): the original spills the free-instance `id` (16-byte frame, ours
  12).
- btlink_hciEvent (081d5074): all cases line up except case 1, where the original rematerialises the zero for the
  switch default (`mov #0,r1`) and ours keeps one zero register, a 2-byte shift that runs through the rest.
- btlink_init (081d53c8) clears two table slots with a zero made by `clrt; movt` and stores through `add #60` / `add
  #16` pointer steps; no plain C store tried gives either.
- btlink_devctl (081d5550, 232 halfwords, first draft): frame matches with four function-scope message structs
  (block-scope ones share a slot), `ret` lands in r11 not r9.
- btlink_infoOpen (081d5a80, 20 halfwords): registers match with the listener fill in an inline taking `cb`; only the
  order of the close and fill arms after the search differs.
- bt_genPin (081d5fdc, 55 halfwords): the PIN loop sets `i = 0` in the prologue and its entry test compares a fresh
  constant 0 with `len`; ours tests `i`.
- bt_stepRun (081d60a4, 14 halfwords): only `ret` (r10) and `fail` (r11) are swapped.
- bt_stepStatus (081d6268, 14 halfwords): case 2 computes the entry address into r2 instead of r1, so the cross-jump
  into the shared callback tail starts later.
- bt_stepFinish (081d6360, 18 halfwords): the original keeps the entry address in r8 across the call and reaches
  offsets 72/76 by separate `add`s; ours folds them into one base+64.
- bt_stepPair (081d6538, 12 halfwords): everything matches except `ret` (r13) and the cse'd `&state` address (r12)
  trading registers; `ret` needs a higher global-alloc priority than the 5-use address pseudo.
- bt_stepName (081d6d2c, 14 halfwords) and bt_stepLinkKey (081d6f20, 11 halfwords) have the same open problem: the
  original gives the cse'd `&state` pseudo a register before `id` (r10/r11, r11/r12), ours does the reverse; ref
  counts match, so it is block frequency or live length. if/else instead of the switch, narrower `id` types and the
  cse flags don't move it.
- bt_runAction (081d6e24, 7 halfwords): the zeroed out-pointer is stored from r0 before the call address load; ours
  uses r1 and the load moves up.
- hsp_init (081ddb80): the final `hsp_active = 1` loads a fresh `mov #1` where ours reuses the loop's hoisted constant
  register; the same source with one connection is opp_init, which matches.
- hsp_deinit (081ddc24), bths_deinit (081dd1b4) and sppcrd_deinit (081dff38, drafts in out/wip/h3c): the first
  loop's `ret = 5; break;` block sits inline before the increment in the original; ours moves it after the loop
  whatever the loop form (`for`/`do`, `continue`, `&& ret == 0`, an inline search helper). Nesting the body under
  `if (active != 0)` gets the entry right.
- irmc_open (081de30c, 13 halfwords): `h`/`cfg` swap r9/r10; statement and declaration orders and a `void *` parameter
  copy don't move it (the same shape matched for fbus_open, where `cfg` has fewer uses).
- sdap_uuidCmp (081df090): the memcmp result is turned into 0/1 with `subc; not; and #1` in the original; ours keeps
  the `-1` from the null checks in a callee-saved register across the call and uses `negc`.
- history_add_entry (081e1010, 11 halfwords): the search loop's counter and 50-byte offset swap r9/r10; the same loop
  in history_remove_entry matches. Loop spellings don't move it.
- db_threadMain (081e2398): ours spills `done` to the frame (0x404 instead of 0x400) because `path` doesn't share r8
  with the cse'd `&db_mutex`; all 720 declaration orders give the same.
- hci_monitorCmd (081e256c): ours spills the same locals but the switch/loop code differs; 360 orders tried.
- oppserver_reject (081e2c70): an inlined send helper; the original keeps the helper's `address` in the caller's
  register and its `ok` in r10, ours copies `address` into r4 and reuses r8. The parse call returns a 6-byte struct in
  memory (result pointer in r2) that is never used.
- obex_serverStart (081e4bf0): the two byte stores take a fresh zero register in the original where ours reuses the
  known-zero `ret`; literal zeros fix that but swap `ret`/`mode` r9/r10.
- obex_serverTick (081e5008): the original decrements the 0x240 counter through an address register (`add r8,r2; mov.b
  @r2`), ours through `@(r0,r8)`; pointer variables don't reproduce it.
- obex_notify (081e52f4, one instruction): sched2 puts the `&info` pool load after the `o->ch.f4` load in the
  original; all 24 orders of the four stores, int/long/pointer field types and a struct from 0x083d544c don't.
- obex_serverFill (081e5130): each `min(len, max)` keeps the raw value, compares its `extu.w` and widens again into
  the count (`extu.w r2,r1; cmp/hi; mov r9,r2; extu.w r2,r9`); u16/u32 temporaries, casts, an inline min and a u8 copy
  all fold the extensions. Also `o`/`dst`/`max` take r11/r10/r9.
- obex_connected/obex_disconnected (081e61b4/081e6208): the original loads the callback through a copy of `o` made
  early (`mov r4,r2` / `mov r4,r5`); inline event helpers reproduce the copy in obex_connected (left: the `f17 = 1`
  store is scheduled before the flags load), not in obex_disconnected.
- obex_clientRegister (081e6400): the original keeps the callback address in r10 from before the memset and bases the
  0xc0/0xe0 stores on `c + 0xbc`; ours bases them differently with or without a sink pointer.
- obex_linkEvent (081e7144): an if/else chain on the event (the original compares 5, 6, 8, 7, 4 in that order; a
  switch becomes a jump table); left: the flag update goes through r0 with `or #1`/`and #254` in the original, and
  both skip tests share one `next = l->next` block.
- obex_linkInit (081e7a44): sched2 puts the `f4`/`f0` zero stores before the callback store in the original; all 24
  orders of the first four stores and a shared zero variable give ours.
- obex_linkConnect (081e7e04): the `(f & 1) == 0` test of a char flags copy becomes `xor #1; and #1` in ours, and the
  `f & 1` form puts the `ret = 0` block first; the original tests `and #1; bf` with `ret = 0` last.
- sppch_sdpParse (081e88c8): the 0x111e/0x111f retry reproduces the stack copy of the first result, but the original
  keeps `ret = 1` live in r13 and loads the stack copy into r2, so both paths cross-jump at the length compare; ours
  loads it into r0 and merges only after the first store.
- sppch_open (081e9144): code and stack frame match; only the callee-saved registers are permuted (original r9
  `&ch[0].f1a8`, r10 `sppch`, r11 ret, r12 the 0x288 stride; ours r11, r9, r12, r10).
- bt_connAdd (081eb924): with `g = &bt_glob` for the `cfgB` path and `nconn` as a `bt_glob` field the shape matches,
  but the loop invariants land in other registers and the `flags = 9` store does not reuse the loop bound register.
- bt_connRemove (081eba18): matches except that the `i * 28` product lives in r3 instead of r2, so the post-loop `base
  + product` lands in a fresh register. The original ties the post-loop sum to the product (`mov.l =bt_glob,r1; add
  r1,r2`), which frees r3 for the zero in the `bf.s` slot; ours ties it to the base. `(bt_glob.conn + i)->`,
  `(i + bt_glob.conn)->`, a `c = &bt_glob.conn[i]` pointer and `c = bt_glob.conn; c[i]` for the final stores are
  further off (54).
- bt_timerHwInit (081ebb14): six list heads at `d_083d6d6c` are initialised with `prev` stored through a per-list
  pointer and `next` through the base (`@(8k,r2)`); direct `q[k]` stores use the base for both.
- bt_hciReqFind (081ec3c4): the inlined request compare keeps its result in r0 and loads both type bytes before
  extending them; ours keeps the result in r2, if-converts `a->f28 == b->f28` to `movt` and orders the cases
  differently.
- bt_hciInitSeq (081ed110): the original zeroes two frame words at entry from two separate `mov #0` registers and
  saves r10 for case 8; ours shares one zero and reuses it for later byte stores. Cases 2-4 share one `mov #0,r5`
  tail, and case 8's `cur` base differs. A separate initialised local and `a = b = 0` did not help.
- bt_hciInitDone (081ed4f8): matches except the version byte's shared store block, which the original places right
  after the `v = 2` block and ours after `v = 0`. Nested ifs, `||`/`&&` forms, a ternary and per-branch stores move it
  or if-convert the last pair.
- bt_lnkAlloc (081ee054): the original keeps the loop index twice (r3 for the `lnk[i]` multiply, r10 for the increment
  and the `lnkTbl[i]` multiply, `mov r3,r10; add #1,r10; ...; mov r10,r3`) and schedules the `dl.next = dl.prev = 0`
  stores after the `lnkTbl` multiply; ours has one index register and hoists the stores. Index types, an inline helper
  for the table pointer and do/while/continue loop forms do not change it.
- bt_inqCancel (081effd4): registers only; `&f50` and its value land in r7/r3, the original uses r3/r2. A local
  pointer, a `g` base, early returns and nesting did not move them.
- bt_lnkConnect (081f0514): two spots; the original stores `psm` from a fresh `mov #0` (ours reuses the zero `page`
  register, as both do for `clkoff`) and loads `&bt_glob.hq[1]` as its own literal (ours adds 8 to the bt_glob base
  still live from the `f2018[0]++`). Needs `f74`/`f75` in bt_lnk.
- bt_hciCmdSubmit (081f10d8): with a single `ret` exit the original keeps `&hq[1]` in one register and adds 16/24 in
  each call's delay slot, then reloads the literal after `bt_hciReqConn`; ours CSEs `&hq[3]`/`&hq[4]` into
  callee-saved registers. It also compares `hciState` (with `extu.b`) against the `ret` register holding 1.
- bt_scoAlloc (081f1768): needs `d_083d6efc` (st, handle) and `d_083d6f0e` as their own externs, since the original
  loads them as separate literals; then only `&st + 2` differs (the original copies to a new register, ours adds in
  place). Early return, store order and assigning the result first did not change it.
- bt_scoLnkDown (081f2254): two spots. The original reloads `s->handle` for the flush call after the event stores
  (ours reuses the earlier load: `&bt_glob.sco1` against `bt_glob.scoF44` is disambiguated by offset), and the final
  `l->reg = 0` is `clrt; movt` (a comparison folded after reload), not `mov #0`.
- bt_scoConnect (081f2428): control flow matches (the counting loop over `bt_scos[1]` must be an `int j` loop so
  loop.c peels it, `same = 1`, `other == 1 && same`); allocation does not: ours puts `s` in r0 and the return value in
  r1, `i`/`same`/`other` one register off.
- bt_scoAdd (081f2568): same counting shape as bt_scoConnect (`s = &bt_scos[j]` in the peeled loop, `l == s->lnk`);
  global alloc ranks `pktType` first (ours r8, original r13), and the original reads `scoVoice` as `bt_glob` + `r0 =
  0x1c0` where ours loads a `bt_glob+0x1c0` literal.
- bt_pinOpAlloc (081f2b64): loop over 7 x 48-byte slots; the original strength-reduces to a busy pointer plus a
  separate `i * 48` offset added to the base on return, ours keeps one element pointer. Index types, a result variable
  with `break` and an element-pointer local did not change it.
- bt_secModeSet (081f3744): registers match with `op->busy` stored before `op->arg` (as in its twin bt_secOpQueue5),
  but sched2 puts `op->arg` after the `cmp/eq #4` and loads the `bt_glob` base for `f20d8` after the branch instead of
  before it. 480 orders of the four stores and the mode select, `g->` vs `bt_glob.`, did not change it.
- bt_chSendMsc (081f45f8): the original keeps the frame length (1, or 8 with a parameter block) in r11, set in the
  `dl_pop` and `le16_put` delay slots, and only afterwards takes r11 for `&c->f51`; ours folds the length into
  constants and holds `&c->f51` in r11 from the start. The length as char/short/unsigned, set before or after the pop,
  initialised at declaration, and early-return vs nested vs `goto` for the empty-queue test did not change it.
- bt_chConnectReq (081f3ca8): one spot; the `mtu <= 22` failure returns 18 through its own `add #4,r14; bra` into the
  epilogue after the `bt_chConnect` tail call, where ours shares the other `return 18` exit. Folding the two MTU
  tests, nesting the rest under `mtu > 22`, a `goto` to a trailing `return 18`, and a `ret` variable did not change
  it.
- bt_chSendRls (081f4768): same pattern as bt_chSendMsc: the original reads `c->f51` for the empty-queue test through
  a scratch register and recomputes `&c->f51` and `0x760` after `dl_pop`, as if the test sat in its own extended basic
  block; ours CSEs both across the whole function and needs r13. A `volatile` read, a local copy, an inline
  `&mux[c->f51].txFree` helper and nested/`goto`/`do while` forms did not change it; an inline getter returning NULL
  when empty fixes the head but adds a `tst` on the popped pointer.
- bt_dlcSendFrame (081f5ea0): the bt_chSendRls pattern again: the original recomputes `m * 0x760` after the optional
  `dlc[m][j].ch->f53` load, ours keeps it from the empty-queue test in r11 and needs r12. if/else and ternary forms of
  the DLCI and the NULL-returning inline getter did not change it.
- bt_dlcAlloc (081f729c): the original keeps the `ret = 5` exit of the slot search out of line and computes the DLC
  list head late, just before the sorted insert, whose loop tests `q->next != h` before the priority compare. if/else
  orders, a `goto`, three loop shapes and an `h` variable versus direct `&mux[m - 1].lnk` left 43 lines.
- bt_muxFree (081f7cc4): only register choice differs; the original gives `&bt_glob + m * 0x760` r9 and the flags
  pointer r10, then reuses r9 for a copy of `m` in the DLC close loop, while ours swaps r9/r10. Loop index types, an
  explicit `m` copy, a block scope and `!= 0` nesting kept 30 lines.
- bt_muxTxNext (081f76a4): round-robin over the mux DLC list. A `while (!ready(m))` loop with a static inline
  readiness test (nested `?:`, `if (x) return 1; return 0;` for the credit check) gets the loop layout, but `m` lands
  in r11 instead of r10 and the original places the `txCnt--` block after the send-failure path; `!= 2` first was
  worse. 90 lines left.
- bt_dlcClose (081f7af0): 12 lines, only in the TX-drain loop. The original loads the channel for `bt_chEvent(ch, 17,
  6, 0)` before storing the popped frame to `mux[m].peer` (0x114) and sets the constants after; ours stores first.
  Typing the field `void *`/`struct dl *`/`int`, casts at the store and a local for the channel did not move it.
- bt_chCreditSend (081f74bc): over 200 lines. The original zeroes r10 in the prologue and keeps it for the frame's
  `credits = 0` store far below, holds `&c->f51`/`&c->f52` in r11/r12 and indexes the DLC flags as `@(r0 = 0xf0b8,
  &bt_glob + (m * 118 + j) * 16)`; a zero-initialised local and a single flags load did not reproduce that plan.
- sdp_deCheck (081fa3d0): 48 lines. The nil/bool, UUID and text/URL cases share one `bf.s; mov #0,r0; bra; mov #1,r0`
  tail, the UUID test is a `movt`/`negc`/`and` flag, `p` sits in r9 and `len` in r8. Direct returns, `?:` returns, a
  `ret` variable with if/else and `!`/`<=` forms each fixed some cases but broke others.
- sdp_reqValid (081fa680): first draft at 212 lines. `p`/`len` sit in r10/r11 (ours swaps them), the failure exits
  share one `bra; mov #0,r0` block, and the original stores the attribute byte count into the same stack slot as the
  data-element header length.
- The enum lookup copy at 08102a88/08102ae8 (wrappers in GcfEnum.c): enumtab_fromStr/toStr (081fb798/081fb7f8)
  matched with nested `if (s != 0) { if (out != 0) { if (t != 0) {` checks around the indexed `while (t[i].name != 0 &&
  ret == 1)` loop and `v == t[i].val`; the copy is the same code.
- MediaCtrl_RegisterCallbacks (081fba90): 12 lines. The original reloads `cb->msg` from the table for the
  `CDispatcher_AddCallMsgListener` argument after the stack-argument stores; ours reuses the register loaded for the
  `while (cb->msg != 0 && !fail)` test. Index access, a const table, other field types, `for`, loop test orders and an
  explicit break did not force the reload.
- RcCtrl_RegisterCallbacks (08102cac, C in out/wip) is the same loop with the same miss.
- bt_chValid (081f6cce): `c && c->f52 <= 15 && c->f51 <= 6`; the original ends with `mov r1,r0; subc r1,r0; add #1,r0`
  (1 - T, sharing the constant 6), ours with a branch or `cmp/hs; movt`. `1 - (x > 6)`, `!(x > 6)`, `^ 1`, ternaries,
  a result variable and char/short return types did not reproduce it.
- bt_muxSend (081f6a28): header written backwards with `((u8 *)f)[57 - n--]`, the original keeps `m` in r11, `dlci` in
  r9 and the frame in r10 where ours swaps them (r10/r11/r9), and its block layout differs after the length bytes.
  Declaration orders, `n` as ternary or `(len > 127) + 3`, and a `void *` frame parameter did not change it.
- bt_scanSet (081f00d4, twin 081f0264 for the next slot): size and layout match with
  `d_083d8d96`/`d_083d8d98`/`d_083d8d85` as separate externs; global alloc swaps `ret` and `mode` (original r8/r9,
  ours r10/r8), and `ret` pinned to r8 still leaves the busy branch addressing `bt_glob` from a fresh base.
  Declaration order, a widened `mode`, an initialised `ret` and an inverted filter did not change it.
- bt_lnkRelease (081f0674, needs `f74`/`f75`/`f94` in bt_lnk): all but the last test match; the original computes
  `(l->f94 == 0) | disc` with `movt`/`or` and one `tst`, ours branches on each operand. `force > 0` reproduces its
  `cmp/pl`. `f94` is `nch` and `f75` is `pad75` in btstack.h; with those the draft is 25 of 132 off, and a local for
  the count or its zero test is further off.
- bt_lnkReqStart (081f0ae8): registers only; bt_glob's base for the hq[2] walk lands in r7 (original r3, then reused
  for the first entry). `g`/`h` locals in various orders did not move it. The original computes `&hq[2]` before the
  first `e` load, so the base dies at the load and `e` takes its register; reversed compare operands, `while ((e =
  e->dl.next) != head)` from `e = head` and a head local set before the loop (83 off) don't give that order.
- bt_secModeSet (081f0ca0): the two calls (FUN_081f37c8, FUN_081f3744) stay apart in the original, ours cross-jumps
  them into one `jsr`.
- bt_secModeClear (081f0cfc): with a `g` base the 0x20d8 block is addressed right but `ret` lands in r3 instead of r0;
  early returns sibcall, and a sub-struct pointer changes the addressing.
- bt_ldevAdd (081ef818): the original places the three free-list pops (`dl_removeHead(&bt_ldevFree)`) side by side
  after the first one, each branching back to its pass; ours keeps them inside the two reclaim loops. Also has the
  bt_ldevRemove event-store order difference.
- bt_ldevRemove (081ef7b0): sched2 order only; the original stores `ev.dev` before `ev.type` and loads `r->cb` last.
  Statement order, field types and declaration order did not move it.
- bt_lnkReqDrop (081eed44): 38-case switch. The original saves r9 but never uses it and shares one `return 0` block;
  compare cases return through `bt.s`/`bra` pairs. An `int ret = 1` returned everywhere saves r9 but keeps it live;
  plain `return 1` drops the r9 save; a `ret` set per case uses it.
- bt_hciInqStep (081ed074): matches up to sched2, which puts the `add #4,r0` for `inqLen` after the third LAP byte
  store instead of before it. Indexed stores, `lap >> 8` and `bt_glob` vs `g->` for the length bytes give the same
  order. A `q = &g->inqLen` source pointer set before any of the three LAP stores (`q[0]`/`q[1]` or `*q++`) is 19 or
  more off.
- obex_chSendFinal (081e4a64, 1 instruction: an `extu.b` of `op` the original keeps), obex_chLimit (081e4ba4: the
  original reloads the flags byte for each test).
- btmgr_writeSupervisionTimeout (08200fc4, 1 instruction): the `req.buf` store is scheduled before the last buffer
  byte's `shad` instead of after the `add #32` for the opcode. Store order, `handle` type, a local buffer pointer and
  one struct for request plus buffer did not move it.
- btmgr_disconnect (082024e8): the original uses five call-saved registers, `reason` r8 and `lnk` r9; ours puts `lnk`
  into r8 once `reason` is dead after the switch (four registers). One `reg` variable for both the release argument
  and the drop gives five registers but turns the argument into `movt`/`neg`/`and` and swaps `lnk`/`reg`.
- btmgr_nameRequest (0820270c, 2 instructions): the original loads `info[1]` before it stores `psr`; ours stores
  first. A const or struct-typed `info`, bitfield members, temporaries and `-fno-strict-aliasing` did not move it.
- btmgr_devList (08202afc): the original keeps the collected count in r6, copies it to the return register and to a
  `dt` counter and steps `out` itself; ours keeps count and index in call-saved registers and compares upward. A
  separate `ret`, an inlined collect helper, a `while (n--)` walk and `out++` did not give the reversal.
- btl2p_create (0820d1c4): the free-slot search as a static helper gives the right blocks, but the return code lands
  in r2 instead of r1 and the stores through the reloaded `*pp` schedule after the event pointer's load.
- btpc_listen (0820d8c4): same shape as btser_listen without the security registration; only the SDP channel byte's
  temporary gets r2 where the original has r3, for every order of the record stores.
- btio_open (0820dfdc): the original copies `cb` into a second register for the late `s->cb`/`s->ctx` loads and reuses
  the first for the slot; it also places the `s->used = 1` block after the `h_free` exit. Ours keeps one `cb`
  register, and the slot loop as a static helper is further off.
- simap_create (08211334): the one-slot allocator picks the slot with `(i - 1) & p` (if-converted store-flag mask);
  unsigned/signed counters, pointer walks, `i == 1`/`i < 1` and a `full` flag all keep a branch, likely because the
  inline's `return 0` is threaded into the caller's null check.
- bt_utf8ToUtf16 (0821281c): the original masks `cp & 0x3ff` before loading the 0xd800 constant and places the shared
  `return 4` after the loop's back edge; ours schedules the mask after the high-surrogate sum and puts the exit first.
  The high surrogate needs signed `int` arithmetic and `* 64` to get the original's `shld`.
- bt_bufPeek (08212b58, with bt_bufSkip in one object): the original evaluates the nested minimum twice (compare
  against `(unsigned short)(end - rd)`, store the unextended difference) and stores `*p` after loading `end`; every
  `MIN` macro form folds to one MIN_EXPR. bt_bufSkip only schedules the `end` load early.
- btvnd_cmdDone (08212c00): after `ev == 1` the original rematerialises the constant 1 for the state store and the
  callback's first argument; ours keeps `ev` in r9 across the calls whichever of the constant, `ev`, a switch or other
  state types is written.
- btvnd_init (082134ac): every case's call result reaches the shared epilogue in r0 in the original; ours copies it to
  r2 (a `ret` variable) or turns the calls into sibcalls (`return f()`), and a narrower return type does not help. The
  radio-type switch needs explicit `return 0` cases for its table and the 57/115 choice as an `if`/`else` of stores so
  the value is reloaded.
- btio_connect (0820e934): only the prologue's interleaving of `mov #0,r12` and one `lnk` store differs, over all 120
  orders of the setup stores.
- obapp_unregister/obapp_respond/obapp_setTarget (0822346c, 08223570, 08223610): the original keeps testing the handle
  register after `e->h[idx] == h` where ours substitutes the loaded table entry, and orders the `active` test the
  other way; out/wip/obapp_srv.c.
- obapp_cliSend (082239f0): 8 halfwords off; the original gives the return value r9 and the arguments r10/r11, ours
  the other way round; moving the `ret = 0` and declaration order don't change the priority.
- obapp_append (08223fa0): 12 halfwords off; the original loads `*pos` into r1 and the clamped length into r2 and adds
  the buffer offset in the branch delay slot, ours swaps those registers and adds after the call.
- obapp_lsnEvent (0822417c): the original keeps `&conn` (0x083d662c) in r11 and derives the peer pointer at 0x083d6624
  from the separately loaded 0x083d6636 (-74, then @(56)); every global layout tried derives one from the other the
  opposite way (needs `f64` in obsrv, kept in out/wip/obapp_lsnEvent.obsrv.h).
- obex_srvPut (08224c74): 10 halfwords off in the last call's `(nx.n != 0) | (nx.more != 0)` argument: the original
  loads `nx.more` into r0 before the call address and uses r1 for -1, ours the other way round.
- obcli_l2Retry/obcli_l2Send (08226638/082266b4): 2 halfwords off each in `len = mtu() > len ? len : mtu()`: the
  original tests `cmp/hs r0,r1` + `bf`, ours `cmp/hi r1,r0` + `bt` with the same layout; if forms, a temp for the
  first call and the `<=`/`>=` spellings all lose the reload of `len` after the call.
- btio_devResume (082269ac): 7 halfwords off, `ret` and the `&d->excl` address swap r9/r10; `(r == 2 || r == 19) == 0`
  gives the `movt`/`or`/`tst` boolean. Declaration order, an `else ret = 0`, an explicit pointer and `unsigned char
  ret` don't move them.
- btio_sdpEvent (08226a9c): one instruction off, in `ok = d->excl != 2 ? bt_chAccept(...) != 2 : 0`: the original
  keeps `ok` in r0 and builds it with `mov r1,r0; subc r1,r0; add #1`, ours `mov #-1,r1; negc r1,r2`. Switch shape, `p
  - 4` base and branch layout match (needs the `sdp` member, out/wip/btio_sdpEvent.btio.h).
- btio_rxCredit (082270c0): the original keeps `c > 0xff` on the sign-extended quotient byte (`exts.b`, `cmp/gt`
  against 0xff) and reloads lock/unlock from the pool each call; ours folds the test away (int or signed char `c`,
  macro or if forms) and CSEs the call addresses. Header copy in out/wip.
- btio_linkUp (0822744c): 5 halfwords off, `ret` and `addr` swap r10/r11. The goto shape that lets the stop and drop
  paths share one `jsr @r0` matches; declaration order, an extra `ret = 1` and the type of `ret` don't move the
  registers.
- bt_poolFree (0822788c): the original keeps two copies of `b` (r8/r9) and a separate code path for the `& 2` pool
  with the list/element registers swapped, so the paths don't merge; ours merges them whatever the shape (decompiled
  pointer-preset form, nested else, separate `& 2` block).
- bt_l2txNext (08228370): 13 halfwords, register numbers only. The original puts the dequeued node in r3 and the
  `extra` address/byte/index in r5/r6/r7; ours uses r2 and r6/r7/r2. The shape (if/else-if queue select, a one-pass
  `for` with `break`, `off = 0x15 - p->extra` before the flag test, direct `p->f20[off + k]` stores so `p->n` and
  `p->extra` are not reloaded) is right; declaration order, the loop form and the types of `len`/`off` don't move the
  registers.
- bt_l2pktGet (08229894): 20 halfwords. Using one variable for the free-list walk and the `dl_removeHead` result puts
  it in r0 like the original, and a separate `ret` set at each exit gives the final `mov r2,r0` shape. Still
  different: `q`/`ret` take r2/r1 instead of r1/r2, and ours chains the `len`/`hlen` addresses (`add #12` twice) where
  the original forms `p + 12` and `p + 24` separately and derives `&flags` from `&extra` (`add #-17`). Declaration
  order, a chained `len = hlen = 0` and a direct `&bt_glob.sigq` don't fix it.
- rf_fcsCheck (08229cd0): 8 halfwords. The original keeps `fcs` in r6 and computes `f ^ fcs` into r0 (where the loop
  left `f`); ours copies `fcs` to r2 and xors into it, or (with `f ^ fcs`) keeps `f` in r2 for the whole loop. Operand
  order, `f ^= fcs`, a result variable, `int f`, `? 1 : 0` and an inlined static loop helper don't fix it. rf_fcsCalc
  next to it matches; there `f = ~f; return f;` is needed for the `not r0,r1` copy.
- sModem_Start_SysCallCB (08165154, C in out/wip): the original keeps `call` in r5 until GCFStruct_CreateRespHeader;
  ours moves it to r4 in the prologue. A `p = m` copy, `void *call`, declaration permutations, `char open`, a nested
  `if` and a static IsOpen helper don't fix it.
- sModem_OpenDC_SysCallCB (08165fb8, C in out/wip): matches up to the dial-script tail, where the original keeps `fmt`
  and `number` in r13/r12, spills `dial`, `mode` and `fail` to 32/36/40 and builds `line != 0` as `subc/not/and #1`;
  ours spills `fmt` and uses `negc`. A `num` copy, reusing `ret`, five `line != 0` spellings and dropping `fmt` don't.
- The SAP driver event state machine (08164984, 615 insns, 180-byte frame, jump table) and sChat_Run (0816584c, 517
  insns) are not started.
- sModem_Common_RespCB (0816635c, C in out/wip): ~80 diff lines of register allocation. The original keeps the spilled
  `ret` in r7 for the data/len zero stores and decode's 5th argument, and its `m == 0` path branches into the shared
  `ret = 1` tail. `SendError; ret = 1` order helps; declaration orders and the decode/calloc chain shapes don't.
- send_driver_rx_request (08166c34) and put_data (08166fe8), C in out/wip: the original reloads the
  GCFStruct_AppendIntFV address into r0 for each of its two calls; ours keeps it in a callee-saved register. put_data
  also loads `c->rxBuf`/`c->rxLen` in the other order.
- SapDrv_Response (081643bc, C in out/wip): 184/358 off and 6 bytes short; control flow, switch and strstr chains
  match. The two number-parse loops differ: the original keeps an extra copy of the found pointer, loads s[7] before
  s[8] and adds a redundant `exts.b`; its sap_role block does `mov r0,r2; add #9,r2`. A static inline parse helper
  (`SapDrv_Response_inline.c.txt`) gets the load order but swaps `str` and the strstr pointer (r8/r9).
- AC75_GetParam (0816813c, C in out/wip): 4 halfwords off with `-fno-optimize-sibling-calls` and strcpy declared
  `char *`; case 4 loads the strcpy address first into r3 (`jsr @r3`), ours late into r0 with `add #4,r4` / `mov
  r10,r5` swapped. Void/int/varargs/unprototyped callees, wide return types and a function pointer don't fix it.
- AC75_HangupDone (0816892c, C in out/wip): one delay slot; the original fills the `bf.s` after the
  `FUN_081673e0(d->hupAt) == 0` test with `mov #19,r5` from the target, ours with `mov r8,r0` from the fallthrough.
  Swapped if/else, `!f()`, a `void *` return, early return and switch/goto shapes for `status == 1` don't fix it.
- AC75_Poll (08168d8c, C in out/wip): 78-86/268 off, structure right (local frame struct, goto layout, dead `x = k`
  stores to keep the jump table). `n` and `held` swap r13/r12, `mov #-1,r1` is scheduled first in the original, and
  ours crossjumps the `timeout = 100` store with the 1000 one. Declaration and init orders don't fix it.
- AC75_ClearLastDialled (08169128, C in out/wip): 33 diff lines; the original saves r10 without using it, keeps the
  `recLen` pointer in r11 and shares less of the two FUN_081672e4 call tails (ours also merges the stack-argument
  stores). Locals for req/len/n/cmd/at, one call with a callback variable, early returns and declaration orders don't.
- AC75_AbortReq (081695ac, C in out/wip): 128 diff lines. The original zeroes r10 in the prologue and passes it as
  callback and argument on the code != 10 and req2 paths, copies `d` into r10 on the busy path, and keeps the req3
  tail (GetState in r10, zeros from r0) separate where ours merges req2/req3. Probably an inlined helper.
- AC75_GetImei (0816a834, C in out/wip): right block order and registers, but ours shares one epilogue (`bra`) between
  the Complete and SimCmd tail-call blocks where the original keeps one each, so `mov r11,r5` / `mov r12,r5` don't
  move into the `bf.s`/`bt.s` slots. ~14 control-flow shapes tried; early returns swap req/q (r11/r12). GetImsi
  (0816a908) and GetScid (0816aa1c) are the same template and not started.
- AC75_SetAudioParam (0816ac18, C in out/wip): 6 halfwords, the `d+0xfc` pointer setup against the argument loads
  before `jsr GPhoneJob_GetState`. ~16 declaration orders tried; the 2-argument sibling ResetAudioParam matches.
- AC75_Dial (0816a03c, C in out/wip): 258/1020 off, structure decoded (0x2e4-byte frame buffer, dial-code switch,
  inlined debug helper at case 28, final status switch). The original keeps a zero variable in frame slot 0x2f0 and
  reloads it for several stores (ours folds it), branches separately on `d == 0 || code == 0`, and builds
  `t->f8 != 0` with `negc`.
- AC75_CallForward (0816af44, C in out/wip): 44/190 off; the original loads a zero into r12 at entry for `a->time =
  0`, ours reuses r0 from the GetState `tst` and shifts r11/r12/r13. Zero locals, GetState return types and `else if`
  nesting don't fix it; `register int z asm("r12")` gets 16 off with req/sprintf and the cmd base still swapped.
- AC75_CallWaiting (0816b0c0, C in out/wip): 10/110 off, `d` and `cmd` (d+0x6ac) swap r8/r9. A `cmd` local in several
  positions, a cast parameter, `a->` vs `req->a.` and field types don't fix it; pinning `d` is worse.
- AC75_UrcCeer (0816bab8, C in out/wip): 1 halfword with a tie barrier `__asm__("" : "=r"(r) : "0"(reason))`. The
  original builds `reason` in r3 and copies it to r8 and r5 before GPhoneSrv_SetParam5 (`mov r3,r5`, ours `mov
  r8,r5`). Case bodies are grouped by reason in the order 8,1,11,6,12,7,13,3,10,2,5,4,9. `reason` types, SetParam5
  prototypes, inline helpers, copies and the cse/thread/crossjump/regmove flags don't fix it.
- AC75_UrcCMSError (0816cf54, C in out/wip): 6/48 off, `d` and `status` swap r9/r8. Ternary, if/else temp, `c = 0;
  if (...) c = v;` (closest), declaration orders, an alias for `d`, casts and an explicit return don't fix it.
- AC75_UrcSCFG (0816d488, C in out/wip): 2/250 off, the `*10` product lands in r2 instead of r1 (`sts macl,r1`).
  `*=`, `10*x`, `* 10u`, a temp, statement orders, int/unsigned and an `unsigned char` array don't fix it.
- Hfp_IndCallSetup (0816f4b4, C in out/wip): 2/198 off, sched2 order of the `SetLine(srv, 1, "?", 0, "")` arguments
  (original r6, r5, then r4 = srv). Extern array types, a temp, prototype variants, an inline wrapper and declaration
  permutations don't fix it.
- AC75_HandleLine (0816e034, C in out/wip): structure right; a `static __inline__` response helper taking `ctx = {&p,
  &status}` by value gives the original frame (p@0x368 ... ctx@0x37c, `d` spilled) but registers and the else block
  order are off. `req->code` must be unsigned. The AC75 execute op (0816ec04, ~2 KB) is not started.
- GsmSia_Create (0817fca4, C in out/wip): keeps the constant 12 in r12. The other drivers' Create matched once the
  `this` parameter was copied into a local (`struct X *h = d;`); here that alone isn't enough.
- Hfp_Process (081711d4), Hfp10_Process (08173cc8), N3230_Process (08176184), N6310_Process (08178410) and
  GsmSia_Process (081803c4), C in out/wip; Mds_Process (0817ca1c, ~2.2 KB, three request slots) has no draft (N3230/N6310 have no `h->urc` store): inline Request/ReadLines/HandleLine/FindUrc/
  RunJobs helpers give the frame. Hfp_Process (52 lines) differs in the URC loop (original keeps a pointer plus `r9 =
  r8 + 8`); Hfp10_Process's loop matches with `for (i = 0; (e = &t[i])->prefix != 0 && e->fn != 0; i++)`. Both: the
  original keeps the `ctx = 0` for GPhoneJob_Start in r12 (set in GetCurrent's delay slot) and builds `&status` as
  `mov #20; add r14`; a `ctx` local folds away and pinning it is worse.
- Hfp_Dial (0816fec4, 170/760), Hfp10_Dial (08172b4c, 90/806), N3230_Dial (0817491c, 254/470), GsmSia_Dial (0817e0ec, 3 halfwords with `register int st asm("r13")`:
  the memset size/`number` load order and an `extu.b` from `(st & 0xff) == 3`), Mds_Dial (0817bc08: the original keeps a separate zero
  in r10 for the `h->f588`/`dbg.a` stores, ours reloads `st`'s 0 from its slot) and N6310_Dial (08176e58, 682/770: `d` r9 vs r10,
  `st` spilled where the original keeps it in r13 and spills `req`), C in out/wip: structure decoded (0x2e4 debug frame,
  `*#06*` codes, AT+BLDN/ATD), `number + 5` written inline per strcmp. `d` sits in r9 where the original has r10, the
  param words are copied 8 before 4 (dbg2 before dbg), and a status-4 argument uses `movt r7`. Declaration orders, a
  `d` copy and pinning don't fix it.
- Hfp10_IndCallSetup (0817165c, C in out/wip): 3 halfwords, same SetLine argument order as Hfp_IndCallSetup.
- Hfp10_Poll (08171cc4, C in out/wip): 17/398, two delay slots filled differently (`bt.s end; mov #4,r0` in the
  profile 15 branch, `mov r3,r0` in the profile != 16 `bf.s`). Nested if/else instead of `?:` for the type > 5 test
  brought it from 275; inverted conditions, `goto`, store orders and bitwise forms don't.
- Hfp10_UrcClip (08172740, C in out/wip): the original loads separate `mov #0` for `clip = 0` and the `0, 0` call
  arguments; ours shares one zero in r8 and shifts registers (the same shape matches in Hfp10_UrcCcwa).
- Hfp10_UrcCscs (08173198, C in out/wip): the original keeps a zero in r9 from entry for the QuotedString separator
  and `h->charset = 0`; ours reuses r0 from GPhoneParse_Char. Zero locals and branch inversions don't fix it.
- Mds_CallForward (08179f48, C in out/wip): same zero problem as AC75_CallForward (original `mov #0,r11` at entry
  for `a->time = 0`, ours reuses r0 from the GetState `tst`). Pinned `register int zero asm("r11")` gets 4 halfwords,
  with the tail `d->cmd` in r11 instead of r9.
- Mds_PbDecodeUcs2Ext (081794c8) and Mds_PbDecodeUcs2 (08179590), C in out/wip: control flow right, registers off.
  The Ext decoder keeps the byte in a QI register (`exts.b` for `< 0`/`== 27`, separate `extu.b` before `& 0x7f`);
  ours folds the extu (4 bytes short). The UCS2 decoder uses three inline helpers for the parameter copies, but
  in/out/len/max sit in other registers and the "80" null check is laid out inverted.
- GsmSia_UrcCscs (0817f51c, C in out/wip): 25/118, the original loads a fresh `mov #0,r1` for the QuotedString
  separator in the `bt.s` slot; ours reuses r0 (same as Hfp10_UrcCscs).
- Psc_ReadParam (08180ad0, C in out/wip): 4 halfwords, only the case-4 strcpy address register/scheduling (as
  AC75_GetParam).
- Psc_IndChanged (08180c34, C in out/wip): case 5 (`Psc_SendParam(d, 21)`) is merged into the shared tail call where
  the original keeps its own epilogue. Case-group orders, callee int/void and explicit returns don't fix it.
- Psc_CpbsPollDone (08181178) and Psc_PbRead (081829fc), C in out/wip: register choice only (`d`/`&d->seq` swap
  r2/r3; req/d/`&req->pb`/`&d->seq` in r8-r11 in another order). Declaration permutations don't fix them.
- 08183074 (Psc SMS read, AT+CMGR) and 081833f0 (SMS get storage): matched once but the C was lost to a file name
  clash; redo from the Psc_SmsList/Psc_SmsListPeek siblings.
- SieHfp_UrcCpin (08189f54, C in out/wip): the `add #-8,r15` of the SMS-type-1 call sits at the branch site in the
  original (`bf L; add #-8,r15; bra X`), ours schedules it into the call block. `==`/`!=` swaps, a goto to a shared
  call and a `cmds` variable don't move it.
- SieHfp_UrcSdbr (08189d14, C in out/wip): `default: e.type = 0` reuses the known-zero result of
  `GPhoneParse_Char(p, status, '(')` (one more spill slot, two delay slots change); the original loads a fresh
  `mov #0,r1`. Return types, casts, `> 0`, a saved result and an early `e.type = 0` don't fix it.
- Psc_UrcCscs (081854ac, C in out/wip): 2 halfwords, the else branch's `GPhoneParse_QuotedString(..., 0)` reuses r0
  (known 0 after `tst r0,r0`) where the original loads `mov #0,r1`. Same family as GsmSia_UrcCscs and SieHfp_UrcSdbr;
  callee return types, casts, `!!`, loop forms don't fix it.
- Psc_UrcPpbl (081855d4, C in out/wip): 16 halfwords, prologue order only: the original loads the memset address into
  r9 before computing and spilling `slot = d+0x94`. Pointer temps for the buffer inits got it from 213 to 16.
- Psc_FrameReset (08185c48, C in out/wip): scheduling only; the original computes the memset pointer `d+0x7c8` before
  the six long stores and loads 0x7c8 ahead of 0xffc. `d->pending = d->sync = 0` fixed the zero register; statement
  permutations, a frame-pointer local and a sub-struct don't fix the rest.
- Psc_FrameRead (08185da0, C in out/wip): 8 halfwords, the original loads `d->len` (0x1028) twice (range test and
  `len - 2`), ours CSEs it.
- Psc_FrameSend (08186868, C in out/wip): 6 halfwords, the original loads `f[1]` into r2 then `extu.b r2,r6`, ours
  loads straight into r6.
- Psc_SendMsg (08186a24, C in out/wip): register allocation only (d/f/len/send/type in r13..r9 in the original, one
  off in ours). `ret`/`p` as plain spilled locals and a separate `send = 1; break;` per case got the structure.
- Psc frame dispatcher 08185ec8 (2.2 KB), 08186c68, 08186d7c, 08186f6c, 081874d8 (Psc create): not attempted.
- SieHfp_Dial (08188d78, C in out/wip): register allocation only, like the other drivers' Dial: the original keeps
  `st` in r13, `d` in r10 and spills `req` to r14+0x324; ours spills `st` and keeps `req` in r13. Psc_Dial's shape
  (which matched) is the template; declaration permutations not finished.
- SieHfp_InitSeqDone (081883c8, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_UrcCpin. Needed so far: `while (cmds[i] && strncmp(cmds[i], s_cnmi, 7) != 0) i++;`, an int-declared
  GPhoneInd_QueryCIND and an unsigned `type`.
- SieHfp_AbortReq (08188bac, C in out/wip): same unsolved zero-register pattern as AC75_AbortReq.
- Psc_Process (0818778c, 2.4 KB): not attempted; the six sibling `*_Process` drafts in out/wip are the template.
- Hfp15_InitSeqDone (0818b5c4, C in out/wip): the `type == 1` call's `add #-8,r15` placement, same as
  SieHfp_InitSeqDone and SieHfp_UrcCpin.
- Hfp15_Dial (0818be24, C in out/wip): 92/744 halfwords, the Dial family's register allocation; `register int st
  asm ("r13") = 0`, inline param sending, int-returning memset and the second param word copied first got it there.
- Hfp15_Process (0818dbfc) and SieHfp_Process (0818af50, not started), C/template in out/wip: the Process family.
- MotV3Hfp_Process (08190394, C in out/wip): the Process family's leftovers: the `GPhoneJob_Start` zero (original
  `mov #0,r12` in GetCurrent's delay slot, ours reuses r0), `&status` as `mov #20,r6; add r14,r6`, one unfilled
  `bt.s`. The req.code 9/10 order is solved (`if (code != 9) {if (code == 10 && lineId == 0) ...} else ...`).
- MotV3Hfp_StartReq (0818eb78, C in out/wip): the Dial family: the original keeps `ret` in r13 and spills `req` to
  r14+0x324 (frame 0x328); ours spills `ret` (frame 0x324). Per-branch `ret = 3` is closest; all 24 orders of four
  declarations, a local copy of `h` and inline `cmd + 5` don't fix it.
- Mot_Poll (08190c10, C in out/wip): 1 halfword: the first loop's `i` is loaded from flag's frame slot
  (`mov.l @(12,r14),r8`), ours `mov #0,r8`. Declaration order is from a 720-way permutation; `for (i = flag`, `flag = 0`
  placements and the parameter copy don't fix it.
- Mot_Dial (08191118, C in out/wip): the Dial family (d in r10, st in r13, req spilled to 0x324).
- Mot_Process (08192be0, C in out/wip): `&status` as `mov #20,r6; add r14,r6` is fixed by moving the
  job-state/switch/FUN_081a5e30 part of the line handler into a `static __inline__` helper taking `char **line, int
  *status` (should carry over to the other `*_Process` drafts). Left: the `GPhoneJob_Start` zero (`mov #0,r12` in
  GetCurrent's delay slot, ours reuses r0) and one `bt` vs `bt.s`.
- MotHfp15_UrcCscs (081952e4, C in out/wip): zero register only: the original sets `mov #0,r9` in the prologue for
  the `sep` stack argument and `charset = 0`, ours reuses r0 (GPhoneParse_Char's zero). Same as Psc/GsmSia_UrcCscs.
- MotHfp15_UrcClcc (081949c8, C in out/wip): 10 halfwords, r8/r9 swapped for `&type`/`&id` from +0x2ae. A pointer
  for the second buffer and `if ((pnumber == 0) <= 0)` fixed the rest; 720 declaration orders don't fix the swap.
- MotHfp15_Process (081960fc), C in out/wip: the Process family (GPhoneJob_Start zero, one `bt.s`).
- MotHfp15_Dial (08193e60) and Hfp10Clcc_Dial (081973d8), C in out/wip: the Dial family, `d`/`number` swapped
  between r9 and r10. Pinning `number` to r9 halves the diff but moves `st`/`req`.
- MotHfp15_Poll (08193400, 1.5 KB): not attempted.
- Hfp10Clcc_Poll (08196ac0, C in out/wip): 8 halfwords: the `ret`/`flag` frame stores (and `mov #100`) come after the
  `h->pollCpas = 1` store in the original, before it in ours, in three branches. Statement orders, flag types,
  volatile and the parameter copy don't fix it; `unsigned active`, `(state != 0) & !busy` and statement-form
  `calls = 0; lines = 0;` got the rest.
- Iphone_IndCallSetup (08199860, C in out/wip): 2 halfwords: in the B SetLine block the original loads `"?"` into r6
  before `h->srv` into r4, ours after. A `g = h` copy and separate string symbols don't move it; the triple
  else-if busy form is needed to get this close.
- Iphone_IndLineId (08199bd8, C in out/wip): 2 halfwords, prologue order of `mov r7,r0` and `mov r4,r8`. Switch,
  if/else forms, passing `v` through and two separate ifs don't move it.
- Iphone_UrcClip (0819afd8, C in out/wip): the original stores `clip = 0` from its own `mov #0,r1` before the charset
  load; ours shares one zero (r2) with the call arguments, like Hfp10_UrcClip. Switch and a `g = h` copy don't fix it.
- MD5Transform (08231760, C in out/wip): Colin Plumb's MD5 (byteReverse/Init/Update/Final match), same size and
  instructions but other registers and spill slots; the original keeps `-21` in r7 from the top and c/d in r11/r12.
  `register` or not, declaration order, MD5STEP operand order and an RFC-style ROTATE_LEFT don't move it.
- RcssSwDl_Read (08100530, C in out/wip): 2 halfwords longer, only the `process` callback's arguments differ. The
  original loads `rxLen` as `mov r8,r0; mov.l @(r0,r1),r6` with 0x92ec in r1 (constant kept in a pseudo); ours folds
  it to `@(r0,r8)`. A local function pointer, a `struct RcssSwDl *` local, casts and a nested rx struct don't move it.
- RemoteCtrl_EvntTestServiceReq (080ffe40, C in out/wip): 47/200 off, only registers: the original has `c` in r8,
  `msg` in r9, `failed` in r10 and the GCFStruct_GetString address/`gcf` in r11; ours swaps both pairs. All 720
  declaration orders and the cse path-following flags leave it.
- sRemoteCtrl_CallClose (080fe078, C in out/wip): 2/344 off, one store pair after GRemote_Close: the original stores
  `readCallName` (+0x2c) before `pos` (+0x5a4); ours swaps them. All 24 orders of the four stores, int, pointer and
  nested-struct types for both fields don't move it (the second pair, `cur`/`m`, needed different types).
- sRcCtrl_SysCallSwdlReqCallback (08102f80, C in out/wip): 24/210 off. The original has `failed` in r10 and `msg` in
  r11 (ours swaps them) and zeroes the four stack locals in the order resp, remote, instance, mode. All 720
  declaration orders and explicit init statements leave it; its sibling at 08102e7c matched first try. Its twin
  sRcCtrl_SysCallSwitchAudioCallback matched with the same C (resp field typed apart from msgMgr, `remote` declared
  second); here those fix the scheduling but not the swap.
- btser_listen (0820c1ec): the original reads the server channel byte through the first `&btser_flag` register before
  loading the registration's address and reloads the address for the SDP channel byte; ours keeps `&btser_flag` in r10
  across the calls. All 24 orders of the registration stores leave it there.
- btport_create (0820b774): the original stores 0x18/0x1c right after 0x10/0x14 (all through r0) before loading 0xe4;
  every order of the field stores (720 tried, writes through `*pp`) puts them elsewhere.
- cvc_parseHex (08200e38, 3 instructions): `for (;;) { if (!isHex(*s)) break; v = (v << 4) + hexValue(*s); s++; }`
  with an inlined digit search gets the registers (`s` r8, `v` r9) but increments after the search; `*s++` in the
  argument gives the original's `mov.b @r8+` and swaps the two registers.
- io_nextComponent (081d7fe4): the loop's entry test (`tst r1; bra L`) jumps onto the bottom test's branch (`L: bf
  loop`) and tests a different register than the bottom test (`tst r0`), so the entry check is on a different
  expression than the loop condition and cross-jumping merged the two `bf`. Not yet reproduced. The `*buf = 0` and
  `ret = path` exit blocks sit between the entry `bra` and the loop body (loop.c moves exit blocks to a barrier
  outside the loop), the loop's `c` shares r0 with the return value, and the entry tests a separately loaded `*path`
  in r1. `if (*path) do { ... return path; ... } while (c); return 0;` gets the registers (18 of 26) but keeps the
  exit blocks inline; `while (c)` and `while (*path)` forms with returns or `ret`/`break` are 20 to 22 off.
- sPB_PhoneGetSimStateV2_respDataDecompFunc (08059458, no draft kept: sDD_DAClose_respDataDecompFunc.c's shape with a
  second pair) and its shape siblings 0808490c, 08084ac4, 08095ea0, 08096054 (two identifier-enum pairs, second under
  `result == 1`): register allocation only (pResp r8, ret r9, gcf r10 in the original; ours gives gcf r8, pResp r9,
  ret r10). Declaration order, typed or void* params and the busy-register pair have no effect.
- OPPCLIENT_callConnectCb (081c7194): ours spills `ret` (frame 72, not 68); the original keeps `ret` in r13 and
  spills `value` and `sent` at 60/64. Separate `else if`s and an `||` condition don't change it.
- callOppCloseCb (081c5840): ours cross-jumps the append-failure SendError tail into the `inst == 0` reset-failed
  block, which the original keeps separate.
- opp_handlePullstartEvent (081c59e0): `inst` and `pull` swap r9/r10. A `void *` parameter copy, a nested `if`,
  statement order and an inline free helper don't change it.
- callFbusReadAbortCb (081c9c38): CSE keeps the checkGcfHeaderContent zero in r13, and the `value`/`ret` register
  roles differ. Dropping the fail-path `value` assignment makes it worse.
- DA_vcExport_Key_ROLE (080becb4, C in out/wip) and its siblings KEY, NICKNAME, LOGO, TITLE, URL, EMAIL, LABEL,
  FNAME, PHOTO: `self` and `pData` swap r9/r10 (ours: self 10 refs over 102 insns, pData 5 over 43; the original
  favours pData). The original also computes `p + 0x413c` after the memset and sets `mov #1,r8` elsewhere. A preset
  `ret`, declaration orders, a copied `inst`, buffer/param placement and extra `asm` uses of pData don't flip them.
- DA_vcExport_Encode_strcat (080be534, C in out/wip): the original spills `ret` and `max` to frame slots and saves
  r12/r13 without using them. `volatile` ret/max gives the frame but not the r12/r13 saves, and swaps dst/src.
- AppleIphone 0819c6cc (GetJobDelay/Poll shape, 600 bytes) and AppleIphone_UrcClcc (0819d840, 924 bytes) are far
  from the sibling drivers' C; 0819e004 is the UrcCscs zero-register family and 0819cd3c the Dial family above.
- Ecall_Create (081a0d58, 5 halfwords, C in out/wip): only the `*cmds` argument of the first GPhoneJob_Start; the
  original loads the init-command table into r1 and Ecall_InitStep into r2, ours the reverse. `*h->cmds`,
  `Ecall_InitCmds[0]`, an assignment inside the argument, an inline start helper and other pointer types give the
  same. Ecall's Dial (0819fabc) and UrcClcc (081a05b4) are the parked families above, not started.
- GPhoneCall_Hangup (081a225c, 15 halfwords, C in out/wip): register rotation only (the original has the base
  `c + 64` in r10, `cmd` in r11 and `status` in r12; ours r11, r12, r10). Gotos into the switch, a `default`
  that jumps to the shared fail call and a `cmd = 0` inside the outer `if` don't change it.
- GPhoneCpin_Start (081a30a0, C in out/wip) and GPhoneDtmf_Send (081a56c0, C in out/wip): the original keeps the
  zero stored to `c->cmd[0]` / `d->idx` in a callee-saved register loaded in the prologue; ours reuses r0, known
  to be zero after the GPhoneJob_GetState test. A zero-initialised local (char or int, reassigned or not), a
  `cmd` pointer and an `if` around the whole body don't reproduce it. In GPhoneCpin_Start the extra pseudo also
  spills `delay` to the frame.
- GPhoneCpin_Parse (081a31b0, 15 halfwords, C in out/wip): `status` and the `c + 64` base / Parse_Literal pointer
  swap r10/r11. Status and the function pointer tie on priority (5 refs over 52 insns) and the lower pseudo
  number wins; a `feat` local fixes the registers but caches `c->feat`. Condition forms, a switch, statement
  order and a typed function-pointer local don't help.
- GPhoneDtmf_Step (081a5774, 6 halfwords, C in out/wip): only the GPhoneJob_Start argument order; the original
  loads `d->job` and `d->delay` before the stack-argument stores, ours after. Local copies don't change it.
- GPhoneLock_Set (081a62c4, 25 halfwords, C in out/wip): `req` and the strcat pointer swap r12/r13, and the
  epilogue orders `add #60,r14` and `mov r9,r0` the other way.
- GPhoneCbc_Parse (081a698c, 1 halfword, C in out/wip): the `level` default of 0 is loaded from `ret`'s frame slot
  in the original; ours loads `info->valid`, which is the only form that also gets the registers right
  (`line`/`info` r11/r10). `ret`, a literal 0, a ternary and an `info->level = 0` prefix all swap the registers.
  `level` has to be `unsigned long` for the store to sink below the `*status` load.
- GPhoneSms_Init (081a6a84, 3 halfwords, C in out/wip): the original loads `#64,r0` for the `mode` stack argument
  before `r2 = s + 64`; ours after. Store order, a `memcpy` for the task list and a task-list pointer don't move it.
- GPhoneSms_SetCenter (081a6c08, C in out/wip): the original keeps the zero for `s->err` in r10 from the prologue
  and loads `req->buf.buf` before the `num` initialiser; ours reuses the GPhoneJob_GetState result. Its `num[81]
  = ""` initialiser is the unit's `.rodata` at 0835ab94 (81 bytes).
- GPhoneSms_ParseList (081a6e04, C in out/wip): CSE reuses the folded `code != 57 && code != 55` value (known
  zero) for `e->alpha[0] = 0`, keeping it in r11 and shifting `line`/`s` to r12/r13; the original stores a fresh
  0 and tests with `tst r1,r2`. The `idx * 128` stride is `mulu.w`, which needs an `unsigned short` size local.
- GPhoneSms_ParseRead (081a6f0c, C in out/wip): the original adds the `length` offset 124 from a `mov.w`
  constant (also in GPhoneSms_ParseList); ours uses `add #124`, and everything after it shifts. An `unsigned short`
  offset local is folded back to the immediate. With a `struct GPhoneBuf *b = &r->buf` base the code before it matches.
- GPhoneSms_DeleteStep (081a75a8, C in out/wip): the original keeps a zero in r11 from the prologue for `s->f2b4 = 0`
  and spills `status` to the frame; ours merges the zero into `status` (known zero there) and keeps it in r11. The
  same class as GPhoneCpin_Start; a zero local doesn't help.
- GPhoneSms_Delete (081a7910, 19 halfwords, C in out/wip): the prologue zero in r9 that the original stores to
  `err`/`f18`/`f08`/`unexpected` only survives CSE in ours when `s->f14 = zero` uses it too; then `zero` and `req`
  swap r9/r10 and `f14` takes the zero instead of the known-zero `f08`. All 96 combinations of `zero`/0 at the
  store sites, `f14 = s->f08` and the declaration order were tried. The other GPhoneSms request handlers
  (081a7a18-081a8690) start with the same prologue zero.
- BssGap_DeInit (081a94e0, C in out/wip/BssGap_DeInit.c): only the register choice; `ret` gets r12 and `h` r11
  where the original has them the other way round. A `struct Svc **p = h` copy, the declaration order, an `if (h)`
  nest, `void **h`, a second loop counter and `svc_running = ret` don't change it.
- BssGap_ExecDeviceSearchS1 (081ad6f8, 2 halfwords, C in out/wip/BssGap_DeviceSearchS1.c): the original stores
  `msg.c = 0` before `add r8,r1` for the `g->inqA` address; ours after. Loading `inqA`/`inqB` into temps first gets
  this close; no order of the eight statements matches.
- BssGap_CallLinkPolicySetCB (081acb20, 12 halfwords, C in out/wip/BssGap_LinkPolicySet.c): only the schedule
  around the inlined ExecLinkPolicySet. The original stores `f20` before loading the register-passed `inHold` and
  `inSniff` copies and loads `inMss` ahead of the `msg` zeroing; ours loads them first. `f20` set in the caller or in
  Exec before or after the zeroing, and `bssgap.` instead of `g->` don't change it.
- BSS_timerCb (081a90cc, 15 halfwords, C in out/wip): only the schedule. The original fills the `bt.s` slot with
  `mov r15,r14` and copies `t` to r8 after the GPhoneJob address load; ours puts `mov r5,r8` in the slot. Store
  order, a `struct BssMsg *` local, an inverted test and the operand order of `||` don't change it.
- BssHfp_WT_CB_ConnectSCO (081b6e1c, 2 halfwords; also DisconnectSCO 081b6eb0, BssSppcrd 081c2f88/081c301c, BssBths
  081c40e0/081c4174, C generator in out/wip/h2b-wtsco.py): only the first two insns after the null test. The
  original loads the `0x118` slot stride before `inst->id`; ours loads `id` first (sched2 tie, `id` has the lower
  LUID). All orders of the self/id/type/slots/io statements, both aliasing modes, five index spellings, `unsigned` and
  `long` ids and inline slot helpers tried. BssHfp_WT_CB_Connect/Disconnect (081b6cc4/081b6d70) have the same
  problem with the `mov r2,r9` copy of `inst` (2 halfwords).
- fbus_handleBtRx (081c9814): the original tests `type == 0` and `type == 1` separately where ours folds them into
  one unsigned `<= 1`; `||`, a two-case `switch` and duplicated if/else-if bodies (not cross-jumped) don't keep
  both. `more` is `1 - (count + 2 >= max)` (subc) in the original and `movt` of `<` in ours; `!`, a ternary and
  `1 -` forms don't change it. inst is r11 there and r10 here.
- BssBths__WT_CB_ChangeMode (081c4574, 6 halfwords): the `io` load sits in the `_io_write` delay slot in the
  original and ahead of the `msg.a` store in ours; reading `id` first and ordering `msg.b`, the `io`/slot lookup
  and `msg.a` other ways don't move it.
- BssBths__WT_CB_SetSniffModeParams (081c44ac): the original reaches every field through the `inst + 0xbc` base
  (r9) and lets `inst` die in r2; ours keeps `inst` in r11 and addresses `sniffResp` at 240 via `@(r0,r11)` after
  the branches. A single call with a `?:` value and dropping `-fno-gcse` don't fix it.
- callOppOpenCb (081c5160, C in out/wip/h3b, 4 halfwords): the original copies the free instance's address to r8
  before the `config.ctx` store and stores `inst->id` before `config.callback`; ours stores ctx and callback first
  and copies later. All orders of the ctx/id/callback/inst statements, indexing the array instead of `inst` and a
  cast callback don't change it.
- VCard_DAOpen_Call (0804e588, C in out/wip/pssl3, 10 halfwords): with a BLKmode `resp` the registers match; sched2
  stores `req.commInstName` before loading `v->owner` where the original loads first. All 720 orders of the six
  req/resp stores, chained owner stores and other field types don't change it. Its compose function 0804e6ec matches
  (in the same draft).
- VCard_DAClose_Call (0804ea28, C in out/wip/pssl3, 13 halfwords): `ret` and the `v->daName` pointer swap r11/r12; a
  local for the name pointer, declaration order and `if (v != 0)` nesting don't change it.
- Unidb_GetTable (080b4738, C in out/wip/pssl3/Unidb_GetTable.c, 4 halfwords): the original fills the last
  `bf.s` with the `sql` argument move; ours puts `add #-8,r15` first and leaves the slot empty. Parameter types, an
  `rc` temporary and cast arguments don't change it.
- DCtrl_GcfMsgMgr_Event_ServiceConnectCB (080b589c, C in out/wip/pssl3, 81 halfwords): crossjumping keeps the
  `hasHandle` error call as the shared one and merges the `notFound` info call with the final error; the original
  keeps the last check's error (`alreadyOpen`) and a separate tail for the final error. Its ServiceDisconnectCB
  sibling with the same shape but no info call in the chain matches. Nesting the last two checks either way doesn't
  fix it.
- DCtrl_SendData_Call (080b5c9c, C in out/wip/pssl3, 3 halfwords): sched2 stores `resp` after loading the router
  and compose-function pointers for SysCallMgr_InitSysCallRespData where the original stores it first. All 24
  declaration orders, `resp = 0`/`resp = ret`, the store order with `req` and where the `d` use goes don't move it.
- sDA_BssOppWrite_callDataComposeFunc (080bbde8, C in out/wip/pssl3, 57 halfwords): register allocation only; the
  `ret`, first-list and second-list locals rotate through r9/r10/r11 against the original.
- sDA_Expand_PDIProperty_ParamList (080bc568, C in out/wip/pssl3): the `@(12,r5)` null check loads into r0 and
  the error branch gets the `-1` constant early; the original loads into r1 and sets `ret = 1` in the slot.
- RingBuf_Write (08051bb8, 456 bytes): not started; the original keeps `ret`, the read offset and both parameters
  in frame slots.
- fbus_handleAppTx (081c95bc, C in out/wip/h3b, 3 halfwords): the original loads the codec name into r5 and copies
  it to r8 for the second encode; ours loads it straight into r8. An inline name helper (unsigned or int index), a
  `?:`, the assignment inside the first call, other declaration orders and block scope don't change it.
- OPPCLIENT_callback (081c7498, C in out/wip/h3b with its `oppclient_event` struct, 2 halfwords): the original
  sets the return `1` in r0 before copying `inst` to r8 in the prologue; ours copies first. Needs the case-3 body
  in an inline helper and the cases in 1, 2, 3, 9, 10, 4, 5 order. A `ret` variable, `||` or two `if`s, a
  `void *ctx` parameter and other helper signatures don't move it.
- obex_connect (081e62d8, C in out/wip/h3c): the original keeps `cfg->mode` twice (the raw `mov.b` in r9, its `extu.b`
  in r8, six callee-saved registers) and ands the raw byte with `obex_defaultMode()`; return and mode types and
  nested forms keep one register.
- 081e5da8 and its server twin 081e5e3c (obex client/server remove, unregister + `dl_unlink`): not tried; the
  original tests constants at run time (`mov #1,r2; tst r2,r2; negc`), probably from macros or an inlined helper.
- obex_linkInit (081e7a44, 7 halfwords, C in out/wip/h3c): the original stores f4, f0 = 0 before f8 = obex_l2Event and
  f18 = 0 ahead of the bt_regAdd call; every statement order, a shared zero, chained assignment and an inline init
  helper schedule f8/f18 first.
- bt_ldevRemove (081ef7b0, 3 halfwords, C in out/wip/h3c): the original stores ev.dev before ev.code and loads reg->cb
  after both; ours stores code, loads cb, then dev, in every statement order, with an inline notify helper and with
  other field types.
- bt_regAuthOn/bt_regAuthOff (081f0ca0, 081f0cfc, C in out/wip/h3c): the original addresses bt_glob.f20d8/f20dc as
  base literal + mov.w 0x20d8 add then @r2 and @(4,r2), and keeps ret in r0 with no tail call; direct fields, a g
  pointer, a cast sub-struct pointer and an inline helper give a sym+K literal or @(r0,rn) indexing.
- bt_chValid (081f6cce, 4 halfwords, C in out/wip/h3c): the original computes `f51 <= 6` as `mov r1,r0; cmp/hi; subc
  r1,r0; add #1`; `ret = 1; if (f51 > 6) ret = 0;` gives `subc r1,r1; not; and #1`, other expressions give extu.b +
  cmp/hs + movt.
- bt_pinOpAlloc (081f2b64, C in out/wip/h3c): the original walks a busy-byte pointer and a separate byte offset
  (returns base + off) next to the index; index, pointer, do-while and break forms keep one induction variable.
- bt_scoAlloc (081f1768, 8 halfwords, C in out/wip/h3c): with separate externs for st/handle (d_083d6efc), f26 and
  sco1 the original keeps the st pointer in r3 and forms handle's address late (`mov r3,r1; add #2,r1`); ours adds to
  r3 in place; statement orders and early-return forms are further off.
- tto_checkclients (08235ea0, C in out/wip/h3c): the original computes the mode-transition flag as `r11 = 1; if (cur
  mode == new mode) r11 = (cur_flags != new_flags)` with `mov #-1; negc`, the 1 set after the first compare; `trans =
  1; if (==) trans = flags != flags;` gets all but that `mov #1,r11` placement (6 halfwords), `||`, ternary and
  if/else forms are further off.
- tti_canon (082395a0, C in out/wip/h3c): logic is right; the original keeps dev in r10/nbytes in r9 (ours r9/r13) and
  keeps the two `*done = 1; goto out` blocks (cbuf non-empty, tti_edit non-zero) separate where ours cross-jumps them;
  else/goto/return and min forms tried.
- pmd_activate (0823acc0, libpm, C in out/wip/h3c): `PM_POWER_MODE`, `pm_valid_hdl`/`pm_setmode` and the pulse path
  with an `ev = &pmd->event` pointer match apart from pmd and mode swapping r8/r9 and the pm_setmode result test
  (`bf.s` to EAGAIN, EINPROGRESS fallthrough) that the if form cross-jumps with the pulse tail and the ternary turns
  around
- bt_bufPeek (08212b58, C in out/wip/h3c): `*n = MIN(*n, MIN((unsigned short)(end - rd), b->n))` is the logic, but the
  original evaluates the inner MIN twice (the compare uses the raw `end - rd`, the else arm reloads every field) and
  is 37 halfwords against our 24; cast, macro, inline and volatile forms tried
- btio_devConnect (0820e934, 7 halfwords, C in out/wip/h3c): the original loads the zero for lnk.f0/f4 into r12 before
  saving r14 and stores both before the `add r1,r4`/`add #16,r1` argument setup; every store order and a chained
  assignment schedule them later
- btio_devCtl (0820e578, C in out/wip/h3c): a switch on r->op with n address-taken for btio_devPut gets the unsigned
  `cmp/hs` case tree but stores n and loads the -1 later; the original preloads -1 into r2 and r0 before the saves and
  shares the `mov.l @r14` tail. If chains are further off (74 of 90)
- obsrv_getResp (0820fde8, C in out/wip/h3c): the `(len != 0) & (buf == 0)` test and block layout match with a ret
  variable and `goto out`, but ret lands in r3 with a `mov r3,r0` at the exit where the original loads every status
  straight into r0 in the delay slots; early returns move the 3 path out of line
- obsrv_putStart (0820fd38, C in out/wip/h3c): the original clamps len with a branch on a copy in r7 and clears get.f4
  through `mov.w #0x240` + `mov.l r1,@(r0,r8)`; ours turns the clamp into `neg`/`and`, reuses the get base and
  allocates an extra callee-saved register
- crdser_listen (082121f8, C in out/wip/h3c): logic and block order match; the original keeps &crdser_flag and then
  &crdser_secReg in r8 with ret in r11, ours gives the flag address its own register (r11, ret in r12, one more save)
- obapp_srvRemove (08223900, C in out/wip/h3c): with ret = 0 before the init test and `ret = 11`/`ret = 0` ahead of
  the f24 and used tests, all that differs is the delay slot after the `e->h[i] != p` compare: ours fills it with `add
  #100,r1` on the loaded slot value, the original leaves the branch unfilled and reads f24 through p (r8)
- btser_event (0820c3c8, C in out/wip/h3c; crdser_event 082123b4 is the same code): the case dispatch matches with
  separate case 51/52 bodies, `ev->link` re-read per access and the shared `uev.code = 3` failure blocks, but in case 7
  the original loads s->dev through an `s + 124` base in r8 that the failure join reuses, and in case 50 it reloads
  ev->link after every store to the SDP record; ours keeps the link pointer and loads dev through a temporary (129 of
  180 halfwords differ)
- pstore_save_state (08239a80, io-char, C in out/wip/h3c): logic and strings match; the original keeps dev in r10, the
  split `dev + 0x1fc` power base in r9 (used from the first pschar test on) and n in r8, ours tests pschar through
  `@(r0,r9)` with 0x218 and allocates dev r9, base r8, n r10
- btpc_portEvent (0820dc7c, C in out/wip/h3c; btser_portEvent 0820c600 and crdser_portEvent 0821264c are the same code
  with sniff setup): control flow and case layout match; the original holds ev/s/dev/info in r11/r12/r9/r10, ours
  s/dev/info in r10/r12/r9, and all declaration orders and block-scoped locals give the same 74 of 184 halfwords
- obsrv_pullVcard (0820fbb4, C in out/wip/h3c): only the 8-byte reversed copy loop differs; original recomputes info - i
  + 16 each pass, ours strength-reduces the source to a decrementing pointer; tried pointer, cast, int-index and
  do-while forms
- obex_srvClose (08223c38, C in out/wip/h3c; returns int, obsrv.h declares char for obsrv_close): 8 halfwords; the
  original fills the n>1 branch's delay slot with the disconnect call's mov r9,r4, ours schedules that after the pool
  load and leaves bf without slot
- obex_srvAddHeader (08223d24, C in out/wip/h3c, needs out/wip/h3c/obapp_hdr.diff): best 66 of 114 with ret=0 init, goto
  fail and the || chain; the original re-sets ret=0 in the (len&1) and room-check delay slots and puts the store block
  ahead of the slot loop
- sdp_attrMark (081f9304, C in out/wip/h3c): hl/len as a stack struct gets the frame right; the original keeps c in r4
  and id in r8, ours swaps them
- obex_serverRegister (081e651c, C in out/wip/h3c): stores, calls and the container pointer match; the original returns
  every result in r0 directly (mov #1,r0 in the delay slot), ours routes the sink-register result through a copy (mov
  r0,r3); early returns, nested ifs and goto-out shapes tried
- bt_utf16ToUtf8 (082128f8, C in out/wip/h3c): 4 halfwords; in the surrogate code point the original shifts (in[2] & 3)
  before or-ing the in[1] term and widens in[3] into r0, ours swaps the shift and the or and uses r1; all 24 term
  orders, casts and *256 tried
- obex_srvSendDone (081e35d4, C in out/wip/h3c): the 2/3 test needs goto form (|| and switch fold to a range check); the
  original re-reads o->f2ad from memory after the f2a0/f124 stores, ours forwards the stored f2a4 value
  (reading f124 through a pointer brings the reload back but changes the register allocation)
- obex_srvSend (081e33e4, 6 halfwords): with `kind` passed as `int` the stores of f2a0, f2a2, f2ac, f298, f2a4, f2ad
  and f2b0 match in content, but sched2 interleaves the shared `#2` and the `f298` store differently; all 5040 store
  orders tried (with an `unsigned char kind`, 7 halfwords at best).
- irmc_ctl (081de450, C in out/wip/h3c): 12 halfwords, scheduling only; the original copies r to r2 in the switch
  range-check delay slot (ours in the prologue) and stores the stacked 0 argument of case 4 after the r6/r7 loads
- sPB_PhoneReadPbProperty_callDataComposeFunc (08058a10, C in out/wip/pssl5): the original keeps two copies of pData
  (r8 for the early owner loads, r11 for the last error arm) and fills the first `bf.s` slot with `ret = 2`; its DD
  sibling (one copy, unused r11 save) matches with the busy pair. A cast of pData in the last arm and an asm-made copy
  don't separate them.
- sDD_DAFlowControl_CallDataComposeFunc (08089388) and sVCardDyn_DAFlowControl_CallDataComposeFunc (0809fe90), C in
  out/wip/pssl5, 9 halfwords: `ret` and the GCF pointer swap r9/r10 (the original gives `ret` r9). The
  BssFbusOpen/ReadPbProperty compose shape with the busy pair; declaration orders, a typed parameter, a `gcf` local,
  `!= 0` and a pinned `ret` tried.
- pmd_attach (0823ada0, libpm, C in out/wip/h3d): 14 halfwords; the event parameter and the alloca temporary swap
  r10/r11. An fd local, unsigned len, `!` forms, memcpy, a char * for the alloca and the flag forms tried.
- sdps_rxPdu (081f9d80, C in out/wip/h3d; len is unsigned short): all matches except that the original loads `mov
  #20,r12` early and builds `conn + 20 + 33` with `add r8,r12; add #33`, where ours folds it to +53; header-variable
  forms tried.
- obsrv_pullPhonebook (0820f934, C in out/wip/h3d): the same unreduced `info[16 - i]` copy loop as obsrv_pullVcard; a
  goto loop gives the unreduced shape but leaves the `#7` constant unhoisted.
- obex_schedule (081e6074, C in out/wip/h3d): 39 halfwords; the round-robin over the client/server lists matches in
  logic, but next lands in r6 where the original has r3, which blocks the original's crossjumping.
- obex_serverEvent (081e66b8, C in out/wip/h3d, needs obexreg.h fb0 split as `unsigned short fb0; unsigned char fb2`):
  12 halfwords; only the obex_sendData address is loaded early into r0 where the original loads it late into r1. The
  client twin 081e68d8 has the same shape.
- sdps_l2Event (081f9f14, C in out/wip/h3d, needs out/wip/h3d/sdps_btstack.diff): the switch logic matches; the
  original gives case 1's bt_l2Respond sibcall its own epilogue and shares only the rxPdu/SendErr tail, while ours
  crossjumps Respond into the shared tail. An int return with `return bt_l2Respond(...)` gets 45 of 152 but leaves
  the other cases' calls as jsr. return/break, int/char and `else if` forms tried.
- bt_hciCoreEvent (081ed320, C in out/wip/h3d): 2 halfwords; in the command-complete case the original stores e.op
  before the `add #10` that walks the buffer to the status byte, ours adds first. Needs e.data typed `struct dl *` (an
  aliasing pointer type) to keep the data store ahead of the hq load and a `h = &bt_glob.hq[0]` set before the
  bt_hciCmdSt store; pointer-walking, field order and type variants tried.
- bt_hciConnRequest (081ee1b4, C in out/wip/h3d): 3 halfwords; in the reject block the original puts the
  bt_connRejBusy address in r2 and the 13 in r1, ours swaps them. A char/array/volatile/bt_glob-offset busy, a struct
  around bt_connRej, a shared `n` tail and inlining the reject block into the SCO branch tried.
- a2dp_srcInit (082047a8, C in out/wip/a2dp_srcInit.c): a2dp_sinkInit's C with the encoder's sizes (buffers of f1c,
  q4 pool f20 x 2*f1c, q4.semB/q5.semA counted from f20, baseRate zeroed) gives the right code apart from
  register allocation: the original gives the helper's zero r9 and the d copy r10 (ours r10/r9), d r11 and malloc
  r12, keeps the `d + 0xd3c` base of outL/outR/running in r13 and spills the 0xc3c and 0xbfc bases, so MutexInit's
  address stays in r13. Ours spills 0xd3c and keeps 0xc3c. Writing the malloc result through a local moves the
  0xd3c base after the call as in the original; zero-store orders, `running` and `baseRate` at every position,
  the pool callocs outside the helper, `int`/`unsigned` loop counters, declaration orders, a ternary or switch for
  outMode, while/do rate loops, the buffer block as its own helper (void, int, inline, per-buffer) and a malloc
  wrapper tried. As a diagnosis only, `--param max-cse-path-length=9` gives the original's zero, copy, d and malloc
  registers (the copy loses 10 uses that cse adds through its longer path), so the original's cse path to the
  helper is one branch shorter than ours; the 0xd3c spill stays even then, through all zero-store orders.
- a2dp_sinkProfileInit (081d95a4, AudioSourceN into a2dp_sinkInit) and its twin a2dp_srcProfileInit (081d9c6c,
  AudioSinkN into a2dp_srcInit), C in out/wip: 0.96/0.95 of the instructions line up, frame (104 bytes) and loop
  body match. The entry parse is a flat `if (...) ok = 0; else if (...) ok = 0; ...` ladder with one test per field
  (an `&&` chain lets cse merge the function and section addresses across the body and spills `ok`/`idx`). The
  AudioXN loop through the Init call is a `static inline int` helper `(cfg, sec, n)` returning `ok`, called with
  `a2dpconf_current, sec_a2dp, a2dp_count[1]` ([0] for src) and tested `!= 1` for `ret = 5`: the inlined `sec`
  copy keeps the Config_GetInt section address in r11 and `&a2dpconf_current` in r13. The additional-endpoint
  part sits inside the `else` of the GetValueStringDef test, so that failure and `ok != 1` share one `ret = 5`
  block. The count tests end `else if ((r = count & 1) != 1) { int half = count >> 1; loop } else ret = 5;`, which
  keeps `cmp/eq #1` and puts the shared `ret = 5` before the exit (`(count & 1) == 1`, `% 2`, `!= 0`, signed `count`
  fold to `tst`). Two things are left:
  - `ret = 8`: the original has `bra; mov #8` and sends the count <= 0 branch to ret = 3's `bra`. Ours sends it to
    ret = 8's `bra`, which then gets `mov #8; bra; tst`. sh.c `split_branches` gives a far conditional branch the
    nearest earlier `bra` to the same destination insn, so in the original ret = 8's jump had another destination
    at mach time. Nesting the chain in ret = 8's `else`, an empty `count <= 0` arm and `--param
    max-cse-path-length` 6-11 tried; `count > 0 && ctrl == 0` fills the slot but turns the tests into
    `movt`/`and` (fold makes the `&&` a `&` because `ctrl == 0` is a simple operand; an inline `p == 0` keeps
    the branches, but count <= 0 then lands on a second count test). Without an earlier jump in range,
    `split_branches` leaves a pending label that goes before the next `bra` to the join, ret = 3's, as in the
    original. So at mach time ret = 8's jump probably went to another jump (a forwarder in front of ret = 3's
    `bra`) that reorg's `follow_jumps` then threaded to the join. A `goto out` or a do/while(0) `break` for
    ret = 8, `if (ret == 0)` after the LL_init pair and the two LL_init tests as separate `else if`s give the
    same code or worse.
  - The loop's `i = 0`: the original stores it from `ret`'s r12. Ours reloads a `mov #0,r0`, and that one extra
    reload shifts reload's round-robin, so the first two GetIntArrayItem calls load the function address into the
    other one of r1/r2 and the latch and Init call use r0 instead of r2 as the frame base. cse keeps a constant
    over an equal register, and cse2 turns a purged `i = ret` back into `i = 0`; the slot (after `n` and `cfgs`)
    still says `i` is a spilled pseudo.
    A dummy `&i` through an inline (`*p = 0` for the init, or a read in the test, the latch or the sprintf
    argument) gives the original's call and latch registers (0.985). But the loop test's load then stays in a
    register around the loop (`mov #0,r6` and `mov r0,r6` copies). A real stack `i` (volatile) moves the frame.
    `ret = 0` before the helper call (cse drops it) and a do/while with an `if` guard also tried.
    When cse does not know `ret` is 0 at the loop (`--param max-cse-path-length=3` as a diagnosis, with the
    helper starting `i` from a parameter fed `ret`), the init becomes the original's `mov.l rX,@(32,r1)` and
    `cmp/ge rN,rX` pair. But the zero stores before the calloc then lose r12 too. So the original's cse knew
    `ret` = 0 at those stores and not at the init, which is in the same block. A `(set i ret)` from the addressof
    purge that cse2 can't fold would do that, so cse2's path to that block is probably cut. `unsigned` `i`,
    `int i = 0` at the declaration, `for (i = 0, c = cfgs; ...; i++, c++)` and a `while` loop give no change.
