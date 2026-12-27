# ndr

Navigation dead reckoning (`usr/bin/ndr`), the only client of `/dev/flexgps`; it serves `/dev/ndr`. C++ against
libecpp-ne (no exceptions, no RTTI). `make ndr hnav` links firmware asm with the C objects of `layout/ndr.cobjects`.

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
- `main`'s object ends with the linkonce copies of `CIOSObject`'s inline `mode()` and `reconstruct()` (0x8043568,
  0x804357a) that every vtable uses: `CIOSObject_inline.cc`, an object of its own after `main.cc`.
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
- The list units (`CIOSObject.cc` and every `TList<T>` copy) are built without the second cse pass
  (`-fno-rerun-cse-after-loop`), `CIOSObject.cc` with `-funswitch-loops` too; try both on a parked loop. The
  build reads flags from the unit's `layout/ndr.cobjects` line, `ndrcheck.py` from its `cflags` comment: change both. List entries have constructors:
  `Entry e(key, obj)` and `Entry e(mData[n])` give the store order that separate member assignments do not.
- `-fno-rerun-cse-after-loop` is the whole project's flag: every unit matches with it except one function each in `CDiagState.cc`,
  `CHfsDevice.cc` and `CIOSRoot.cc` (0x80886ec, 0x808453c, 0x8048e1c). Use it for every parked function; most drafts here were tuned
  without it, so a plain rewrite does better than the draft. An address loaded again in or behind a loop is its sign.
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
  startup object 0x201ed, else `CIOS::iosWrite`): 99 of 316 (209 with the types of the headers) with
  `addClient` as `void` and `removeListener(l, arg)` and `removeNotification` as `int`, as a `switch` with `ret = -1` returned once and the
  error-object test as `cast(...) != 0` first; the startup object's slots 31/32 are its own
  (`setNotification(id, obj)`), not `CContainer::addMember`. Left are
  register picks, all of them rename ticks. With `-fno-rerun-cse-after-loop`, `addClient`/`removeClient` as the headers have them or `void`, and both
  `setNotification` and `removeNotification` as `int`, the two calls get the original's r12/r0 (the call block is crossjumped, so r0 is
  live out of the load's block), but `ret = 0` then joins that block and is scheduled ahead of the call; the original has it in a block of
  its own. Return types of every callee, `goto`, early `return 0`, inline helpers and `do`/`while (0)` around the call tried. `receive`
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
  +0xd4) and the main thread's id and loop count (+0xf0). The id dump (`dumpIds.cc`, 0x8048f8c) sorts lists with two local
  insertion sorts over the 8- and 12-byte entries (0x8048e1c, 0x8048ef8).
- `CStartup.cc` is the unit at 0x8049e08: the "NDR system entry" container (`CNdrSystem`, id 0x7c000000, a
  singleton; `main` calls its `instance` and `stop`), the command-line parser singleton `CCmdLine` (`parse`
  0x804b078 is parked) and `CStartup`, a `CIOSObject` with a member list (+108),
  a timer handle (+0x88) and period (+0x8c), whose `run` steps its value through stage 1 to 3 and returns 1
  when a stage fails.
- `CStorageQueue` (`CStorage.cc`, `CContainer` plus `CThreadOwner` at +140): the `CThread`, a queue
  `TList<CIOSObject *>` (+212), a `CSemaphore` (+240), a stop flag and a `CMutex` (+256); its thread hands each
  queued object to the listeners. `CStorage` (same unit, a `CContainer`) keeps values in files: ten path parts
  (+140), the directory (+180, 1 KB) and two flags (+0x4b4). The unit has no `TList` copy of its own: it calls
  `CContainer.cc`'s, so the source declares `extern template class TList<CIOSObject *>;` and maps those members.
- `COutNotify` (`COutNotify.cc`, a `CContainer` with its clients in a `TList<CIOSObject *>` at +140) packs each
  changed value into a type-11 list value and sends it to `/dev/ndr` (`CResMgr::send`, device "NOTIFY").
- `CResMgr` (`CResMgr.cc`) is the `/dev/ndr` resource manager, a singleton (0x80a3c40, guard 0x80a3c38): device
  limit (+4), dispatch handle (+8), timer (+156), devices in a `TList<CIOSObject *>` (+160, invalid object
  0x80a3a08), a pulse event (+0xbc) and a connection id (+0xc8). The run flag 0x809a8ec is `volatile`. A device
  attribute is an `iofunc_attr_t` (88 bytes) with three notify entries, its client count (+124) and its value
  queue (+128); the OCB adds a queue read handle (+24). The OCB adds a reply id (+28), a blocked counter (+32) and a
  `CMutex` (+40); a device keeps its pulse code (+112), its OCBs in a `CArray` (+120) and its `CValueQueue` (+128). The open,
  close, notify, stat, unblock, pulse and `ENOSYS` callbacks, OCB allocation, `detachAll`, `sendReadReply` and
  `findDevice` are C; write, devctl and the device classes are not written.
- `CInLVM` (`CInLVM.cc`, `CContainer` plus `CThreadOwner` at +140) talks to the LVM process: its `CThread`, a
  `FILE *` and fd (+0xd4), command and pending queues (`TList<CIOSObject *>` +0xf68, +0xf84), the version and
  variant strings it reads at start (+0x102c, +0x142c, 1 KB each) and a `sem_t` (+0x18b4). The command, file and
  version handlers (0x8053f20-0x8055fbc) are partly written: `requestLVMPackage` (0x8054e18) is C. Drafts in
  `src/ndr/park/CInLVM_*.cc` (paste into `CInLVM.cc`):
  `processInput` (0x80555c8, `CInLVM_processInput.cc`, needs `<sys/select.h>`): 492 of
  638, every block and instruction there, mostly registers left. The `*` before the line end is stripped through a pointer
  (`char *e = &m15c[len - 4]`), the `fgets` result is stored as the null `mFile`, case 205 needs a dead assignment to get its own
  test, and the frame puts a case with a `CValue` temporary before 206 and 206 before 202. The case order that gives the original's
  registers is open (a hill climb over the ten cases stops here; no arm comes out exact as the first one either, so something ahead
  of the `switch` differs too; the outer `if`s inverted are worse).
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
  (0x805fc00) dispatches on the value id to the senders. The "-40 C" format has a
  non-ASCII byte and is used as `d_0808fb94`.
- The NavLibs dead-reckoning block (0x806f760-0x807c62c) is built like `GpsNormalizer.cc` but with inlining on:
  `-fno-rerun-cse-after-loop -funswitch-loops -fweb` on top of the ndr flags (the `cflags` comment and the
  `layout/ndr.cobjects` line of each of its sources), which with `-frename-registers` is GCC 3.4's `-O3` without
  `-finline-functions`. `-fweb` splits a variable's independent live ranges (the `va_start` walker of `CSenGps::Log`,
  `CheckHeading`'s range copy); `iffChecksum`'s `swap` test sits before two loops (unswitching). Harman's units
  are not built with them (`-fweb` breaks one function each in `CResMgr.cc` and `CHfsNodes.cc`). Single floats under `-m4` switch `fpscr` through `__fpscr_values` (0x809a92c); float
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
  logger (0x8071c9c).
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
  record (a `GpsData` at +0x14, `GpsNormalizer.h`; its constructor value-initializes it, `mHeights` and `m204`) and checks it: ranges, a three-sample height jump filter, the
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
- `WheelData` (`WheelData.cc`, 0x807a44c-0x807a9b8, the sensor object's +0x4f4 record that `CWheelSensor` fills as
  `WheelOut`) keeps a 10-entry ring of speed, tick and time samples (+0x2c, +0x54, +0x7c; count +0xa4, index +0xa6)
  that `Average` (0x807a5a4, tail-called by `Set`) turns into the smoothed speed and acceleration; `CStill` lives in
  the same unit. The ring arrays are value-initialized in the constructor's mem-initializers (`m2c()`), which g++
  clears in 8-byte pairs of zero registers.
- `CSenGps` (`SenGps.cc`, vtable 0x8095744, ctor 0x807bae8) is the DR GPS side: a one-slot varargs logger
  (0x807bc1c), a NavLibs Sensors object at +4 (ctor 0x807c62c) and a `GpsNormalizer` at +8. Its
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
  `CConfigLogger` output first.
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
  The static initializer and its `_GLOBAL__I`/`_D` wrappers are plain functions at the end of each source
  (`staticInit(init, prio)`), one `if (int c = (prio == 0xffff) & (init == 1))` per object; a type token is
  `newType()` (counter 0x80994c8). Most of them start four bytes before the entry `ndr.bodies` had (its pool's
  `0xffff` load and `mov r4,r0` were an orphan range of the `_GLOBAL__I`).

## Parked

A draft named here as `src/ndr/park/<file>` is the function as it scored, to paste into its unit (the
`asmtree-syms` line goes into the unit's own); entries without one keep only the note.


- `CInCh5::fileSimu` (0x8060f70): the static `last` initialiser calls `getTimeMs` through its own register and
  returns ahead of the main path's address load; ours shares one callee-saved register for both calls.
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
- There is no `COutNavCore` class: `OutNavCore` is the name the startup function (0x804ba28) gives a `COutBase`
  object, whose handler prints the `COutNavCore` messages. ndr has no fusion, odometry or map-matching classes
  (navcore does that); its computation side is the `CProcessCh5*`/`CProcessGPS*` processors.
- `CProcessCh5::processSpeedoPulse` and the setters around it use `CValue::assign` (returns `CValue &`; as `void
  setUShort` the address lands in another register). Single-bit flags come from an inline helper (`bitSet`), whose
  `(v & mask) != 0` is not folded to a shift.
- `CValue` (`CValue.cc`, 0x80469d0-0x80489c4): `doSet(type, sub, size, data)` (0x80470fc) stores a value through a
  realloc of the header and calls the virtual `update`, `touch` stamps `sub` with the time; every setter is
  `doSet` plus `touch`. The constructors that only `CValue.cc` uses and `setBytes`'s `int` return are behind
  `CVALUE_IMPL`: callers elsewhere resolve `CValue(int)` and the `void` `setBytes` as before.
- `CMutex::init` (0x80822e8, empty) has a file of its own: in `CMutex.cc` GCC marks it const and drops its calls.
- `CResMgr`: `devctl` (0x8082d3c, dcmds 0xc0040502-0xc004050a on the IOS singleton 0x8049ea8 and a stack `CTransTel`,
  vtable 0x8090ee8, ctor 0x8064a00, dtor 0x8064a24): 59 of 438; the shapes are the `(buf != 0 && n > 0) != 0`
  test, each `CTransTel` call chain as one expression (`CIOS::instance()->iosRead(t.id(), t.type(), t.len(),
  t.payload(), &buf)`) and `ret_val` stored before `nbytes`. Left: the result variable gets frame slot 16 and
  case 0xc0040508's spilled `instance()` slot 20, swapped against the original; declaration order, a named
  temporary and `volatile` tried. Draft: `CResMgr_devctl.cc`.
- `GpsNormalizer::navSvinfo` (0x807fd74, draft `src/ndr/park/GpsNormalizer_navSvinfo.cc`; 4.2.0
  keeps the largest residual instead of vdev-flexgps' median and counts `m_satCount` per channel): block order
  and every instruction of the loop match when each quality byte goes through an `int` local (with `-funswitch-loops`). Left: the
  original's loop pass counts 10-23 more insns, so it leaves the address of `m_satQ5` in the loop (frame 44, ours 48), and it
  keeps the constant 1 in r13 and one zero register for the short and int stores. A `bool` accessor `quality(i) >= n` gives
  the frame but not the compares; struct and pointer forms of the message, uchar/short temporaries and store orders tried. Moving it into
  `GpsNormalizer.cc` also moves `UbxNavSVINFO`'s D1 mapping there from `UbxMessage.cc`. `navTimeutc` is in its own file
  because `handleNav` picks r7 for one tail call with only `navTimeutc` added to the unit; it belongs there with `navSvinfo`.
- The escape reader 0x806d108 (`src/ndr/park/cfgtoken.c`): 4 of 222 with the `switch` in the order 0, `default`, 1, the high
  nibble arm first and `n++` ahead of the store. Left: the two flags of the first `' '`/`'\b'` test have r3 and r5 swapped, so the original
  used r3 for something before it. Declaration orders, `c`'s type and scope, forms of the `case 0` body, `break` for `continue` and
  inline helpers tried. Also ruled out: `goto` forms of the arms and copies of the parameters. In a rename replay r3 is either
  taken by a chain of the entry block that later vanishes, or the second flag has it before renaming.
- `CDrCore` (0x8081658-0x8081b04, C++): a table of 256 channel pointers (`prev`
  buffer, length, counter, period); `run` delta-codes each log stream (`LogStream` from `logstream.c`) against the previous one.
- `COperator` (`CDiagState.cc`, vtable 0x8097af8, a `CComponent`) evaluates an operator list: operands and
  operator codes in `mArgs` (+108, an operator is the object itself with the code as key), the operand stack
  `mStack` (+0x88); slot 32 (0x80883f8) dispatches a code to the operator slots 33-37 (`opAnd`...). `notify`
  (0x8088afc) is in `COperator_notify.cc` (`-fno-rerun-cse-after-loop`).
  `CComponent::cast` and `CSeAct::cast` are linkonce copies at the end of `CServerSocketTask.cc`'s unit
  (0x80580b4, 0x80580dc) and defined there.
- The `CComponent`-unit operators (`opAnd`, `opOr`, `opNot`, `opSub`, `opDiv`, `opAbs` in `CDiagState.cc`) combine
  `self->value(-1)` over a `TList<CIOSObject *>` of operands; `CValue` slots 36/37/41/42/43 are `asBool`,
  `asFloat`, `isNumeric`, `equals`, `greater`. `COperator::evaluate` (0x80883f8,
  listed as 0x80883fc in `ndr.bodies`) matched 0/84 in `CDiagState.cc` with devirtualised
  `CIOSErrorObject::value(-1)` on `default:`.

### Parked retry notes (neon3)
- `CResMgr::devctl` (0x8082d3c): flag sweeps (`-fweb`, `-fno-rerun-cse-after-loop`,
  `-fno-cse-follow-jumps`, `-fno-cse-skip-blocks`, C vs C++) and minor structural variants did not close its gap; `void setPayload`
  brings it to 51 of 438, with the frame slots 16 and 20 swapped. Reload numbers never-allocated pseudos first, so the
  original's result variable had a register in global alloc and was evicted in reload. `-fweb` with the result reused for
  `iofunc_devctl_default`'s return, a local `ios` pointer and the forms of the `ret`/`len` stores give nothing.

