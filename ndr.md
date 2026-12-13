# ndr

Navigation dead reckoning (`usr/bin/ndr`), the only client of `/dev/flexgps`; it serves `/dev/ndr`. C++ against
libecpp-ne (no exceptions, no RTTI). `make ndr` links firmware asm with the C objects of `layout/ndr.cobjects`.

## Build facts

- Harman's C and C++ are FSF GCC 3.4.4 `-O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps
  -fno-align-functions -fno-strict-aliasing` (the `ndrflags` default in `src/ndr/build.sh`; without strict aliasing
  a store to an address-taken local stays ahead of later struct loads). regrename after reload moves call addresses
  into any register free at that point, including callee-saved ones the function already saves, and sched2 then hoists
  their loads above earlier calls: the rotating `jsr @rN` registers are the sign. Values used twice in one block
  (a call address, the `1400` trace id) that the original reloads at each use were in different blocks at cse time,
  such as a shared tail that bb-reorder duplicated later.
- Link order (from `.dynstr`): `crt1 crti crtbegin`, the `main` object (`0x80430dc`-`0x804358c`), `libsocket.so.2
  libm.so.2`, the rest of Harman's objects, libsupc++'s `pure.o`, `libecpp-ne.so.4`, libgcc, `libc.so.2`, libc.a's
  `slog.o` (`slog-1.17-nopic`, `MsgSendv` and `__stackavail` behind libc), `crtend crtn`.
- libgcc is GCC 3.4's: `lib1funcs-3.4.s` (`movstr_i4`, `sdivsi3_i4`, `udivsi3_i4`, `set_fpscr`), QNX's
  `config/sh/divdi.c` (`__divdi3_i4`, `__udivdi3_i4`) and `libgcc2.c`'s `udivmoddi4` and `clz`, all compiled by FSF
  3.4.4 at `-O2 -fno-delayed-branch -fno-regmove` (the non-PIC twin of `libgcc-3.4-fpic.s`).
- `pure.o` is QNX's GCC 3.3.5 `-O2 -fno-delayed-branch -fPIC` with libsupc++'s `pure.cc` as it is (its `std::fputs`
  becomes `fwrite`, `terminate` is `noreturn`); its `_Stderr` GOT slot and `terminate` PLT entry are the only PIC
  pieces. `__cxa_pure_virtual` is weak.
- `htonl` sits in `.dynsym` without any relocation; `namepos htonl` gives it its `.dynstr` position, and `namepos
  strcmp` moves `strcmp` ahead of its only references (symbol-table order of the original object).
- The object at `0x8081258` (tokenizer, pair list, id encoding) is C, not C++: `a == 0 || b < 1` comes out as
  `movt`/`or`/`tst` without the `extu.b` a C++ `bool` adds.
- `.ctors` (32 entries) and `.dtors` (30) are link sections: every static constructor and destructor is in the
  Harman objects.
- The C++ units are `split` lines in `layout/ndr.cobjects`: each `FUN_` of the source links as its own object, so a
  unit can be partly in asm. `splitfuncs.py --lits` moves the string literals out and `tools/litresolve.py` binds each
  to the firmware copy the pool word points at, checking its bytes. Template vtables are dropped (they stay in asm);
  constructors, destructors, vtables and template members go by address in the `asmtree-syms:` comment.
- C++ is built with `-fno-builtin` on top of the C flags: `memset`/`memcpy` of a few bytes stay calls
  (`CThread`'s `memset(&mTid, 0, 4)`, the 12- and 8-byte list entry copies). The C objects (tokenizer) are not.
- `tools/ndrcheck.py <source>` compiles a source as the build does and compares every `FUN_` with the firmware,
  pool words and string literals included (`--dis FUN_x`: ours left, firmware right).

## Classes

- `CIOSObject` (`CIOSObject.cc`, vtable 30 slots): id, three name values (+36/+52/+68), the value (+84), mode
  (+100) and changed flag (+104); listeners in a `TList2` at +4 (12-byte entries key, arg, object). `CIOSErrorObject`
  is the error object at 0x809ac10 that every list returns for a bad index.
- `CContainer` (37 slots) holds members in `TList<CIOSObject *>` (+108, 8-byte entries) and builds list values from
  them. `TList<T>` (`TList.h`) is a template: each unit that uses it has its own copy (`CIOSRoot.cc`, `CInLVM.cc`,
  `CServerSocketTask.cc`, `CDiagnosis.cc`, `CResMgr.cc` hold only that copy so far), all from the one header.
- `CValue` (45 slots): a variant, header pointer (+4: type, subtype, size, payload) and a scalar (+8).
- `CComponent` and `CSeAct` (`CComponent.h`) sit between `CIOSObject` and the inputs. `CInGps` (`CInGps.cc`) is the
  `/dev/flexgps` reader: `CSeAct` plus `CThreadOwner` at +112 (its hooks start and stop the `CThread` at +116); the
  device name is the `.data` word 0x80997bc. Its thread body reads the device (or a recorded file, 4-byte length
  headers) into `mfd4`, hands it to its listeners under the global lock and logs the raw data through `CGpsLog`.
- `CProcessGPS_hfs` (`CProcessGPS_hfs.cc`, a `CContainer`) takes the raw data (`0x7c000001`) and the decoded
  `CGpsData` record (`0x7c000105`, 0x1b0 bytes) from the GPS input and splits the record into small time-stamped
  records (`CGpsLog` ids 0x80-0x96, listener ids 0x2100a-0x21023). `CGpsLog` (`CGpsLog.cc`, 0x8062540) is the
  recorder: `write` (asm) packs each record into a `CLogStream` bit stream with one encoder per record type. Its C
  helpers (`logstream.c`: reset, finish, data; 0x8081b04) wrap the NavLibs bit writer. `write`
  returns `int` (with `void` the callers' call address lands in another register).
- `CProcessGPS` (`CProcessGPS.cc`) and `CProcessGPSbyNavLibs` (`CProcessGPSbyNavLibs.cc`, a `CSeAct` with the same
  buffers as `CInGps`) decode the telegrams into `CGpsData`; `CGpsState` (`CGpsState.h`, ctor 0x807d570) holds the
  NMEA/UBX parser state. `CInCh5` and `CDummyCh5`
  are the gyro inputs, `CProcessCh5_hfs` and `CProcessCh5` their processors: `reconstruct` walks the Ch5 buffer
  and `interpretBuffer` hands each tag to a `process*` setter `(tag, msg, len, subtag)` that fills a time-stamped
  record, logs it through `CGpsLog::write(3, ...)` and notifies its listener id (0x21000-0x21009).
- `CInCh5` (`CInCh5.cc`, id 0x7c000002 "seconin", thread priority 18, `SCHED_RR`) reads the IOC's channel 5. The
  path is `-ch5=<path>` (`CCmdLine::parse` copies at most 128 bytes to 0x80994d4) or else the default at
  0x80997b4, `/dev/ipc/ioc/ch5`; `threadInit` copies it into `mPath` (+0x2c0). `threadRun` is one step of the
  thread loop and always returns 1:
  - while the position value (`mPos`, 0x7c000102) is set it sleeps `mPollMs` (+0x1dc, 100) and reads nothing;
    setting it closes the fd. This is the only 100 ms poll: the read itself blocks, with no `select`/`poll`.
  - with no fd (`mFd <= 0`) it calls `open(mPath, O_RDONLY)`, nothing else: no `devctl`, `ioctl` or
    registration anywhere in the unit. On failure it logs "could not open %s, next sleep %i sec" and sleeps
    (k + 1) s, k being a byte counter (0x80997ba) that each failure bumps and the next open resets. After an
    open, `fstat` marks a regular file (`mIsFile`, +0x6c0) for replay.
  - otherwise it calls `read(mFd, mBuf, 0x120)` once (the record starts at `mBuf[0]`; bytes past it are unused), then
    `checkTimeDbg(t, 170, "Ndr::CInCh5 read")`. When n <= 6 it closes the fd, sets it to -1 and sleeps 100 ms
    (the next step reopens). The record length is `(mBuf[3] << 8 | mBuf[2]) + 6`; above 0x120 it logs
    "length oversize! %ld/%d" and drops the read. A regular file goes through `fileSimu`, which seeks back
    the over-read and sleeps to the record's timestamp.
  - it logs the record (`CGpsLog::write(0, mBuf[0], now, mBuf, len)`), stores it in `m240` with
    `setBytes(mBuf, len)` (a type-10 byte value, subtype 0, size `len`, payload the raw record from the tag
    byte on), then `lock(id())`, `update(m240, -1)`, `notifyListeners()`, `unlock()`. The processor's
    `notify` for 0x7c000002 copies that value with `update`, and `setIn` calls `reconstruct(v)`.
- A Ch5 record is a 4-byte header, the data and a 2-byte trailer. The header holds tag (u8), subtag (u8) and
  data length (u16, little-endian: byte 2 low, byte 3 high). The trailer is the IOC's millisecond clock (u16
  LE, wraps; `fileSimu` sleeps by its difference and logs a gap above 1000 ms as "diffIOCTime"). `reconstruct`
  reads `p = v.payload()`:
  - tag != 0 is a single message: `interpretBuffer(tag, p + 4, len, subtag)`.
  - tag 0 is a list: subtag is the item count, and the header length is the bytes of all items. Each item
    has the same layout (tag, subtag, u16 LE len, data[len], u16 timestamp; stride len + 6), handed on as
    `interpretBuffer(item tag, item + 4, item len, item subtag)`. The loop stops after `count` items or once
    the summed strides reach the header length; it does not check a stride against the buffer.
  - the setters copy the trailer with `memcpy` (native LE) from the end of their data: a fixed offset per tag
    (`msg + 16` for the temperature, `msg + 1` for the reverse gear), `msg + n` in `processREV`, n from the
    subtag's bits.
- `CSocketBase` (`CSocketBase.cc`, 40 bytes): protocol, type, fd, state (0 new, 1 created, 2 connected, 3 closed)
  and a `CMutex` (+20, vptr, mutex, owner, name). Its constructors and destructors have one clone each in the
  firmware (linkonce copies of inline members); the source defines them out of line and maps the used clone.
- `CServerSocketTask` (`CServerSocketTask.cc`): a `CContainer` plus `CThreadOwner` at +140, its `CThread` (+144),
  the listening `CSocketBase` (+212, state 4 is listening), the clients in a `TList<CIOSObject *>` (+252, its
  invalid object is the unit's static `CIOSSocket` 0x809b3a8), the port, backlog, peer address, a 16 KB receive
  buffer and the client count and limit (+0x4130). `CIOSSocket` (`CIOSSocket.cc`, a `COutNotify`, 308 bytes)
  holds its client `CSocketBase` (+168), a receive buffer pointer (+0xd0) and a message queue (+0xd8, the
  0x8064xxx unit). `iosWrite` (0x8060074, set/remove notification 0x2000/0x2001 on a root member or the
  startup object 0x201ed, else `CIOS::iosWrite`): 209 of 316 as a `switch` with `ret = -1` returned once and the
  error-object test as `cast(...) != 0` first; the startup object's slots 31/32 are its own
  (`setNotification(id, obj)`), not `CContainer::addMember`. Left is scheduling of the call arguments. `receive`
  (0x80602f0, the `CMsgQueue` loop over `CIOSMsg` telegrams, a copy of the socket task's dispatch): 309 of 350;
  the message comes back by reference (`CIOSMsg &t = mQueue.next(&key)`, then `t = mQueue.next(&key)`), kind 1
  calls `iosWrite`, 0 `CIOS::iosRead`, 3 the connect call; left are the registers holding the cached getter
  addresses. Both drafts: `src/ndr/park/CIOSSocket_iosWrite_receive.cc` (builds on its own with `ndrcheck`).
- `CDiagnosis` (`CDiagnosis.cc`, a `CSeAct`): a `TList<CIOSObject *>` (+112), three `CDiagState` components (+0x8c
  Riz, +0x12c gyro, +0x1cc reverse gear; a `CComponent` with ok/fail values and a level, ctor 0x8088ce8), the Ch5
  and GPS timer handles and periods (+0x26c-0x278) and the received/seen counters of 0x10c0002/4/3 (+0x27c). `init`
  tests the Ch5 period twice (the GPS start checks `mCh5Ms`). The list's invalid entry is a `CDiagNull` (0x809bd20,
  24 bytes: id -1, a word left unset, a `CValue`; ctor 0x8067410 heads the unit).
- `CGyroDiagBD315` and `CGpsDiagBD320` (own sources) are `CSeAct`s built as `(id, name, ...)` with `CSeAct(id, name,
  "", "")`; they listen to speed/heading/gyro (0x200bd/be/de, 0x200dc) and GPS state/heading (0x200ae, 0x20425) and
  report through `value(-1).setLong()` (`CValue` slot 24, returns `int`).
- `CTimeAccess` (`CTimeAccess.cc`, the unit at 0x804358c with `CContainer::cast`) is the timer service: a
  `CContainer` plus `CThreadOwner` whose thread ticks the timer list 0x809abb0 every `mPoll` ms (+0xd4, 100).
  The list (logged as `CIOSObjectList`) keeps 12-byte entries (handle pointer, delta to the previous entry,
  owner) behind its invalid entry at +0, with count, capacity, grow (+0xc), data (+0x18), a `CMutex` (+0x1c)
  and a lock timeout (+0x30); `start` and `stop` (0x8043be0, 0x8043d14) are the members `CTimerService` calls.
  Its `threadInit` starts at 0x804390c, inside what `ndr.bodies` took for the constructor's pool.
- `CSensorReplay` (`CSensorReplay.cc`, unit 0x8052180 with `CGpsState::nmea`, 0x804 bytes, created by the
  startup function and `CCommandProcessor`) replays recorded sensor records: a `CContainer` with the record
  buffer (+0x8c, at most 0x1b4 bytes), read position and length (+0x240), the record kind (+0x248), a scratch
  record or text (+0x24c), the output helper at +0x3fc (ctor 0x8063efc, `wheel` 0x8063f6c), a `CGpsData`
  (+0x450) and a `CGpsState` (+0x600). `reconstruct` loads a type-10 value, reads the kind and calls the
  decoder slot for kinds 1-5, 21, 22 and 28; each decoder reads big-endian fields and updates member values.
  The kind 4/21 decoder (`replayCh5`, 0x805381c) dispatches with a `switch` on `mKind` (an `if` chain lets cse
  derive 0x24c from the 0x23c base register) and reads the UBX header bytes through an inline `readU8`. The kind
  28 decoder (0x8052e1c) is parked (see Parked).
- `CIOSRoot` (`CIOSRoot.cc`) starts and stops the `CTimeAccess` object (id 0x70000003, a `CContainer` plus
  `CThreadOwner`) and its thread supervision (+0x118); the started flag is +0x210. `CThreadSupervision`
  (`CThreadSupervision.cc`, its own unit with its `TList` copy, class info named "CThreadInfo") is a `CContainer` plus
  `CThreadOwner` (+0x8c), its `CThread` (+0x90), a list of `CThreadInfo` (id, object, 32-byte name, loop count;
  +0xd4) and the main thread's id and loop count (+0xf0). The id dump (0x8048f8c) sorts lists with two local
  insertion sorts over the 8- and 12-byte entries (0x8048e1c, 0x8048ef8).
- `CStartup.cc` is the unit at 0x8049e08: the "NDR system entry" container (`CNdrSystem`, id 0x7c000000, a
  singleton; `main` calls its `instance` and `stop`), the command-line parser singleton `CCmdLine` (`parse`
  0x804b078 is parked) and `CStartup`, a `CIOSObject` with a member list (+108),
  a timer handle (+0x88) and period (+0x8c), whose `run` steps its value through stage 1 to 3 and returns 1
  when a stage fails. `iosWrite` (0x8049f3c) and `iosRead` (0x804a830) are parked.
- `CStorageQueue` (`CStorage.cc`, `CContainer` plus `CThreadOwner` at +140): the `CThread`, a queue
  `TList<CIOSObject *>` (+212), a `CSemaphore` (+240), a stop flag and a `CMutex` (+256); its thread hands each
  queued object to the listeners. `CStorage` (same unit, a `CContainer`) keeps values in files: ten path parts
  (+140), the directory (+180, 1 KB) and two flags (+0x4b4). The unit has no `TList` copy of its own: it calls
  `CContainer.cc`'s, so the source declares `extern template class TList<CIOSObject *>;` and maps those members.
- `COutNotify` (`COutNotify.cc`, a `CContainer` with its clients in a `TList<CIOSObject *>` at +140) packs each
  changed value into a type-11 list value and sends it to `/dev/ndr` (`CResMgr::send`, device "NOTIFY").
  `sendData` (0x805ef14, sends the members' values in batches of ten): 174 of 210 at best; the original keeps the
  item count's zero apart from the loop index and spills the `% 10` remainder; `while` and `for` forms tried.
- `CResMgr` (`CResMgr.cc`) is the `/dev/ndr` resource manager, a singleton (0x80a3c40, guard 0x80a3c38): device
  limit (+4), dispatch handle (+8), timer (+156), devices in a `TList<CIOSObject *>` (+160, invalid object
  0x80a3a08), a pulse event (+0xbc) and a connection id (+0xc8). The run flag 0x809a8ec is `volatile`. A device
  attribute is an `iofunc_attr_t` (88 bytes) with three notify entries, its client count (+124) and its value
  queue (+128); the OCB adds a queue read handle (+24). The OCB adds a reply id (+28), a blocked counter (+32) and a
  `CMutex` (+40); a device keeps its pulse code (+112), its OCBs in a `CArray` (+120) and its `CValueQueue` (+128). The open,
  close, notify, stat, unblock, pulse and `ENOSYS` callbacks, OCB allocation, `detachAll`, `sendReadReply` and
  `findDevice` are C; write, devctl, `init` and the device classes are not written.
- `CInLVM` (`CInLVM.cc`, `CContainer` plus `CThreadOwner` at +140) talks to the LVM process: its `CThread`, a
  `FILE *` and fd (+0xd4), command and pending queues (`TList<CIOSObject *>` +0xf68, +0xf84), the version and
  variant strings it reads at start (+0x102c, +0x142c, 1 KB each) and a `sem_t` (+0x18b4). The command, file and
  version handlers (0x8053f20-0x8055fbc) are partly written: `requestLVMPackage` (0x8054e18) is C. Drafts in
  `src/ndr/park/CInLVM_*.cc` (paste into `CInLVM.cc`): `queueCommand` (0x8053f20, 20-slot ring at +0x55c with
  write/read indices +0xf5c/+0xf60): 133 of 134 with an inline `nextSlot`; only the registers of the strncmp
  address and the 19 differ, and the original recomputes `this + 0xf3c` for the loop. `sendLVMCommand`
  (0x8054d0c): 105 of 124; ours loads the `debugErr` address in the entry block and orders the error blocks
  differently; single-exit and early-return forms tried. `publishQueues` (0x8054478, both queues into values
  0x203b5/0x203b4 via `CValue::setElement`): 157 of 168, register allocation and the reused `this + 0xf68`.
  `checkVersion` (0x80545d0): 259 of 272; the original keeps `name` in r13 and spills `version`, the result and
  the force flag to a 72-byte frame where ours needs 76. `addLVMResources` (0x8055378): 199 of 296 with the
  extended-userflags case first and the split index kept in its own local; register allocation (the `memset`
  address and the count). `threadRun` (0x8055d40, opens the LVM device `d_08099788`, else waits 60 s with
  `TimerTimeout_r` + `SyncSemWait_r`; then sends the next queued command and calls `processInput`): 247 of 280,
  registers only. `initializeLVM` (0x8055ac8, mounts each entry of value 0x203bb, waits for `mf64` (+0xf64)
  between them): 212 of 304; same frame and flow, the hoisted `this + offset` pointers sit in other spill slots.
  `notify` (0x8054034, the LVM commands of values 0x203b6/0x203b7/0x2066f; `CInLVM_notify.cc`): 256 of 518 with
  the `switch` cases in the order 0x2066f, 0x203b6, 0x203b7 (the other orders shift every register); left is the
  order of the cold blocks: the original places the merged "unsupported action" block before the unmount block
  and the init/connect blocks before activate, so its `n == 1`/`n == 2` branches reach them as `bt`; the connect
  call as `n == 1 && ... == 0`, `goto` labels for the error block and inverted tests change nothing. `addFiledefs`
  (0x80547e8, `CInLVM_addFiledefs.cc`): 463 of 538, same
  flow; the original keeps the 0x400 constant out of the pending-list loop and spills four address pointers
  to a 0x990 frame, where loop.c hoists the 0x400 in ours (0x99c frame); block-scope and function-scope
  buffers lay out the same. `processInput` (0x80555c8, `CInLVM_processInput.cc`, needs `<sys/select.h>`): 623 of
  640 on a first draft with the `fgets` result kept for the `mFile = 0` store and the codes as one `switch`
  (200-206, 210, 300, 301); the original places the `fgets` failure block out of line and keeps `this`, the 1 and
  the 0 in r12/r11/r13. The constructor (0x8055fbc; buffers at +0xdc 0x80,
  +0x15c 0x400, +0x55c 20 x 0x80, ints at +0xf5c/+0xf60/+0xf64=1, +0x182c 0x80): 11 of 186 with
  member initialisers and the memsets in field order; the 20-buffer loop after the `sem_init` test reuses the
  `memset` address and the 0x80 from before the test where the original reloads both. Loop forms and braces
  tried. Draft: `src/ndr/park/CInLVM_ctor.cc`.
- The HFS side starts with `CHfsDevice.cc` (unit 0x808451c): `CArray` (count, element size, capacity, data,
  `CMutex` +16), the resmgr OCB (`CHfsOcb`, `iofunc_ocb_t` plus read handle, reply id, blocked flag and a
  `CMutex` at +40), `CHfsDevice` (a `CValueQueue` at +0x80, index +0x220, name +0x224 and its length) and the
  name-tree root `CHfsTree` (0x80a3d10, its directory node at +4).
- HFS nodes (`CHfsNodes.cc`): `CNode` (vptr, id, three info words) is the abstract name-tree node; its
  `openAttr` takes an attribute from `CAttribPool` (singleton 0x80a3fac, 30 entries of 0x98: an `iofunc_attr_t`
  whose `inode` is the node id and marks the entry used, the node info at +112, the node at +124). `CIDNode`
  (40 bytes) links through +20 into the `CIDNodeList` singleton (0x80a3f98) and holds its object (+24) and the
  root container (+28). `CDirNode` (28 bytes) is a directory: entry count (+20, its `nbytes`) and a `CDirEntry`
  list (+24). A `CDirEntry` owns a child node (+4), the next entry (+8) and a `dirent` buffer (+12).
  `CHfsObject` (singleton 0x80a3fc0, a `CIOSObject` with id 16) is the HFS side's listener.
- `CValueQueue` (`CValueQueue.cc`, a `CIOSObject`, 0x1a0 bytes) is the per-device value ring: the values in a
  `TList<CIOSObject *>` (+108, `CInLVM.cc`'s copy), the handle count and size (+136), ten read handles and the write
  index (+144), ten read positions (+188), a `CMutex` (+228) and two 84-byte blocks. Its `new CValue` tests the
  result before the constructor: the source declares `void *operator new(unsigned) throw();` (the firmware's
  `operator new` was `throw()`), which also explains the parked `CIDNodeList::add`.
- NavLibs (`0x807d040`-`0x8081600`) is the Sensors 4.2.0 and Util library that vdev-flexgps links in a later
  version (`src/vdev-flexgps/Sensors`, `navlibs-util`): start from those sources, but RMC/GGA/GSV parsing differs.
  It was linked with `--gc-sections`, so a constructor or destructor has only its used clone. `navutil.cc` holds the
  Util byte-order, bit-stream reader and writer, RLE wrapper and parser helpers (`Parser`, the tokenizer's struct; `m_len`/`m_pos`
  are `int` here). `UbxMessage.cc` has the UBX message classes (`UbxMsg`: payload pointer and length, a no-op
  `operator delete`; each class's accessors convert one payload field, `getName`/`getClass`/`getId` inline).
  `GpsNormalizer.cc` is the `CGpsState` unit (0x204 bytes: debug pointer, `GpsData` +4 with vdev-flexgps's layout,
  `GpsSats` +0x1b4, time quality and format state +0x1d4): it is built with `-fno-rerun-cse-after-loop
  -fno-inline` (its inline message destructors are called out of line, `m_data()` clears through `memset`), and
  each `UbxMsg` D1 it calls is mapped there, not in `UbxMessage.cc`. Its `checksum` starts at 0x807d63c, inside what
  `ndr.bodies` took for the constructor's pool. The version string and `nmeaChecksum` are C (`navsensors.c`).
  The 4.2.0 RMC/GGA position is `deg + min / 60.0f` with its own `deg2`/`min2` locals for the longitude (one
  reused pair keeps the degrees in a GPR instead of `fr12`), GSV does not clear `m_satCount`, and RMC's mode test
  is `(a && b) != 0 && (c || d) != 0`. `getData` sets the default version with `if (t == 4) ...; if (t == 5) ...
  else if (t == 0) ...` (the type is reread after the first store) and averages the elevation only for a 2D/3D fix.
- `CTransTelBuffer` (`CTransTelBuffer.cc`, unit 0x806411c): a byte buffer (+4, read/write/size +20..+28), the
  telegram object (+8), an `Ndr::TCollection` (+40: invalid object, count,
  capacity, grow step, 8-byte entries +28; constructed inline with `int` arguments, so `init` gets references to
  them) and a `CMutex` (+72). The telegram object `CTransTel` (`CTransTel.cc`, vtable 0x8090ee8) owns a malloc'd
  telegram (+8) and its size (+4): a 24-byte header of six `int`s read and written with `memcpy`, then the value.
- `COutBase` (`COutBase.cc`, unit 0x805f31c-0x805fd9c, vtable 0x808fa30) is the NavCore output: a `CContainer` with
  the gyro values (+0x8c-0x9c), the reverse flag (+0xa0, `unsigned short`) and a first-sample flag (+0xa4);
  `send` hands a message to `CResMgr::send(..., "MSQ")`. The messages are an `int` type and a 0x1b0-byte
  payload (`OutMsg`), filled from the value through a `CValueIter` (`CValue.cc`'s list iterator). `notify`
  (0x805fc00) dispatches on the value id to the senders. Parked (`src/ndr/park/COutBase.cc`): `notify` 197 of
  220, our bb-reorder copies the `value(-1)` and trace block into the `arg == -1` path where the original jumps
  back (case orders, a `?:` id and a pointer local tried); `sendGyrSum` (0x805f644, the gyro sum factor kept in
  `.data` 0x80997a8-0x80997ae) 150 of 312, same blocks and frame, registers differ from the first `next` call;
  `sendTemp` (0x805f9cc) 228 of 238: the `at()` temporaries end before `toTemp` (a `short t` local), which gives
  the original's 0x200 frame with `this` spilled, but loop.c hoists the `next` address where the original
  hoists `~CValue` and the 0x1b4 offset. The "-40 C" format has a non-ASCII byte and is used as
  `d_0808fb94`.
- The NavLibs dead-reckoning block (0x806f760-0x807c62c) is built like `GpsNormalizer.cc` but with inlining on:
  `-fno-rerun-cse-after-loop` on top of the ndr flags (the `cflags` comment and the `layout/ndr.cobjects` line of
  each of its sources). Single floats under `-m4` switch `fpscr` through `__fpscr_values` (0x809a92c); float
  arguments arrive in fr5, fr4, fr7, fr6 order. Its persistent classes derive from a three-slot interface
  (`Save`, `Clear`, `Load`; `GyroBiasKalman.cc`'s `CPersistent`), which a Kalman class carries as a second base:
  GCC's `this`-adjusting thunks then sit in the previous function's pool and stay asm.
- `CKalman<N>` (`Kalman.h`, a template; `CKalman<5>` vtable 0x8094950) is the filter base (P, the predicted P, the transition
  A, the correction, Q, a 5x5 and a 5-vector); `CISGyroBiasKalman` (vtable 0x8094918, `CPersistent` at +0x1d0)
  fits the gyro bias over temperature with a cubic (ids 0x4b0-0x4bd, end 0x50e). GyroKalman's 6-state base at
  0x80770e8 is the same code with N = 6.
- `CSensorPhalanx` (`SensorPhalanx.cc`, vtable 0x80940a8, 30 slots) is the NavLibs DR sensor base that Harman's
  adapter (vtable 0x8090fa0) derives from; the global at 0x809a86c points to that object. Slots 5-8 are pure, slots
  14-18 and 24-28 empty here (16 takes the GPS record, 17 sets the wheel direction), slot 0 is the inline 0x8064e2c
  of the lower range; it holds a `CSenGps` at +0x20 (the message parser behind `Data`, 0x8072698), the `CGpsCheck`
  at +0x234, the 72-byte record at +0xcb8 (cleared by an explicit `memset` in its constructor) and a `CSenLog` at
  +0x10a0. `CSenLog` (vtable 0x8094128) is a one-slot varargs
  logger (0x8071c9c, not written: it builds a `va_list` for slot 10 of the sensor object).
- `CDrAdapter.cc` is Harman's unit on top of it (0x8064d38-0x80673ff). It also emits `CSensorPhalanx`'s inline
  slots (0x8064d98-0x8064e2c, slot 0 calls `Command(c, 0)`). `CSenProxy` (vtable 0x8091024, C2/D2 out of line) packs
  slots 14-18 and 24-28 into a 0x1b4-byte command (type 1-10, then the argument; slot 16 copies a `GpsData`) and
  hands it to the pure slot 30; it holds the debug level (+0x1054, `SetDebugLevel`) and the CRC-16 (0x8065128).
  `CDrAdapter` (vtable 0x8090fa0, ctor 0x8065f3c) adds, from +0x1056 (the base's tail padding), an odometry block
  (+0x10d4, 72 bytes, reset by the inline 0x8064d38), a `GpsData` (+0x111c), the map-feedback flag (+0x12d8) and a
  log block (+0x12dc) whose `CDrLogCodec` (+0x12e4, ctor 0x80650cc) writes the `navutil` bit stream and
  delta-codes each line against the previous one. Its `Start` (slot 29) installs `sendDataToGps` (0x8065d90) and
  `gpsReset` (0x8065d18) as the GPS normalizer's hooks. `SetGpsData` (0x806545c) publishes the record to root member 0x205c5.
- `CIFFEncoder`/`CIFFDecoder` (`IFFCoder.cc`, vtables 0x8094144/0x8094164) wrap `CIFFDataBlock` for one direction
  each; `CCalibEncoder`/`CCalibDecoder` (vtables 0x8094134/0x8094154) derive from them for the calibration file.
- `CGpsCheck` (`GpsCheck.cc`, vtable 0x80950ac, a `CPersistent` with a virtual destructor) holds the last GPS
  record (a `GpsData` at +0x14, `GpsNormalizer.h`) and checks it: ranges, a three-sample height jump filter, the
  fix time and the last good height (id 0x514). Its `Clear` (0x8079358) was an orphan range of FUN_080707b0 in
  `layout/ndr.bodies` and now has its own start. The sensor object's slot 16 takes that record
  (`CSenPhalanx`, `SenTrace.h`).
- `GyroKalman` (`GyroKalman.cc`, `GyroKalman.h`; vtable 0x8094aa0, `CPersistent` at +0x28c) is the 6-state heading
  filter on `CKalman<6>`; it holds a `CISGyroBiasKalman` at +0x4a0, the wheel-scale calibration at +0x6e4 and reset
  request bits at +0x6fc, tested as `(mReset >> 3) & 1` and set with `|=` (bitfields give word accesses here, the
  original uses bytes). `sinf`/`cosf` are `<math.h>`'s inline `_FSin(x, 0/1)`. Its constructor is one init list:
  the last tick and the sigma and variance values are scalar members (stored from `this`), `TickRec`, `CAccum` and
  `CWScaleCalib` have zeroing constructors (`mHist` gets GCC's count-down array loop), `mU()` and `mLastWheel()`
  are value-initialised.
- `CIFFDataBlock` (`CIFFDataBlock.cc`, vtable 0x80951f8) codes and decodes the persistent DR data: a 20-byte header
  (checksum of the rest, version 100, header size, element count, total size) and 4-byte-aligned elements (id, length,
  data). Its trace calls go through `senTrace` (0x8064e44, varargs) on the object at 0x809a86c (`SenTrace.h`). The
  NavLibs DR code keeps a frame pointer and saves `pr` like the rest; its early-return style matters (`if (!buf)
  return 0;` chains, the `a = (unsigned long)e & 1` alignment variable).
- `CWheelPolarity` (`WheelPolarity.cc`, vtable 0x80953e8, a member of the sensor object at +0x4cc) learns the
  wheel sensor's back polarity: `Save`/`Clear`/`Load` through `CIFFDataBlock` (ids 0x190/0x195), a -2..2 vote
  counter and the direction it sets through the sensor object's slot 17. The sensor object (0x809a86c) has the
  speed getter 0x80742f4. `IsReversed` is both out of line and inlined into `Apply`: the source keeps an inline
  `reversed()` that both use.
- `CWheelSensor` (`WheelSensor.cc`, `WheelSensor.h`, 0x807ae3c-0x807ba74) holds the wheel tick counts: the last
  four counts (+0), the axis flags (+0xc, +0x10), three 5-short records (time and counts, +0x14, +0x1e, +0x28),
  the valid and bad-data counters (+0x38, +0x40). The sensor object's `GyroKalman` sits at +0x5a4 and is reached
  through a pointer (`wheelKalman()`), not a member. `Process` (0x807b7f8) takes one sample: the sensor's slot 23
  gets the first count and time, the output record (`WheelOut`, cleared by 0x807a584, which `layout/ndr.bodies`
  had started at 0x807a588) is filled by 0x807a6a8 `(dt, diff, speed)`, floats in fr5/fr4. The second-axis
  difference needs its own `mW[2] - mW[3]` and `mW[0] - mW[1]` arms (a pointer to the pair lets reorg steal the
  `add #26` and fix the other arm with `add #-4`), and `m3c` is read into a local before the `Speed()` call.
  `Scale` (0x807ae18) is a member: `Accept` passes `this` to it.
- `CSenGps` (`SenGps.cc`, vtable 0x8095744, ctor 0x807bae8) is the DR GPS side: a one-slot varargs logger
  (0x807bc1c, parked), a NavLibs Sensors object at +4 (ctor 0x807c62c) and a `GpsNormalizer` at +8. Its
  NMEA output is filtered by the sensor object's +0x1054 level; the `SIM` commands set +0x1088 (`NOGPS`) and
  reset the sensor object's `GyroKalman`.
- `COutDeadReckoning` (`COutDeadReckoning.cc`, unit 0x8062540-0x80646b0 with `CGpsLog` and `CTransTelBuffer`) is a
  `COutBase` (the 0x805f31c class: `CContainer` plus a short at +0xa0, its virtual `send` slot 37) with a
  `sem_t` (+0xa8), a closed flag (+0xb0) and the NavLibs DR adapter (+0xb4, vtable 0x8090fa0). The adapter's
  command methods at 0x80635f4-0x80636fc (ignition, Kalman values and resets, the `CDrCmd` dispatch) sit in this
  unit; its Kalman sub-object (+0x5a4) is reached through inline setters. `CDrFrame` (vtable 0x8090d14) keeps the
  sensor time offset; `CDrEngine` (0x8063518) wraps a 1 KB core object.
- `CDiagState` (`CDiagState.cc`, vtable 0x8097bd8) also defines `CComponent::className`; `mTimer` (+0x98) is
  started through `CTimerService`. `CDebug` (`CDebug.cc`) is the multicore output thread (`CContainer` plus
  `CThreadOwner` at +0x8c, `CThread` +0x90): a function-local static object with its guard and `__tcf_0` mapped by
  address; its `CThreadOwner` thunks stay in asm. `multicore.cc` (unit 0x80898c8, built with
  `-fno-rerun-cse-after-loop`) holds the console reader, the console line input (`consoleInput`, lines to the
  acline handler), `multicoreFlush` and the CRC-16.
- `CConfig` (`CConfig.cc`, unit 0x8069064, a `CContainer` plus `CThreadOwner` at +0x8c) reads the configuration on
  its own thread: the `CThread` (+0x90), the `CCommandProcessor` (+0xd4, id 0x7c00000b: a `CIOSObject` with a
  0x310-byte zeroed block and a `CSemaphore` at +0x37c; `process` 0x806ab2c dispatches the tokens), the parser factory (+0x45c, vtable 0x8092dd4: the parser it made and
  an fd), token counters (+0x468/+0x46c), the parser (+0x470), the configuration and binary file names (+0x474/+0x478,
  `malloc` copies) and the timer (+0x47c) whose expiry deletes the object. `CConfig::create` (0x80691b4) names the
  `CConfigLogger` output first. `threadInit` starts at 0x8069968, four bytes before the `FUN_0806996c` of
  `ndr.bodies`, and stays asm.
- `CConfigLogger` (`CConfigLogger.cc`, unit 0x806ad6c) writes the configuration log: a singleton (`instance`,
  function-local static 0x809be50) whose constructor copies the file name to 0x809bd48; the file (0x80997d4) is
  opened on first use after `mkdir -p` of its directory. The parser factory (`CParserFactory`, vtable 0x8092dd4,
  its messages say `CTextParser`) shares the unit; its `create` (0x806b1c0) is not written. It makes a
  `CBinaryParser` (`CBinaryParser.cc`, vtable 0x8092e34, 24 bytes: fd, size, data, read and end pointers) or a
  52-byte `CTextParser` (`CTextParser.cc`, vtable 0x8092eb0: output `FILE *`, fd, size, buffer/read/end
  pointers, file name, line, and the tokenizer `CPreParser` at +36), both on the `CParser` base (inline
  constructor and destructors at 0x806ced8-0x806cf20). The tokenizer's two helpers at 0x806cf90 (comment
  stripper) and 0x806d010 (`strtok`-like with a saved end) are C (`cfgtoken.c`): the `||` tests have no `extu.b`.
  `CTextParser`'s 0x806c48c (its messages say `processToken`) reads a token's parameters: a `switch` on the type
  into the readers, and 0x60 `include` through `includeConfig` 0x806c24c (reads the file, skipping two bytes) and
  `insertIncludedConfig` 0x806c3b4 (splices it in at the read pointer). 0x806c81c writes the binary configuration:
  records of length, type and payload, padded to 4 with `"UUU"`. The escape reader 0x806d108 (C, `(t, dst, src)`)
  copies a quoted string or a `0x` hex byte string, else one `"%c"` `sscanf` character.
  `CCommandProcessor::process` (0x806ab2c) is one `switch` on the token type. It stores the 0x10/0x11/0x1d versions
  (floats at +0x6c/+0x70/+0x74), the 0x16/0x1c/0x17 author, project and build-date strings (+0x7c/+0x17c/+0x27c)
  and the 0x53 debug level (+0x78) itself, and tail-calls one handler function per command: 0x33 alias 0x8069a7c,
  0x50 start 0x8069ac4, 0x35 operations 0x8069b80, 0x31 listeners 0x8069c58, 0x30 create 0x8069d00, 0x32 groups
  0x806a7f0, 0x34 monitors 0x806a95c and 0x52 wait-for-id 0x806aa74. The unit sees `CConfigLogger::print` as
  returning `void`: with `int` every caller's registers come out wrong. `process` needs its cases in the source
  order 0x52, 0x34, 0x30, 0x16, 0x10, 0x11, 0x1d, 0x53, 0x31, 0x33, 0x1c, 0x32, 0x17, 0x35, 0x50, `default`
  (regrename's picks). `postProcess` (0x8069544) publishes the version 2.4, build time and project ids
  0x200fa-0x200ff on the root and traces them. `processCreate`
  is a `switch` on the class hash (token +8) over 24 classes: `new X(id, "", "", ...)` (prio and sched from the
  token's shorts at +18/+20, the port at +22), `rootObject()->addMember(obj, 0)` and a trace, or a no-memory
  `debugErr` and an `ERROR` trace. `CIOSRoot`, `CIOSubsystem` (`CNdrSystem`) and `CDebug` are singletons, and the
  `COutDeadReckoning` constructor is called with two extra arguments (0, 2) that its definition does not take.
- The multicore debug client (0x806cxxx-0x806f088) is C: a `char` module parameter is sign-extended in the callee
  and `&&`/`||` tests have no `extu.b`. `mcdebug.c` holds its level table (0x8099c0c, default level 0x809a428), the
  channel fds (0x80997ec), the console commands it registers (`setdbglvl` ... `input`, flag 0x809a430), the
  output mutexes (`mcMutex`, unlock with its errno messages) and the statistics printers, and the acline command table
  (`struct McCommand`, 100 entries at 0x809be54, count 0x80997dc; `mcFindCommand`, `mcExecCommand`). The output
  buffers (`struct McBuffer`, 100 at 0x809d210: state, module and length bytes, text, end marker 0x12345678 at
  +0xe8) are handed out by `mcGetBuffer` and queued by `mcLogBuffer` into the `writev` vector (0x809cbb4).
- A `namepos` must stay inside an asm unit: when the function it points into becomes C, move it to the end of the
  nearest asm unit before it with no first sightings in between (`htonl`, `strcmp`).
- Class info objects (`CClassInfo`, a name pointer) and type tokens are statics of each unit, constructed by the
  unit's static initializer; `className()` is `const char *n = info.mName; if (n == 0) n = "unknown"; return n;`.

## Parked

A draft named here as `src/ndr/park/<file>` is the function as it scored, to paste into its unit (the
`asmtree-syms` line goes into the unit's own); entries without one keep only the note.

- `CTrace::log` (0x804443c) and the four `debug*` varargs printers (0x80444d0-0x804462c): the `va_start` save-area
  pointer is in r2/r0 in the original, r7/r2 ours; `va_end`, a `TraceOut` local, `__builtin_va_start` and flags tried.
- `TList2::remove(obj, arg)` (0x8044ad8): the count lives in a frame slot, two loops on `arg == -1`; 66-91.
  `objOfKey` (0x8045622) and `findKey` (0x80455ec, counter and capacity registers swapped) stay in asm in every
  `TList` copy, as explicit specializations, with `removeObj` (6: the counter is a copy of the zero count).
  `TList2::removeAt` and `setArg` match with the copied fields pinned to r0/r1/r2 by local register variables.
- `CContainer::set` (0x8046014, an iterator over a list value) is not written.
- `CInGps` constructor (0x80613dc): 13 halfwords; the `mFd = -1` store comes after the seven `mCfg` stores in the
  original, ours first (declaration order). Init-list and body forms of the config struct, and `mFd` moved into
  that struct with a body store after the others (the base address then changes) were tried.
- `CInGps::reopen` (0x8061b04): 34 of 62; the original passes the incoming `fd` to `openDevice` in `r5` where cse1
  replaces it with the `-1` it was just compared with (`mov #-1,r5`). Early return, `__builtin_expect`, a copy of
  `fd`, and the cse flags left it unchanged.

- `CProcessGPS_hfs::setSats` (0x8059508, the 16-entry satellite loop): 5 halfwords with the stores in the order
  id, `f5a`, `fca`, `faa`, `f8a`, `f134`: the original walks `f8a` and `fca` with pointers and indexes `faa`, ours
  walks `faa`. All 720 store orders, a `short[3][16]` for the three arrays, other index types and loop forms
  tried.
- `CProcessGPS::reconstruct` (0x805a16c, `NormGpsData` to the 0x200ae-0x200e7 values; draft
  `src/ndr/park/CProcessGPS_reconstruct.cc`, not built): 1060 of 1316. Block layout, strings, the 0x164 frame and its
  slots match: start time (0xdc), the cse'd `this + 0x8bc` base and date field pointers (0xe0-0xf8, reused by the
  once-a-second print), seven zero-initialised lat/lon/alt locals (0xfc-0x114), the `/ 1000000` products
  (0x118-0x154) and the QoS field pointers (0x158-0x160). The fix counter's two stores share one block through
  `int *cnt` and a `goto` join. Left: regrename and sched2 choices from the head on (the original keeps the
  `setBytes` address and the counter's `2` both in r11, ours r7/r11), and the QoS struct, which the original puts at
  frame +12 where ours reuses +0 (the freed date and satellite slots combine). A function-scope date struct or a
  union with the satellite buffer gives +12, but then cse shares `&q` across the QoS block and two more pseudos spill
  (frame 0x16c). The counter as `&&` tests (folds to `movt`/`and`), other field types and cse flags were tried.
- `CProcessGPSbyNavLibs::notify` (0x80582e0, NMEA/UBX telegram decode): 46 of 320 with the cases in the order 1, 0,
  2, default and `int` parsers; the original keeps the `b + 4` and debug-print addresses in `r1`/`r0` where ours
  takes `r11`/`r2` (regrename), so its `bf.s` delay slot steals `mov r9,r1` from the default case, and the UBX call
  computes `&mMsg.len` before `&mState`. The 24 case orders, `int` and `void` callees and member-call shapes tried.
- `CGpsLog::instance` (0x8062540): the original reloads the guard and pointer addresses after the `new` call where
  ours keeps the guard address in `r8`; an explicit guard, a function-local static, an early return and
  `__builtin_expect` give the same. `CGpsLog::putUbx` (0x80625d0): 51 of 66; the original keeps a `4` in `r12` for
  the loop bound `n + 4 + 2` and tests the loop at the top, ours jumps to a bottom test (bound forms and an `end`
  local tried).
- `CDummyCh5::process` (0x8060864): 121 of 154 at best; the original lets the third `member()` result take `this`'s
  register (`r8`) and loads the counter address into the second result's (`r9`), ours keeps one more callee-saved
  register. Separate result locals and the call orders around `setUShort` tried.
- `CInCh5::fileSimu` (0x8060f70): the static `last` initialiser calls `getTimeMs` through its own register and
  returns ahead of the main path's address load; ours shares one callee-saved register for both calls.
- `CProcessCh5_hfs` constructor (0x805ace4): 66 of 228, all register choices (the original puts the `-1` for `mc8`
  in `r8`, the zero in `r12`); body stores and init-list splits were worse. `value` (0x805c208): 147 of 334, the
  switch and pool match; the case bodies load `setBytes` into `r8` and the `write` zeros after the `instance` call,
  ours hoists a zero into `r9`; case orders and a `CGpsLog *` local tried. `reconstruct` (0x805c05c, and its twin
  `CProcessCh5::reconstruct` 0x805eb48, which also needs a `reconstruct` declaration): 17 of 116 each with draft
  `src/ndr/park/CProcessCh5_hfs_reconstruct.cc`. Shapes that match: `off = 0` declared ahead of the `payload()`
  call (it sits in the prologue), `if (tag == 0) { list } else { single }`, and the length test as a `break` in
  the body (in the `for` condition cse turns the first test into `cmp/pl`). The counter starts from the
  tag register only with `short i = tag; __asm__("" : "+r"(i));`; without the asm cse folds it to `mov #0`,
  for every tag type and `switch` form tried. Left are the regrename picks of the item header loads (`q + 3`
  in r5, `h` in r1 and the low byte in r0 in the original). Load orders, separate locals, `*h++` for the
  subtag, `* 256` and `|`, an `int`/`short` count and a packed header struct (140 bytes) were tried.
  `processGyro` (0x805b52c): 184 of 228; the original stores `+4` and `+5` through their own `this + 0xf8`/`0xf9`
  pointers (ours `r0`-relative), all 24 orders of the three header stores and typed zero locals tried.
- `CProcessCh5::processSTR_ANGLE` (0x805c988): 143 of 150, the original keeps a second copy of `msg` in `r11` for the
  `debugInfo` arm (and saves `r12`); pointer locals and a struct view all copy-propagate away.
- `CProcessCh5::processRIZ` (0x805cabc, the four wheel counters with jitter checks): 352 of 382; the branch shapes
  match, the original keeps `this` in `r11` and the counter in the zero register of the `v` local (`r9`); counter
  placement, the `msg` copy and loop forms tried. `processBrakeLightESP` (0x805d6a8): 95 of 154, the original walks
  `msg` with a post-increment copy and saves `r13`; `processWiper` (0x805db54): 164 of 180, the original spills the
  three flags to the frame, the second twice, and prints the copies (helper calls per use and locals tried).
- `CProcessCh5::processPROTOCOL` (0x805e614): 31 of 154 with `*v++, *v` in both prints (`v` a `const unsigned
  short *` copy of `msg`); the `debugStd` arm loads `r5` and the format before the string, ours after. `processTIMEDATE`
  (0x805e748) and `processExternalGYRO` (0x805d084) keep the same extra `msg` copies (`r10`, frame slots) as
  `processSTR_ANGLE` and `processBrakeLightESP`. The `CProcessCh5` constructor (0x805c56c) is identical but for its
  register choices (62 of 146, as in `CProcessCh5_hfs`).
- `CProcessCh5::processTEMPERATURE` (0x805e374, draft `src/ndr/park/CProcessCh5_processTemperature.cc`; needs
  `#define CVALUE_IMPL`, `_ZN6CValueC1Es=0x080485b4` in the unit's asmtree-syms and `char m8c[4]; int mRevErrors;
  int mTempErrors; char m98[0x10]` for `char m8c[0x1c]`): 250 of 332. The error counter is `mTempErrors`
  (+0x94, printed when `++n <= 10 || n % 10 == 0`); `ts` is copied only when `msg != 0`; the eight values go to
  value 0x20307 through `member(0x20307)->value(-1).setElement(&CValue(t[i]), i)` (the temporary's address in
  the argument list keeps the vptr load ahead of the constructor and spills `this` as the original does). Left:
  the original also spills the `flags` parameter to the frame (+40) and copies it into the loop's shift register
  at the loop head, frame 44 where ours is 40. `f` as `int`/`unsigned short`, shifting `flags` itself, `(flags >>
  i) & 1`, `msg + 2 * i`, `p`/`f` declared first, `t` before `ts`, `while` and comma-increment loops, and the
  loop and cse flags were tried.
- `CProcessCh5::processREV` (0x805d7e0, draft `src/ndr/park/CProcessCh5_processRev.cc`; needs `char m8c[4]; int
  mRevErrors; char m94[0x14]` and an added `CValue &assignByte(unsigned v) __asm__("FUN_08046ec4");`): 235 of
  336. Shapes that match: the four wheel values as an `unsigned w[4]` zeroed in the frame, the counter's start
  read back from it (`unsigned i = w[3]`, no `extu.b`) and bumped as `(unsigned char)(i + 1)` in a `do`/`while`
  whose `switch (i)` default falls to the increment, a walking `p = msg` set before the member calls, a
  loop-local `f = flags`, and the final values passed to 0x8046ec4 unextended (as `unsigned`; the `unsigned
  char` overload adds `extu.b`). Left: the loop registers (`i`/`f` in r2/r3, original r3/r2), the loaded wheel
  value in r0 (original r1, copied to r0 for `cmp/eq #2`), and the last updates address `w` through a base
  register. Declaration orders and a shared value variable tried.
- `CProcessCh5::processGYRO` (0x805cdbc, draft `src/ndr/park/CProcessCh5_processGyro.cc`; needs `#define
  CVALUE_IMPL` for `CValue(unsigned short)`, `#include "CGpsLog.h"` and `int mGyroInit; unsigned mGyroTime,
  mGyroRest, mGyroTicks` at 0x98): 124 of 358. The integrator (`t = time - mGyroTime + mGyroRest`, `angle +=
  t / d - 512` or `-= ... + 512` by the `m134` direction bit, `mGyroRest = t % d`) and its block layout match;
  left are register choices where the two branches join (the `this + 124` base in r6, original r5) and in the
  `CGpsLog::write` setup. Declaration orders, store orders and a ticks pointer tried.
- The startup function (0x804ba28, 26 KB, called from `CNdrSystem::start`): `tools/ndrstartup.py` traces its
  code and prints it as C++ (`--trace` for the trace); draft `src/ndr/park/CStartup_startup.cc` (stand-in
  class declarations with the right sizes and slots, the asmtree-syms line and `#define CVALUE_IMPL` ahead of
  the unit's includes, then the generated function). Shapes that match: the body under `if (st->run() != 1)`;
  each object in its own `{ CSeAct *p = new ...; }` block (one pseudo each, so only the busy blocks spill it);
  objects used later as named locals, which reload puts in creation order from 0x940 like the original; `int
  zero = 0` at the top and `assignFloat(zero)` (the original converts an int at run time, `float fpul` kept in
  fr12); the 1-byte `memset` values as a one-`char` struct (ADDRESSOF, so their slots come after all arrays at
  0x938..); the raw headers as `unsigned char` arrays with the explicit element count picked so GCC clears and
  stores (mostly zeros) or copies with `memcpy` as the original does; the version string as `char[32] = "..."`
  (word copies); `gIdFile[0] != 0 ? gIdFile : 0` before the id dump. With that the code is identical up to
  0x804bcce except the frame size (0xae4, original 0xae0) and the far-branch register (`braf r4`, original
  r1), and the spill map matches slot for slot but for one extra caller-save slot (0xae0). Left: CSE shares
  constants and addresses in other registers than the original (ours keeps a byte `10` in r3 across a call
  where the original reuses r9/r10 from the previous block; ours keeps `&b` of a 1-byte local in r11 where the
  original keeps `memset` in r11 and recomputes the address), from which the scheduling and lengths drift
  (+0x14 bytes). Single-`p` declarations, buffers without inner braces and the 1-byte locals at the top tried.
  "OutNavCore" (0x7c000003) is a plain `COutBase` (168 bytes, C1 0x805f348); `CDiagnosis` is built through
  its 2-argument constructor 0x8067c7c; `COutDeadReckoning`'s constructor takes `(id, name, b, 0, 2)`.
- `CCmdLine::parse` (0x804b078, draft `src/ndr/park/CStartup_parse.cc`, needs `void parse(int argc, char **argv)
  __asm__("FUN_0804b078");` in `CCmdLine`): 505 of 586. The option names are frame copies of literals (`char
  s[] = "..."`, word copies), `char *end = 0` is declared first (ADDRESSOF: stored first, slot 0x84 after the
  arrays) and each argument is `*p` with `char **p = argv + i`. The options set the `.data` globals 0x80994cc-
  0x809977c (`-e=` through `strnicmp`, `-d=` also calls 0x806d82c with 0x72). Left: the original spills two
  more copies of the argument pointer (0x88 in the `-e=` chain, 0x8c in the chain from `-SensorReplay` on),
  frame 144 where ours is 136, and the string copies schedule differently. `argv++`, `argv[i]` and the two
  chains as inline helpers (frame 144, but `this` spilled instead) tried.
- `CNdrSystem::iosRead` (0x804a830, draft `src/ndr/park/CStartup_iosRead.cc`): `iosRead(id, type, len, data,
  void **out)` returns the reply length. `getTimeMs`, `return 0` on a null `data` or `out` (as `(data == 0 ||
  out == 0) != 0`: `movt`/`or`/`tst`, no `extu.b`), `lock(id())`, `obj = rootObject()->member(id)`, `v =
  value(-1) = ` the error value 0x809ac94, a `debugErr` and the input hex dump (`traceLevel() == 3`, a
  `char[256]` line initialised from the literal, a `char hb[4]`, `sprintf("%02X ")` and `strcat` over at most 24
  bytes as two `for` loops, `len > 24` and not). An error object gets the error value; otherwise a `switch`
  (0/0xb, 1-8 through the matching getter and assign, 0x40 `mode()`, 0x1000-0x1002 `name`/`v52`/`v68`, 0x4002
  `GET_AT_INDEX` through a `CValueIter`), then `*out = v.header(); ret = v.totalSize();`, the output dump when
  `ret != 0`, `unlock()` and `checkTimeDbg(start, 1, "Ndr::CIOSubsystem read")`. Needs `iosRead` and a
  `CValueIter` declaration in `CStartup.cc`, `_ZN6CValueC1Ev=0x08048910 _ZN10CValueIterC1ERK6CValue=0x08046884`
  and the externs `invalidValue` (0x809ac94), `errorObjectClass` (0x809ac8c) and `checkTimeDbg`. 844 of 856: the
  original keeps `id`, `type`, `len`, `obj` and `v` in r13/r9/r12/r10/r11 and spills the dump's pointer and `&hb`,
  ours gives the dump loop's pseudos registers and spills `id` and `v`. One loop with `i < len && i < 24`,
  `while (i++ < n)` and `goto` loops, `p[i]`, declaration orders and a `*out`/`ret` tail per case tried.
- `CNdrSystem::iosWrite` (0x8049f3c, draft `src/ndr/park/CStartup_iosWrite.cc`; needs `#define CVALUE_IMPL`, the
  `iosWrite` declaration, `CValueIter`, the scalar `CValue` constructors and `CValue(int, const void *, int)` in
  the asmtree-syms, `errorObjectClass`, `startupReady` (0x808cd74) and `checkTimeDbg`, and goes after `CStartup`'s
  class): `debugErr` of id, type, len and data, `getTimeMs`, `return 0` on null `data`, the input hex dump,
  `lock(id())`, `obj = rootObject()->member(id)`. An error object prints the warning, hands 0x2000/0x2001 to the
  `CStartup` object 0x201ed (slots 31/32 with `member(0x7c000005)`, while its value is below `startupReady`) and
  sets `type = -1`; then `ret = len` and a `switch`: 0 `setRaw` on `value(-1)`, 1-8 `memcpy` into
  function-scope `bool`, `unsigned char`, `short`, `unsigned short`, `long`, `int`, `unsigned`, `float` (frame
  0x104-0x118 in that order, declared after the dump block) and `setValue(obj, id, CValue(x))`, 0xb the raw
  value, 0x30 clearValue, 0x40 setMode, 0x70 `CStartup::run`, 0x2000/0x2001 notifications, 0x4000 `add(1, idx)`
  and 0x4001 `setElement(&val, idx)` with the index from a `CValueIter`. The original's decision tree (pivot 0xb)
  needs `case 0x71: case 0x72: break;` plus a `default` with its own statement (`ret = len`): GCC drops cases
  that share the default label. 1086 of 1128: the original copies the `rootObject()` result through r5 before
  `member(id)` (two halfwords) and keeps the 0x4001 index in r12; ours keeps `this + 0x120` (`&key`) from the
  `key = -1` store in a register and spills the index. Block-scope keys and store orders tried.
- `CProcessGPS_hfs::value` (0x8059948, draft `src/ndr/park/CProcessGPS_hfs_value.cc`): the twin of
  `CProcessCh5_hfs::value`. `id()` or -1 tail-calls `CContainer::value`; otherwise `CContainer::value(-1)`,
  `getTimeMs()` and a `switch` over 0x2100a-0x21023 that copies each record with `setBytes` and logs
  `CGpsLog::write(7, kind, t, 0, 0)`; the version and date strings only when `strlen + 1 <= 20`, the raw record
  as `mRaw.size + 6` bytes, the default `setType(0)`. Jump table, block layout and pool match; every case block
  differs in regrename choices (the `setBytes`, `instance` and zero registers, so sched2 hoists the write's zero
  above the `instance` call in ours). 361 of 794 with `#define CVALUE_IMPL` (`int setBytes`, 387 without);
  the cases in reverse source order with `default` first 345. Case and `default` orders, a `CValue *`, `return`
  per case and an `unsigned` time tried.
- `CSensorReplay` kind 28 decoder (0x8052e1c, draft `src/ndr/park/CSensorReplay_replayNmea.cc`: the
  `CReplayNmea` record goes into the unit's union, the function needs a `CValue(signed char v)
  __asm__("FUN_080486b4");` under `CVALUE_IMPL` (the `CValue(bool)` constructor called with an `exts.b` byte) and
  `_ZN6CValueC1Ea=0x080486b4` in the asmtree-syms): 46 typed reads into a 0x9c-byte record at +0x24c as one `&&`
  chain (matches), `wheel` on the time, `*(short *)&r` into the header, then about 25 member values: date and
  time packed into locals before their `member()` calls, latitude and longitude (+0x278/+0x27c, micro-degrees)
  split into `signed char` degrees, minutes and seconds with `f /= 1000000.0f; d = (signed char)(int)f; f -=
  (int)f; f *= 60.0f; ...` (the float code matches). 790 of 1292 (724 with the packed values written in the
  calls): local-alloc gives the `CValue(signed char)` address a register across both blocks in the original
  (r12) and spills only the seconds, ours spills the address and the minutes. Shared `f`/`d`/`m`/`sec` for both
  blocks and `int` locals cast at the call tried.
- There is no `COutNavCore` class: `OutNavCore` is the name the startup function (0x804ba28) gives a `COutBase`
  object, whose handler prints the `COutNavCore` messages. ndr has no fusion, odometry or map-matching classes
  (navcore does that); its computation side is the `CProcessCh5*`/`CProcessGPS*` processors.
- `CProcessCh5::processSpeedoPulse` and the setters around it use `CValue::assign` (returns `CValue &`; as `void
  setUShort` the address lands in another register). Single-bit flags come from an inline helper (`bitSet`), whose
  `(v & mask) != 0` is not folded to a shift.
- `CGpsLog::write` (0x80632d8): 197 of 288, the structure, pool and jump table match with the stream as a
  `CLogBuffer : CLogStream` local (`char mData[0x200]` after the base, `CLogStream`'s ctor then as `C2`) and the
  kinds 4, 6 and 7 as an inline `return 0` encoder; regrename puts the `streamReset` address in `r1` (original
  `r8`) and the `instance` address of the empty encoders in `r9`, so `mov #0,r8` fills the delay slot one
  halfword early. Store orders, `int r` placement and the kind-7 branch shape tried.
- `CServerSocketTask::threadRun` (0x8057914, the `select` loop): 387 of 448; the original keeps `this` in r11 and
  a frame of 56 bytes (ours r10 and 60: one more spill in the client loop), tests the first loop's bound through
  `@(r0,this)` before hoisting `this + 0x40fc`, and stores `tv_usec` through `&tv`. One `fd()` call for the accept
  test (a local for `FD_ISSET`) is right; `tv` store orders and an initializer tried.
- `CDiagnosis::onTimer` (0x8067740): 24 of 342 with `*handle == mCh5Timer` compared directly (a local swaps the
  `cmp/eq` operands); the counter blocks load the `0x8c`/`0x12c`/`0x1cc` member offset into r5/r4/r7 ahead of the
  `last = count` store where ours uses r2/r0/r5 after it. An inline helper per counter (references or pointers)
  went to 315. The constructor (0x8067c7c, 1964 bytes, builds and registers the dynamic `CDiagState`s) is not
  written.
- `CGpsDiagBD320::notify` (0x8068e7c): one halfword short; the original keeps the `mActive = 0` zero in r9 from
  before the `value(-1)` call (delay slot) and stores it after `setLong(1)`, so `setLong`'s address goes through r0
  where ours takes r9. A zero local, `CValue &` local, nested `if`s and `(...) != 0` tried.
- `CValue` (`CValue.cc`, 0x80469d0-0x80489c4): `doSet(type, sub, size, data)` (0x80470fc) stores a value through a
  realloc of the header and calls the virtual `update`, `touch` stamps `sub` with the time; every setter is
  `doSet` plus `touch`. Parked: `doSet` 126 of 136 (the original spills `type`, `sub` and `ret` to a 12-byte
  frame and keeps a second copy of `size + 8` for the `m12` store; a separate `cap` local copy-propagates away),
  `le`/`ge` (0x8047308/0x8047434) 14 and 30 of 150 (`r` and `t1` swap r11/r12 against the original; `r` declared
  first schedules the zero right but swaps them back), `update` (0x8047560) 109 of 162 (the jump table matches
  with explicit `case 0` and `case 10`; the case bodies come out in another order whatever the source order),
  `fill` (0x8047c54) 15 of 68 (`r`/`m` registers swapped), `asBool` (0x8046ba0) 11 of 74 (temporaries only), the
  copy of `getTime` (0x8047b80) 5 of 70 (see `getTime`), and `member`, `at`, `add`, `resize`, `append`, `setAt`
  and the list constructor (0x80477b8, 0x80478c8, 0x80479e0, 0x8047cdc, 0x8047e18, 0x8047f74, 0x80487c0) on
  first drafts (frame layout and case-body order). The static initializer (0x804894c) and the error value
  0x809ac94 stay asm. The constructors that only `CValue.cc` uses and `setBytes`'s `int` return are behind
  `CVALUE_IMPL`: callers elsewhere resolve `CValue(int)` and the `void` `setBytes` as before.
- `CIOSRoot::start` (0x8048b50): the original addresses `mStarted` (+0x210) as `@(r0,this)` at every use and
  reloads it after the store; ours shares a `this + 0x1fc` base. `volatile` (field or casts) keeps the base.
  The id dump (0x8048f8c): 115 of 378, the first loop matches with `objAt` in a local before `add` and the
  container sort behind `if (... == 0) goto skip;`; the container and listener loops keep `o`/`key` in r9/r11
  where the original shares r8 between `o` and the member list. `CThreadSupervision::threadInit` (0x8049870):
  130 of 170, a permutation of the callee-saved registers over the whole loop; `threadRun` (0x8049428): 17 of
  148, the original loads the `+0xbc` field base after the `threadLoops()` call, ours before it.
- `CStartup::stage2` (0x804b640): 7 of 136; the `sis` configuration strings go through an inline `*s ? s : 0`
  (written in place, fold drops the test), and the original loads `sisMain`'s address into r0 and the `2` for
  the sixth argument into r1, ours r9 and r0; setting `r = 0` before the call or folding the call into the test
  were worse.
- The timer list's `add` (0x8043b00): 28 of 112, the original keeps `this` in r9 and the delay in r8, ours the
  other way round (a separate delay local, statement orders of the `nextTimer++` and the count tried); one
  exit with `break` was what took it from 88. `release` (0x8043d30): 25 of 31, the original starts the loop
  counter from the return value's zero (`mov r0,r2`) and copies the count from its guard load; `int`/`bool`
  flags, `-(a != b)`, a guard and `do`/`while` forms tried.
- `CSensorReplay::load` (0x80522b8): 14 of 57, the fail arm's temporaries take r2-r4 where the original uses
  r5-r7 (the argument registers of the other arm's call); store orders and constants for `r` tried.
- `CMutex::lock` (0x8082188) and its timed retry loop (0x80820b4): 82 of 132 and 88 of 104; the original keeps the
  `trylock` result in r9 and `this` in r8 (ours r9 and r0). A separate local for the timed result tried. The empty
  `init` (0x80822e8) stays asm: defined in C it is const and its calls vanish.
- `CSemaphore::wait` (0x8081c94, `sem_trywait` with an errno `switch`, then a 5 s `TimerTimeout` and `sem_wait`
  loop): 247 of 266; the original frame is 12 bytes (ours 20) and the `trywait` success test branches to the
  return (`bt.s`). Case orders and where the 64-bit timeout local lives tried; `semTimeout` is `.rodata`
  0x809606c.
- `CStorage::loadPersistentValues` (0x8056cf4, the directory scan): 80 of 174; the original reloads `readdir`'s
  address into r8 inside the loop where ours keeps it hoisted in r12, and is two halfwords longer. Branch arm
  order and a `for (;;)` with `break` tried.
- `CInLVM::split` (0x8053e8c, `strtok_r` into an array): 54 of 74; the original reloads the separator (a stack
  argument) for each call where ours keeps it in r13, and tests `(tok != 0) & (max > 0)` as `negc`/`movt`/`tst`.
  An `ok` local, `(...) != 0` forms and a pointer walk tried.
- `CIDNodeList` (`CHfsNodes.cc`, a singleton list of `CIDNode`s linked through +20): `find` (0x8085a88) 6 of 20,
  the original loads the count after `sts.l pr` and copies it to r4 for the loop; `add` (0x8085ab0) tests the
  `new` result (`_Znwj`) and lays the constructor call out of line, which a plain `new` does not give (a `throw()`
  class `operator new` 32 of 60, explicit placement under `__builtin_expect(p != 0, 0)` 10 of 66); `dump`
  (0x8085b6c) 42 of 64, the null-node branch order. `for`/`while` and early-return forms tried.
- `CAttribPool::alloc` (0x8085d54, first attribute with `inode == 0`): 36 of 42; the original reloads the array
  pointer and count after the guard tests and walks `+48` with a second pointer. `CAttribPool::notify`
  (0x8085df8): 66 of 74; the original reloads the 0x98 stride in the loop and keeps the result in r12, ours
  hoists the stride and spills the result. Early-return, nested and pointer forms tried.
- `CDirNode::at` (0x80863a0): 15 of 52 with a forward `for (j = 0; j < i; j++)`; the original's `doloop` count
  starts with `add #0` (a start value held apart from the `cmp/ge` zero) and its guards return a zero set at
  entry. A hoisted `j`, a result variable and the countdown form tried.
- `CValueQueue::calcQueueSize` (0x80873bc): 55 of 58; the original clamps the count branch-free (`movt`, `neg`,
  `and`) where every form of ours (`?:`, `if`, `&= -(...)`, `* (...)`) branches. Its destructors (0x8087aec,
  0x8087a64): 43 of 64, the original recomputes `this + 124` for the loop; `while`, `do` and inline forms tried.
  `createReadHandle` (0x808742c): 108 of 116; the original keeps the handle in a stack slot. `write` (0x808782c, draft
  `CValueQueue_write.cc`): 75 of 118; the original copies `this` into r9 at the `put` call and reuses r10 for the
  `totalSize` address, ours keeps `this` in r10. One loop after the `if`, a loop per arm, an inline member and a
  static inline helper for the position update tried. `read` (0x808791c, draft `CValueQueue_read.cc`): 19 of
  134 with the non-`MSQ` return first; the original builds the clamped `n - 8` (branch-free) in n's register r12
  and copies it to r0, ours ands straight into r0; a result variable, `n = ...`, `if` and unsigned forms move n
  and `buf` to the other register. `advance` (0x8087540, the ring step with per-client data-loss reports in the
  two 84-byte blocks: last position at +4, loss count at +44; draft `CValueQueue_advance.cc`): 314 of 336; rerun
  cse merges the loop's `this + 124` with the entry's, as in `COperator::notify` (with
  `-fno-rerun-cse-after-loop` 90 off, then `this` and `i` swap r10/r11; the rest of the unit matches either way).
  `continue` and nested forms, `size(i)` and the counter's declaration tried.
- `CResMgr::init` (0x8083690, draft `CResMgr_init.cc`): 458 of 470. The devices are `CHfsDevice`s (0x230 bytes,
  ctor 0x80848e8, declared in `CResMgr.cc` as `CDevice`), built from the tables at 0x809a8f0 (sizes), 0x809a8fc
  (names IOS/MSQ/NOTIFY) and 0x809a908 (`/dev/ndr/cmd`, `msq`, `notify`), with the mount 0x809a8bc; the event at
  +0xbc is a `struct sigevent` whose code is the timer pulse. Left: the original keeps `this` in r11 (ours r9)
  and gives the `dispatch_create` failure its own epilogue.
- `hfs configure` (0x8083dd8, `parseConfig(dpp, file)`, draft `CResMgr_parseConfig.cc`): reads the HFS id file
  (`<id> <path> [A|B|C[U]|F|L[U]|S[U]|x] [+][W]`), adds each id to the tree 0x80a3d10, then attaches
  `/dev/ndr/name`, `/id`, `/debug/name` and `/debug/id` and registers "hfs-dump". The `W`/`+` flags are a
  `NodeInfo` in memory (GCC 3.4 does not split structs), which gives the original's 0x408 frame. 889 of 915: the
  original keeps `dpp` in the slot between `p` and that struct, ours after it, which shifts every frame access.
- `CResMgr` `timerTick` (0x808327c, the pulse handler that unblocks clients after 5 s): 140 of 164;
  the original fetches the virtual `count()` into r0 at each test where ours keeps it in a callee-saved register,
  and keeps the device index in a stack slot. Reloading `mOcbs` at each use helped a little. `freeOcb`
  (0x8082940): 90 of 106, the original computes the OCB array address twice and is two halfwords longer; `int`
  index and count tried. `io_read` (0x8082a98): 118 of 152 with the blocking code written twice as in the
  original (`EAGAIN` or a `_RESMGR_NOREPLY` block); ours needs an 8-byte frame where the original uses 4.
  `handleReceivePulse` (0x80826b4, replies to blocked readers): 35 of 142 with `if (d == 0) return 0;` after the
  notify trigger (the `if (d != 0)` form scores 126 of 140); register allocation only: the original keeps the
  device in r11 and computes `mOcbs`' base for the lock apart from the loop's copy. A `while` loop, a hoisted
  index and `goto` tried. Draft: `CResMgr_handleReceivePulse.cc`.
  `devctl` (0x8082d3c, dcmds 0xc0040502-0xc004050a on the IOS singleton 0x8049ea8 and a stack `CTransTel`,
  vtable 0x8090ee8, ctor 0x8064a00, dtor 0x8064a24): 59 of 438; the shapes are the `(buf != 0 && n > 0) != 0`
  test, each `CTransTel` call chain as one expression (`CIOS::instance()->iosRead(t.id(), t.type(), t.len(),
  t.payload(), &buf)`) and `ret_val` stored before `nbytes`. Left: the result variable gets frame slot 16 and
  case 0xc0040508's spilled `instance()` slot 20, swapped against the original; declaration order, a named
  temporary and `volatile` tried. Draft: `CResMgr_devctl.cc`.
- `CIDNode::read` (0x80865c0, raw copy or a hex dump when the attribute's text flag is set): 174 of 194 with
  `v.size() - off / 3` (the call before the division); the original keeps the output pointer, the attribute and
  the value in frame slots (12-byte frame) where ours keeps them in registers. A `void *` attribute parameter
  copied to a local tried (draft `CHfsNodes_idNodeRead.cc`). `CIDNode::write` (0x8086744, builds a `CValue(type, size, buf)` from the node type or
  the current value's type; ctor 0x8048760): 90 of 234 with `(mObject == 0 || off != 0) != 0` and the size switch
  written with one body per case (merged bodies become a bit test); left is block order: the original puts the
  first size case before the type stubs and the second after them. All 120 orders of the value-type cases score
  the same; inline switches and `?:` tried. Draft: `CHfsNodes_idNodeWrite.cc` (needs
  `int write(int off, const char *buf, int n, iofunc_attr_t *a)` in `CIDNode`, as declared).
- HFS `read_ID` (0x8084dcc, the file read; `src/ndr/park/CHfsNodes_readFile.cc`) and `read_id` (0x808522c, the
  ID directory; `CHfsNodes_readId.cc`), pasted into `CHfsNodes.cc`: 168 of 298 and 310 of 342. The size is
  `msg->i.nbytes < (attr->nbytes - offset) ? msg->i.nbytes : (...)` (the macro, no temporary). Both, like
  `read_name` and `write`, differ in block order: the original keeps its error blocks (special type, attribute
  corrupt, no node) mid-function where ours moves them last; the node tests come out the same either way round.
- HFS `read_name` (0x8085020, draft `CHfsNodes_readName.cc`): 235 of 264; the special-type test (its trace passes `msg->i.xtype`)
  branches to a block the original places mid-function where ours puts it last, and the directory offset compare
  comes out the same for `==`/`>` nesting, a `long long` count and `<`. HFS `write` (0x80854d0, draft `CHfsNodes_write.cc`): 203 of 268
  with `if (mNode != 0) { ... }` and the attribute reread through `ocb->attr` at each use; the `CIDNode::write`
  call passes the attribute as a fifth argument. Left: the original gives the "No Name tree node" path the shared
  `return 302` epilogue and jumps there from the ID-node trace placed last; ours does the reverse. Branch order of
  the two null tests tried.
- `CHfsObject::notify` (0x8087008): 14 of 84; the closing `hfsTrace` tail call jumps through r6 where ours uses
  r5 (as if the callee took a second argument), and the first branch is `bt` where the original has `bt.s`. A
  varargs `hfsTrace` tried.
- `CDirNode::segment` (0x8086064, copies one `[A-Za-z0-9_$]` path segment): 59 of 62 with separate null tests and
  the letter tests as one `(... || ...) != 0`; register allocation only (the original keeps the pointer in r9 and
  saves it, ours uses r3).
- `CDirNode::insert` (0x8086170, adds a path below a directory, creating subdirectories): 79 of 164; the original
  moves the new node into the register of the dead `id` argument (r10) where ours uses r11, and its pool is one
  halfword further on.
- HFS `open_id` (0x8084bc4, opens a node by hex id or the id directory root): 189 of 228;
  the block order differs (the no-attribute error is laid out first in the original). Computing the path after
  the first trace helped.
- `CAttribPool::dump` (0x8085e88): 113 of 130, same shape; the original calls the first trace through r0 and
  loads the trace address into r11 only before the loop (ours hoists it), so every register after shifts.
- `CSocketBase::receive` (0x8087f6c): 6 of 110, regrename call-address registers only (`__get_errno_ptr` through
  r8, `strerror` r5, `debugInfo` r3 in the original); `e`/`retry` flags, `for` with `break`, both arm orders, a
  `fd` local and `*__get_errno_ptr()` tried. `namepos htonl` sits at its pool end because the next function is C.

- `CIFFDataBlock` (draft `src/ndr/park/CIFFDataBlock.cc`): `GetULong` (0x8079fb8) 9 of 66 with the in-class
  accessors inlined (needs `-finline-functions`, which also inlines `GetULong` into `GetFloat`, or a `--param
  max-inline-insns-auto` of 10-40); the data pointer's zero is r2 where the original puts it in r1 in a delay slot.
  `Next` (0x807a2b0) 82 of 120: the original loads `mCur`'s zero into r0, the return value, and stores
  `mDecValid = 0` from a fresh zero after the alignment join; `-fno-cse-skip-blocks` gives that, in the source an
  `else mCur = e;` arm comes closest.
- `CKalman` constructor (0x8073394, draft `src/ndr/park/GyroBiasKalman.cc`): 81 of 87; after the three `memset`s
  the original stores integer zeros into the correction and Q vectors (three zero registers, elements 0/2, 1/3 and
  4) before the float loop that clears everything again; the loop and memsets alone do not give those stores.
- `CGpsCheck::Init` (0x80792b8) and `Reset` (0x80796d8, draft `src/ndr/park/GpsCheck.cc`): 36 of 80 and 45 of 54;
  the original stores every zero, `short` and `long`, from one register, ours keeps a second zero for the `short`
  members (and Init rotates the memset, base and -1 registers by one). A shared `int z`, assignment chains in both
  orders and moving the `-1` store tried.
- `GyroKalman::HeadingDeg` (0x806f40c, draft `src/ndr/park/GyroKalman.cc`): 13 of 52 with the gps test through an
  inline `UseGps()` and `d = 90 - d` after the branch; the original reloads `__fpscr_values` for the mode restore
  where ours reuses the pointer (`add #-4`/`add #4`). A `Compass()` helper and negated forms tried.
  `CWScaleCalib::Init` (0x8074358) 55 of 88: the original stores the scale through the `mQuality` address minus 8
  and reloads it for `fabsf`, ours passes the stored value (a local and the direct form tried). `CWScaleCalib::Set`
  (0x8074e5c) 53 of 120 with `int ok = (v > 0.0f) & (q >= 1 && q <= 10)`; the original builds the range flag with
  `subc`/`not`, ours with `cmp/hs`/`movt`, and stores the fields in another order. `GyroKalman::UpdateBias`
  (0x8077804) 72 of 108 with a `CISGyroBiasKalman *k` local: the original reads `k->mValid` as `@(r0=k, r5=0x1d8)`,
  ours `@(r0=0x1d8, k)`, and the registers shift from there; inline accessors tried.
  `CAccum::Add` (0x8074158, a float accumulator returned by value): 23 of 46, the original copies `*this` out with
  `mov.l` (a bitwise copy) where ours copies member by member with `fmov`.
  `GyroKalman::InitNoise` (0x8074760): 140 of 144, the original stores every Q element `r0`-indexed from `this`
  where ours keeps the element addresses in registers for the later reads; first draft only.
  `GyroKalman::SaveData` (0x80748f4): 265 of 364; `this` and the block sit one callee-saved register higher in the
  original, which computes `&gps` and the 0x6e4 offset before the slot-5 time call (ours after it). A `short *`
  to `gps`, inline `CWScaleCalib::Save` and flag forms tried. `GyroKalman::Load` (0x807556c): 154 of 478 with one
  `if`/`return 1` per id; the original's last test (`mBiasKalman.Load`) branches to the shared `return 1` where
  ours if-converts to `subc`, and the 0x3f5 case keeps its `-1` from before the call; an `else if` chain, a
  result variable and `?:` tried. `GyroKalman::CheckHeading` (0x8074d10): 19 of 166, regrename only (the `n + 2` range copy is r1
  in the original, ours r7, and the registers after it follow); arm orders, `n` forms and the range test tried.
- `CWheelSensor` (draft `src/ndr/park/WheelSensor.cc`): `Clear` (0x807ae3c) 19 of 62, the original stores the four
  counts from their own zero through a second pointer interleaved with the record shorts, which share the `int`
  zero (an `int z` gives the two zeros; statement positions tried). `ResetCounts` (0x807aeb8) 4 of 21, the `int`
  zero is set before the third short store (all store orders tried). `Check` (0x807aef0) 98 of 146: the
  `mBad == 5` trace block is laid out before the `> 9` reset block in the original; result-variable and `else`
  forms tried. `Speed` (0x807b1d4) 39 of 58: the original converts count 0 into fr2 and copies it to the result.
  `CheckAxes` (0x807b010) 143 of 226 (186 aligned): the `&&` tests with a local on the right fold into
  `movt`/`negc`/`and` store-flag code in ours, so the draft nests them and leaves the wheel block with a `goto`;
  left are the zero stores of the axis block (the original chains one pointer through +34, +4, +36, +6) and the
  order of the two `+= 5` blocks. `Jitter` (0x807b6ac) 34 of 96: the `(j != 0) & (t != 0)` test needs the `!= 0`
  around it; the original adds the raw `mov.w` value of the jitter for `mTime + j` where ours crossjumps the
  `+ mTime` of both arms (operand orders, `short` copies tried). `Accept` (0x807b24c, the dt/kmh/acceleration
  plausibility check) 535 of 558 on a first draft: same blocks, but ours shares one `return 0` epilogue where the
  original has three, has three more `fpscr` switches and keeps `c0` in r9 instead of r10.
- `CSenGps` drafts in `src/ndr/park/SenGps.cc` (it carries `SenGps.cc`'s declarations): `Log` (0x807bc1c,
  `Log(const char *fmt, ...)` handing a `va_list` to the sensor's slot 10) 23 of 68, same frame and stores; the
  original keeps the register-save walker in r3 and `&ap` in r2, ours the other way round (helper forms tried).
  `Handle` (0x807c38c, routes a message: type 5 text through `CNmeaOut::Parse` 0x807cba4, the GPSB parser and the
  SIM commands, then types 4/21/28 into a type-23 `GpsData` message copied to the output, type 5 to
  `KalmanCommand`; returns the message to send or 0) 311 of 320: the head is `if (t != 5) Nmea(); if (t == 5)`;
  the original saves r12 as well and places the type-5 `KalmanCommand` block right after the dispatch, ours last
  (`switch` and `else` forms tried). `KalmanCommand` (0x807be68, the `KALMAN INIT` keywords into the sensor's
  `GyroKalman`, then the SR, sensoric-direction and temperature-calibration commands) 619 of 644 on a first draft,
  117 halfwords longer than the original's 527: the keyword values live in stack slots and fr12-fr15 in another
  assignment (`factor` in fr12 in the original), and the polarity goes through a `CWheelPolarity` pointer
  (+0x4cc).
- `CSenGps::SendSats` (0x807bd34, draft `src/ndr/park/SenGps.cc`): 18 of 154; the original adds the last
  `snprintf` into a new length and applies the `- 1` and `+ 6` as two adds after `memmove` (`int len = n + ...;
  len--` gives that but 37 elsewhere). It calls 0x807d63c (`GpsNormalizer`'s NMEA checksum), which has no start in
  `layout/ndr.bodies` (NavLibs Sensors range): give it one before building this in C.
- `CSensorPhalanx` (draft `src/ndr/park/SensorPhalanx.cc`): `SetWheel` (0x8070c70) 6 of 50, the wheel tick
  struct at +0xfbc is reached through `this + 0xfbc` and `this + (0xfbc + 8)`; ours loads the 0xfbc constant into
  r4 (the incoming `this`), the original into r7, so its later uses read r4 where ours copies r8 (direct members,
  a pointer and an inline `Add` tried). `GpsText` (0x80715ec) 30 of 48: the original loads the fix value into r1
  and copies it to r7 in the branch delay slot, with the 0x234 offset in r0; value locals, a joined `snprintf` and
  per-branch buffer pointers tried. `UpdateTurn` (0x806fb1c) 89 of 96: the original saves fr12-fr15 and keeps
  the scale sum in fr14 and `0.1f` in fr15 across the second `fabsf`, ours saves fr12-fr14 with the sum in fr12
  (a `GyroKalman *` local and a named `0.1f` tried). `UcpMode` (0x8071934) 58 of 108: `this` and the
  `&mUcpMode` pointer swap r8/r9, and the original keeps the stored zero and the `2` bound in one register;
  `||` folds into an unsigned range test; an `else if` keeps the two signed tests.
  `Mode` (0x8072884) 102 of 142, one instruction short: the original copies the parsed mode into r2 in the first
  branch's delay slot and stores that copy, ours stores r0 (types, compare forms and `= m` cases tried).
  `UpdateLatAcc` (0x806f9e8): one saved register short, the same as `UpdateTurn` (the original saves fr12-fr15,
  ours fr12-fr14); `GetSpeed()`, `/ 10.0f`, a `float *` and both arm orders tried. `Record` (0x806fbe4, its own start
  now) shifts every register by the `t` argument the original moves to r8 at once; a `register` r8 local gives that
  but then the field stores are scheduled differently (the original reloads `mMilage` after storing it); store
  orders and a loop tried. `SetGpsMsg` (0x806fca4) 0.66 alike: lat/lon read through a base at +0x274 (`GpsPos`), the
  rest is register choice and the early load of `m_x48`. `PrintCalib` (0x807038c): `double w` gives the dr14/dr12
  split, left is one callee-saved register (r12) the original uses more. `LoadState` (0x807062c) 12 of 134: the
  two `__fpscr_values` loads are scheduled ahead of the `mRecPos` stores (all 120 orders of the five stores and
  heading forms tried). `Step` (0x8070ad0) 40 of 152: the original keeps the 0x5a4 offset in r9 across the two
  update calls where ours keeps 0xd0c; `k` placements, `+=` forms and the trace through `senPhalanx` tried.
  `UcpCheck` (0x807125c) is 0.91 alike: the original's shared `return 1` tail sets r0 after `add #8,r14`, ours fills
  the branch delay slots with it; `goto` and result-variable forms change the block layout. `v2` (0x80713b8, the
  per-id calibration loader) has the structure; left are the crossjumped `return 1` tails (case 7 joins the default
  path's exit, cases 8 and 15 share a store) and case 14's `==2 / >2` compare tree (switch, `||` and per-case
  stores tried).
  `CSenName::Next` (0x8071fe4, the configuration text's key/value reader): 48 of 92, the original branches to
  the `return 0` block where ours fills each branch's delay slot with its `mov #0,r0` (the same as `UcpCheck`);
  `goto`, a result variable and the `(k != 0) & (v != 0)` test forms tried. `ApplyCalib` (0x8072244) 44 of 138:
  the original keeps `&m14` in r10 across the calls and the zero in r12, ours recomputes the address (a `short *`
  local and a named zero make it worse).
  `CSenName::Put` (0x8072c28, the key/value writer behind `Remove` 0x8072e0c and `Add` 0x8072e28): 103 of 242.
  The original sets `pos = 0`, `add = 1` and `buf[0] = 0` from three separate constant registers ahead of the parser
  `init`, all three spilled; ours shares the zero or stores `add` after the call (all 24 orders of the three stores
  and the call, declaration initialisers and function-top declarations tried). The SEB subcommand handler
  (0x8072e3c, `Acline`'s "B" key): 12 of 420, only sched2's order in the two PLAN/EVENT trace calls, where the
  original stores the stack argument after loading the format and `senPhalanx`, ours first (`?:` in the call, a
  temporary, `if (!s) s = ""`, if/else calls, a local `CSenPhalanx *` and `senTrace` tried).
  `Gyro` (0x8070cd4, the gyro sample with the GPS virtual wheel when `mNoWheel` is set): 425 of 458. The head and
  the shared `mKalman.Gyro(g); Step(1, run)` tail match once `run` is assigned in each arm (`run = mGpsLost == 0`);
  the virtual-wheel arm's block order and registers do not (if/else swaps of the 19999/2000 age tests tried). The
  age is `CGpsCheck` +0x23c..+0x248 through an inline accessor (`gpsAge`).
  `Tick` (0x8072358, fills the 72-byte record at +0xcb8 for slot 15): 356 of 416 with the record kept whole and
  the two distance sums through an inline `if`/`else` absolute value (`abs`, `?:` and `-v`-first forms are worse);
  left are registers through the two copies of the tail after the `P[3][3] > 4 pi^2 ? 360 : sqrt * 180/pi` test.
  0x806fe28 (the `mNoWheel == 3` GPS-message path of `Data`, three ranges) has no draft: it repeats `Gyro`'s
  virtual-wheel block (speed from `CGpsCheck` +0x24c, the 0x10bc-0x10c4 fields, the 2000/19999 age tests) with the
  heading update from the GPS course (+0x290, `* 0.1f`, the +-180 wrap) in front; match `Gyro` first.
- `GyroKalman::Step` (0x80778dc, draft `src/ndr/park/GyroKalman.cc`): 262 of 926, same size and blocks; the
  `e->a < 2 || dt == 0` flag gets an `extu.b` (C++ `bool`) where the original tests the `or` in `int`, and the
  register rotation after it follows. Every `int` spelling (`|`, `(int)` casts, a flag local, an inline
  returning `int`) moves `dt` behind the stores and costs 700. `GyroKalman::GpsPosition` (0x8076144, the GPS
  distance and trust check before each GPS update): 174 of 884, register allocation only (`t`, the `lim` constant
  pairs, the `dmuls` spills). `GyroKalman::GpsUpdate` (0x80787e8): 1232 of 1268 on a first draft with all paths
  written out; the blocks are laid out differently from the `Has2D()` test on (the original returns through
  `bt`, ours falls through to a shared exit) and the frame is 72 bytes to the original's 60.
- `GyroKalman::Wheel` (0x80784f0): 7 of 138, sched2 loads `senPhalanx` ahead of the three `TickRec` stores
  where the original stores first; all 36 load and store orders, an aggregate initialiser and an inline
  dispatcher tried.
- `main` (`0x80432c0`): structure matches (the loop exits `break` to one shared tail, `if (gCreateLink == 0) goto
  skip;` keeps the symlink block inline), 144 of 338 halfwords differ, all regrename register choices from the two
  `debugPrint` calls on (`r6`/`r0` in the original, `r10`/`r6` ours). Local copies of the arguments and `if`/`else`
  calls instead of the `?:` did not change them.
- `getTime` (`0x804370c`, qtime `nsec` divided, `ClockTime_r` fallback): 41 of 72 with `-fno-regmove` (27 without):
  the torn-read loop compares `(ns2, ns)` where ours compares `(ns, ns2)`, and sched2 puts `mov r8,r6` after the
  `bt.s` and `mov #0,r7` in the `jsr` slot. `p = qtp` local, nested `if`s instead of `||` (which folds to
  `movt`/`or`), both assignment orders of the syspage pointer and both loop compare orders were tried.
- `encodeId` (`0x8081600`, 6- or 13-bit id with a tag bit): 34 of 44. The original copies `v` into `r0` and `r2`
  before the first branch and builds `(v & 63) << 7` before `(v >> 6) & 63`; `if`/`else if` chains, a single
  return and the operand orders tried all came out longer.
- Tokenizer readers in the `0x8081000` object (`tokReadHex` and `tokReadLong` are C objects of their own):
  `tokReadChar` 22 of 32 with an early `return 0` (the original is 36 halfwords: its char path branches back to the
  shared epilogue), `tokPeekChar` 11 of 17 (the char sits in its own register and is copied to `r0` in a delay
  slot; `t->mValid = c = 0` did not help), `tokSkip` 71 of 76 (a found flag, `pos + 1` spilled to the frame),
  `tokReadFloat` 41 of 50 (the `0.0f` result comes from a pool constant kept in `fr12`). `tokQuoted` (0x8081258)
  and `tokToken` (0x80813cc, the 4.2.0 `quoted`/`token` without the null `dst` test; draft
  `src/ndr/park/tokStrings.c`, an object of its own at 0x8081258): 163 of 184 and 76 of 112; the original reloads
  `mPos` at the top of the quote scan and `mDelims` inside the delimiter loop where ours keeps both in registers
  (the parked `tokSkip`/`skipDelims` pattern). `for`/`do` loops, a static delimiter helper and the vdev-flexgps
  shape tried.

- NavLibs Util (`navutil.cc` neighbours): `swap32` (0x808086a) 10 of 29, the loaded word and `d + 1` swap r2/r3
  (pointer, union, reference and temporary forms tried); `stricmp` (0x80807a4) 22 of 37, the original builds the
  folded first character in a new register (`mov #32; xor`) where ours xors in place; `strnicmp` (0x80807ee) 37 of
  44, `bitRead` (0x808094a) 81 of 100 and `rleDecode` (0x8080a12) 123 of 127 with the vdev-flexgps drafts;
  `skipDelims` (0x8080f8c) 50 of 58, ours keeps `m_buf` in r2 and copies it to r5 for the loop (loop forms tried).
  `rleEncode` (0x8080c4c, draft `src/ndr/park/navutil_rleEncode.cc`): 132 of 134, 124 with `-fno-loop-optimize`;
  the original neither hoists the constants nor strength-reduces `s + o` in the run loop and keeps a second copy of
  `s` for the stores (r6); a separate `dst` pointer and the loop flags tried.
- NavLibs Sensors C helpers (`navsensors.c`; the checksums are C, the same `||` in C++ adds a `bool` `extu.b`):
  `nmeaChecksumOk` (0x808060c, draft `src/ndr/park/navsensors_checksumOk.c`) 74 of 88: the original carries the
  character in its own register from the loop end to the next pass (`mov r6,r3` in the delay slot) where ours
  reloads it; all orders of the three updates, `c` locals and `while`/`for` forms tried. `ubxFrameOk` (0x80806c0,
  same draft) 104 of 113 at best: the original keeps the inlined checksum's `a`/`b` in the frame (+2/+3) and
  rereads them after each store; `char`/`unsigned char`, array and pointer helper forms and C++ tried.
- `GpsNormalizer::navTimeutc` (0x807fa38): 143 of 268; the structure matches with the UTC-valid bit read as
  `(unsigned)(char)b >> 2 & 1` and the leap-day test on `(short)(y % 100)`; the month block allocates other
  registers (bitfield, `goto` and nested forms tried). `parseSatellites` (0x807f23c, draft
  `src/ndr/park/GpsNormalizer_parseSatellites.cc`): 7 of 112, the PRN and elevation pointers swap r9/r10;
  `unsigned`/`short` indices, pointer locals, `while`/`do` loops and a temporary tried. `navSvinfo` (0x807fd74, draft `src/ndr/park/GpsNormalizer_navSvinfo.cc`; 4.2.0
  keeps the largest residual instead of vdev-flexgps' median and counts `m_satCount` per channel): 285 of 364; the
  original reads each channel's quality byte with `extu.b` and compares it signed (`cmp/pl`, `cmp/gt`) where ours
  narrows to `tst`/`cmp/hi`, which shifts the registers after it. `int` locals and casts tried. Moving it into
  `GpsNormalizer.cc` also moves `UbxNavSVINFO`'s D1 mapping there from `UbxMessage.cc`.
  `parseTxt` (0x807e218, the `GPTXT` core version, receiver type and antenna status; draft
  `src/ndr/park/GpsNormalizer_parseTxt.cc`): 209 of 216 with the right size and blocks; ours copies the failed
  `expect` result (a known zero) into r11 and stores it as `m_type = 0`, the original loads `mov #0,r1` in a delay
  slot. A local `t` for the type removes the copy but merges the duplicated store tail (148 of 216); `switch`,
  `?:`, `else if` chains, nested `if`s, `bool` `expect` and the cse flags tried.
- `CTransTelBuffer::append` (0x8064274): 120 of 126 with a `-1`/`0` result variable joined at one return and a
  `buf` local; the original keeps `mBuf` in r10 and the result in r13, one callee-saved register more than ours.
  `CTransTel::setHeader` (0x80646cc): 50 of 65, the original keeps the header pointer in r10 and builds `+4`,
  `+8`, ... in r10/r9 alternately where ours reloads `mData` (a pointer local and `p += 4` steps tried).
  `setValue` (0x8064b90, `realloc` and `debugCrit`) 49 of 80 and `append` (0x8064c80) 58 of 72: the result
  variable and argument registers are allocated differently (early-return and `int r` forms tried).
- `CDrAdapter.cc` (drafts in `src/ndr/park/CDrAdapter_setters.cc`): `CSenProxy::SetDirection`/`SetVec`
  (0x8064f88, 0x8064fc4) 25 of 28 and 29 of 31; the original spills both incoming arguments to their home slots and
  copies them as a block, ours spills only the first (`*(SenPair *)&a`, a local struct, an array and struct
  parameters tried). `Log` (slot 10, 0x8065acc) 11 of 56 with one body per case: the (50,1) and (50,2) call blocks
  come out in the other order (case orders and groupings tried). `SenOdo::Reset` (0x8064d38) 4 of 48: the `+12`
  int store is scheduled one float store later (all positions of the statement tried). `Save`/`Load` (0x8065b88,
  0x8065c2c) 76 of 84 and 71 of 98: the original keeps the path literal in a register only for the error trace and
  reloads it for the success trace (a macro, a local and a static array tried). `CDrLogCodec`'s constructor, `Begin`
  and `Finish` (0x80650cc, 0x8067250, 0x80672cc) are drafted there too: the constructor's zero stores come from
  three registers in the original, `Begin` keeps `&mBits` apart for the first call. The SEN commands
  (`aclineRegister` 0x806d4a4, the adapter in `d_080997cc`) lock root member 0x7c000003 around their work; SEKR and
  SEMISS (0x8066078, 0x8066148) 5 and 8 of 104/106, two registers swapped in the `CDrCmd` header stores. `Send`
  (slot 30, 0x8065a74) 39 of 42: the original dispatches types 1-10 through a jump table, ours compares (empty
  cases, separate `break`s, a `default` and inline no-op bodies all fold away). `CDrLog::Encode` (0x8065180, the
  framed bit-stream record; the CRC-16 is a `CDrLog` member) 126 of 200, `this`/record registers swapped. `Init`
  (0x8066588, draft `src/ndr/park/CDrAdapter_init.cc`): 22 root values (0x205c6-0x205db, type 6 int or 8 float, with
  defaults) handed to `setParamI`/`setParamF` (0x8071c04/0x8071a0c) as parameters 100-404; 1586 of 1642 with inline
  read helpers, frame 72 against 80. The position log `LogOdo` (0x80654f8, draft
  `src/ndr/park/CDrAdapter_logodo.cc`): 97 of 700 differ, same instructions, frame and length. It encodes the
  record, then at most every 2 s (or with map feedback off) traces POS DR/POS GPS/DR, publishes the 44-byte DR line
  to 0x2028a and builds a 68-byte raw record that it never sends (0x20317 gets the DR line too), then stores the
  odometry to 0x205c4. Storing the throttle time and `m12d4` before taking `&mGps` helps; left are the registers of
  the POS DR arguments (the `b0` load and `&fc[7]`) and the scheduling of the trace call address from there.
- `CConfig::convertConfig` (0x806949c) and `processConfig` (0x8069730, draft `src/ndr/park/CConfig.cc`): 69 of 84
  and 131 of 132. The original reads the parser as `@(0x470, this)` and builds the `this + 0x43c` base only after
  `getTimeMs`; with `-fno-rerun-cse-after-loop` the head matches (51 of 86), but then the base is recomputed after
  the loop and the factory address is `+0x43c + 32` where the original loads `0x45c`.
- `CConfigLogger` helpers (draft `src/ndr/park/CConfigLogger.cc`): `close` (0x806adfc) 7 of 20, the original
  tests for null and tail-calls `fclose` on the fall-through path; `getDir` (0x806ae24) 89 of 100, the
  `path == 0 || buf == 0` test is `movt`/`or`/`tst` in the original, ours adds a C++ `extu.b` (`|`, `!` and nested
  forms tried, and as C 93); `open` (0x806aee8) 43 of 86, the `fopen` null test branches to the shared `return 0`
  block in the original; `vprint` (0x806af90) 34 of 88 and the varargs `print` (0x806b034) 23 of 56.
- Multicore client (draft `src/ndr/park/mcdebug.c`): the sdbm hash at 0x806d390 is 2 of 28; the original starts
  its `doloop` count with `add #0,r6` and branches `bt` to a separate return block where ours fills the delay slot
  (`for` forms tried; see `CDirNode::at`). `showdbglvl` (0x806e34c): 69 of 82, the `isprint` table load and the
  stack adjust are scheduled the other way round.
  The rest of the drafts there (scores of total halfwords): `mcAddCommand` (0x806d4a4, `acline_set_function`) 35 of
  140, every temporary after the `strcpy` sits one register higher in the original (r1 for the entry address, r6/r5
  for the reloads of the address-taken `e`) and its last `mcUnlockOut(2)` argument is set before the two stores;
  statement orders, a `lock` local and `== 2` forms tried. `mcCmdHelp` (0x806d69c) 12 of 102: only the push of the
  help text is scheduled after `mov #48,r4`; the two `found` calls need `__builtin_expect(e->help == 0, 0)` or
  crossjumping merges them. `mcName` (0x806d858) 11 of 84, the `"??????"` frame copy is scheduled differently (the
  original stores the length 6 first). `mcOpenChannel` (0x806d970) 134 of 320: needs `memcpy(buf, root, len)` with
  `len` a variable (a constant 19 is inlined) and an `int c = ch` copy for the names path; left is register
  allocation around `len + strlen(n) + 1`. `consoleReadLine` (0x806dc5c, needs the `char ch` prototype, which
  `mcCmdInput` takes as well) 19 of 92: the original if-converts the `EAGAIN` test into `r & ~-(errno == 11)`, so
  cse must not know `r == -1` there; every `r == -1 && errno == EAGAIN` form folds it. `mcFlushAll` (0x806de34) 185
  of 282: the write loop matches, the original lays the root-too-long path out as the fall-through of the length
  test. `mcAddWriteVector` (0x806e05c, needs `<sys/uio.h>`, `<sys/neutrino.h>`, `<sys/trace.h>`) 160 of 206: the
  original keeps `&mcVecCount` in r9 from the vector add to the flush test. `setdbglvl` (0x806e22c) 87 of 139: the
  original puts the jump table (halfword entries) and the case bodies after the epilogue; case orders tried.
  `mcGetBuffer` (0x806e610) 212 of 220: the first loop is not strength-reduced in the original (`mul.l` per
  iteration), ours is; case orders tried. `mcShowBuffers` (0x806ea04) 74 of 150: the original loads the
  `multicoreLog` address afresh for the first loop (r12) where ours reuses the one of the calls before it.
  `multicoreLog` (0x806ee38, `char` module) 35 of 76: the `va_start` save-area pointer is r3/r2 swapped, as in the
  `CTrace` printers. The `vsnprintf` writer `mcPut` (0x806eb98, `(char module, const char *fmt, va_list ap)`, the
  `va_list` passed by value on the stack; `mcWrite` calls it with two arguments, so the draft declares it as
  `mcPutV`): 252 of 296 with `len = 0` declared before the `mcGetBuffer` call; the original copies `p` into the
  register of `flags` for the `memcpy` source and keeps `room - n` and `p + n` apart; a `msg` copy, `end` pointer
  and declaration orders tried.
- `CBinaryParser::init` (0x806b3e4, draft `src/ndr/park/CBinaryParser.cc`): 60 of 82; the original keeps the
  `malloc` failure path inline and branches to the read path, ours does the reverse (the null test of a pointer is
  predicted false); `if`/`else` orders, a local and an `int` cast tried, `__builtin_expect` gives 48.
- `CTextParser` (draft `src/ndr/park/CTextParser.cc`): `init` (0x806b9b0) 104 of 126, the `malloc` null test
  laid out the other way round as in `CBinaryParser::init`; the parameter readers 0x806baac (2 values), 0x806bcf4 and
  0x806be34 (9 and 12 of 62, written with early returns: the original allocates the `token` address, the delimiter
  and `strtol` in r11/r10/r12, ours r12/r11/r10) and the list readers 0x806bb28/0x806bd70 (first drafts). The
  tokenizer 0x806d010 (C): 105 of 134, control flow close; the original loads `t->cur` before the null tests and
  compares the found flag with `== 1`. `next` (0x806cd88, token-name table 0x8093444 of 18 entries): 152 of 170,
  the flow matches but ours spills the token pointer to the frame where the original keeps it in r12.
  The parameter switch 0x806c48c: 432 of 456. The original lays the 0x16 case out right after the jump table, puts
  the size-error block after the epilogue, and reaches it with `bf; bra`. Ours puts 0x60 first; the source order of
  the cases does not move bb-reorder's layout. `includeConfig` 0x806c24c: 101 of 180. The original keeps `len`
  in r12 and spills the `malloc` size `len + 1` and the `read` result. Ours folds `len + 1` into `size - 1` and
  spills `len`. `parseMonitor` 0x806beb0 (180 of 208) and `parseCreate` 0x806c04c (231 of 254): the list arms
  match with the `strchr` result in a pointer local and a separate local for the list tokens. Register allocation is
  off: ours spills `this`, and the token functions land in other registers. The binary writer 0x806c81c: 644 of 683.
  The original places the 0x34 case before the shared `return 1` block, which pushes the size-error and range-check
  branches out of `bt` range (`bf; bra`); ours lays 0x34 out among the others, wherever the case is in the source.
  The escape reader 0x806d108 (`src/ndr/park/cfgtoken.c`): 205 of 217. The original lays the quoted and hex states
  out of line behind `tst`/`cmp/eq #1` with the start state inline, and keeps `high` in r9 next to the `sscanf`
  address in r10; `if` chains and a `switch` were tried.
- `CCommandProcessor` (drafts in `src/ndr/park/CConfig.cc`): `processCreate` (0x8069d00, constructor stubs sized to
  each class): 1117 of 1402 positionally. The compare tree and the case bodies line up,
  but our frame is 16 bytes where the original's is 20: it spills the `CSeAct` pointer next to the `CValue(0)`
  temporary. The error blocks are also placed differently. `processOperation` (0x8069b80): 67 of 106, one copy in
  the loop: the original moves the `member` result into r7 and calls `addOperand` through r0, ours passes r0
  straight on (a local for the operand and `while` forms tried). `processGroup` (0x806a7f0): 2 of 182, only the
  register of the `t[2]` reload after the loop (r9 in the original, ours r13); it needs the not-found arm first
  with one `return count` at the end and `int i = 0;` before `count = 0;`. `processMonitor` (0x806a95c): one insn,
  the original copies the `member` result into r4 before the `cast` call (`jsr; nop`), ours fills the delay slot
  with the copy from r11; the `setValues` `CValue` temporaries must stay in the call. `postProcess` (0x8069544):
  169 of 242, the calls and their order match; the original adds 0xd4 and 0x17c for `&mCmd.mProject` separately
  and regrename picks other registers.
- The trim helper 0x806d2c4 (`cfgTrim`, C, `src/ndr/park/cfgtoken.c`: strips the delimiter characters from both
  ends of a string): 85 of 100. The original keeps `end` in r7 and returns the early 0 straight in r0; `start = 0`
  set after `strlen` keeps it out of a callee-saved register, but `end`, `c` and the flag take other registers.
- `CDrEngine::instance` (0x8063518, draft in `src/ndr/park/COutDeadReckoning.cc`): 56 of 58, the `new CDrCore`
  null test lays the constructor call out of line as in the parked `CIDNodeList::add`. `COutDeadReckoning::send`
  (0x80638d0) 33 of 58: the original stores the command header (type, then two zero halfwords from two
  registers) in another order; store orders, `short` fields and an inline constructor tried. `CDrFrame::convert`
  (0x8063f6c, the clock drift compensation) 183 of 194: same blocks, but the original spills `senTime` to a stack
  slot and uses one register less for the result. `COutDeadReckoning::notify` (0x8063944, draft
  `src/ndr/park/COutDeadReckoning_notify.cc`): 404 of 606 (the original is 592). It needs
  `-fno-rerun-cse-after-loop` (the `get` buffers are read back through `@(r0,r14)`) and the operation-mode and
  command values as `unsigned` in `switch`es, with `0x20318` before `0x20319` (their 8-byte locals get the frame
  slots 0x378/0x380 in that order). Left: both `unknown` `debugErr` calls reload the value and share one block in
  the original; ours passes the switch register whenever the default comes first and the shared copy lands on the
  other side otherwise. All case orders of both inner switches and of the outer one tried.
- NavLibs sensor message codec (0x807c63c-0x807d040; `CNmeaOut::Read` 0x807cba4 is in `SensorMsg.cc`, drafts of
  the converter and writer in `src/ndr/park/SensorMsg.cc`, `sensorMsgSize` in `src/ndr/park/sensormsg.c`).
  `sensorMsgSize` (0x807cd34, `COutBase` calls it) 96 of 194: needs `size = len + 4` for types 21/31 (falling into
  the `+8` of 2/7/20); the case bodies come out in another order because crossjumping sends case 28 into case 23's
  tail where the original sends 23 into 28's. Source orders of the cases, a `?:` clamp and `int` forms tried.
  The byte-order converter 0x807c63c (`swap16`/`swap32` on each field per type, cases in reverse source order)
  matches its jump table and most case bodies (538 of 682 in order); left are register choices: the original keeps
  `swap16`/`swap32` in r11/r12 in case 28 with the constants `0x98` and 16 in r8/r9 that sched2 hoists to the case
  top, ours takes r8/r11 for the calls, and some sibcall tails jump through r3 where the original always uses r1, so
  crossjumping merges case 21/31 into the shared tail instead of 22/32. Pointer and `while (i--)` loop forms tried.
  The writer 0x807ceb8 (`CSenGps`' base: `this` with its `Log(fmt, ...)` slot 0, `CSenGps::Nmea` calls it) 102 of
  174: the byte loop needs a pointer set twice (`q = d; q += i;`) to stay unreduced; left are the out-of-line
  `sensorMsgSize` call for `n == 0` (ours keeps it inline: both successors of the test hold calls, so the call
  heuristic cancels to 50%) and the message pointer the original keeps in r13 apart from the frame pointer, with
  `this` spilled to the frame. Size-test shapes (`?:`, `&&`, a separate length, `<= 0`), a pointer local and an
  inline helper tried.
- `CDrCore` (0x8081658-0x8081b04, C++; draft `src/ndr/park/drcore.cc`): a table of 256 channel pointers (`prev`
  buffer, length, counter, period) that delta-codes each log stream against the previous one. `drCoreRun`
  (0x8081658, `LogStream` from `logstream.c`) 168 of 256: the header length is set as `n = 2; if (nbits == 7) n =
  1;` and `bitPut`'s address stays in r13, ours r11; `?:`, `2 - (nbits == 7)` and `if`/`else` forms tried.
- The multicore console helpers at 0x80898c8-0x8089c1c (draft `src/ndr/park/multicore.c`) look like C: the
  `&&`/`||` tests come out as `movt`/`and`/`tst` without the `extu.b` C++ adds, while `crc16` (0x8089fdc) is C++ (no
  `extu.w` of its `unsigned short` parameter). `aclineCommand` (0x80898c8): 20 of 174, the original copies
  `"acline"` to its frame array before loading `"ackey"`, ours interleaves both copies; C and C++, `-fno-builtin`,
  declaration orders and explicit sizes give the same 20. `openConsole` (0x8089a24): 141 of 254 as C, control flow
  matches; the original keeps `until` in r11 and the first `now` in r12, ours the other way
  round (declaration orders and an `until` copy tried). `waitInput` (0x8089c1c, `select` on the console and channel
  fds): 92 of 160; the original reloads the `consoleFd` address after `select` where ours keeps it in r11.
  slot and uses one register less for the result. `COutDeadReckoning::notify` (0x8063944) is not written.
- `COperator` (`CDiagState.cc`, vtable 0x8097af8, a `CComponent`) evaluates an operator list: operands and
  operator codes in `mArgs` (+108, an operator is the object itself with the code as key), the operand stack
  `mStack` (+0x88); slot 32 (0x80883f8) dispatches a code to the operator slots 33-37 (`opAnd`...). `notify`
  (0x8088afc, `src/ndr/park/CDiagState.cc`): 18 of 146 with the `CValue(1L)` named in its own scope; rerun cse
  merges the entry's 0x88 with the one loop.c hoists for `mStack`, the original keeps both (with
  `-fno-rerun-cse-after-loop` it is 4 off, but `opSub` then breaks); loop forms and statement orders tried.
  `CComponent::cast` and `CSeAct::cast` are linkonce copies at the end of `CServerSocketTask.cc`'s unit
  (0x80580b4, 0x80580dc) and defined there.
- The `CComponent`-unit operators (`opAnd`, `opOr`, `opNot`, `opSub`, `opDiv` in `CDiagState.cc`) combine
  `self->value(-1)` over a `TList<CIOSObject *>` of operands; `CValue` slots 36/37/41/42/43 are `asBool`,
  `asFloat`, `isNumeric`, `equals`, `greater`. `opAbs` (0x80889a8, draft in `src/ndr/park/CDiagState.cc`): 2 of
  102, the original's switch table also covers type 8 (as a plain `break` like 2/3/5), ours drops it and ends at 7;
  `return`, `default` and case-order forms tried. `CDiagState::check` (0x8088e94, same park file): 240 of 252 on a
  first draft; `mFail.greater(v)` is a direct (devirtualised) call on the member. The table dispatch at 0x80883fc
  starts mid-function in the bodies and is not written.

