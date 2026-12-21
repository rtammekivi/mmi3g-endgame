# j2c

The HMI's Java compiled ahead of time to native code: `tools/j2c.py` translates the bytecode of the whole program
(the HMI and J9's own class library, from `out/lsd/orig.jar`) to C, and `src/j2c/rt/` is the runtime that replaces the
J9 VM. Behaviour stays J9's because the class library is J9's own bytecode; only the VM part (natives, object model,
threads, GC) is ours. `main` only: the result is not byte identical to anything in the firmware.

## Running the tests

`nix develop -c python3 tools/j2c_test.py [Name...]`: every `src/j2c/tests/<Name>.java` is compiled with javac 1.4.2
`-target 1.1` against `out/lsd/orig.jar` (`tools/lsd.py gen --no-decompile` writes it), run on the host JDK, translated, built
with the host GCC and run; stdout and exit code must match. One line per test, logs in `out/j2c/<Name>/`
(`natives.txt` lists the natives the program reaches). Tests print only what J9 and the JDK agree on: class names,
not exception messages; numbers, not non-ASCII text (J9's default converter is ISO 8859-1 and prints `?`).

## On the car

`nix develop -c tools/j2c_car.sh [Name...]` builds the tests for the MMI (GCC 3.4.4, SH4, firmware `libc.so.2` and
`libm.so.2`) into `out/j2c/car/j2c/`, with `tests.jar`, `boot.jar` (the `java`, `javax` and `com/ibm` classes of
`orig.jar`) and `run.sh`. Push the files to `/fs/tmpfs/j2c/` and run `ksh /fs/tmpfs/j2c/run.sh`: each test runs
translated and on the car's J9 (`-jcl:foun10 -Xbootclasspath:boot.jar`), both under `nice -n 5`, and the outputs
are compared with each other and with the JDK; everything lands in `/fs/tmpfs/j2c/results/`. Nothing on the unit is
replaced and a reboot removes it. The translated binaries stop with exit 3 at `J2C_HEAP_MB` (default 16) of heap.
If J9 rejects the jar, `J9BOOT=/lsd/lsd.jxe` puts the firmware's jxe on the boot class path instead.

The HMI: `make fw-j2c` translates the rebuilt HMI (`out/build/lsd/lsd.jar`, the card's Java changes included)
into `out/build/j2c/lsd-j2c` (`tools/j2c_hmi.sh`, 24 MB) and packs `out/build/fw-j2c`: the card with J9 and
`lsd.jxe` in ifs-root replaced by its resources alone, deflated (`tools/jxe_res.py`, 0.5 MB; the runtime inflates
them at load) and `lsd-j2c` beside it. efs-system stays as on the J9 card (full: `pack_fw.sh` stops when an image
outgrows its flash slot), and `tools/ifs_room.py` checks that the IFS still unpacks clear of its compressed copy. `src/config/lsd.sh` runs
`/lsd/lsd-j2c` when it exists. On a J9 card the binary can live on the HDD (`/mnt/persistence/j2c/`) or an SD card
(`/fs/sd0/j2c/`, `/fs/sd1/j2c/`) instead, and `lsd.sh` starts it in place of J9 only when `/HBpersistence/j2c-once` (removed before the start: the next boot is J9 again) or
`/HBpersistence/j2c-on` exists and `/HBpersistence/j2c-failed` does not; it waits up to 60 s for the HDD or card.
When it exits, `j2c-failed` records the exit code and J9 starts as usual; its output is `lsd-j2c.log` beside it.
It takes the J9 options: `-D` properties, `-jxe:/lsd/lsd.jxe` for the resources, `-Xmx` (heap 5/4 of it, reserved but committed only as used: a collection runs once allocation passes live data plus `J2C_HEAP_SLACK_MB` (default 2) or half the live data, and returns free 64 KB grains above that). On the
host the HMI boots through every bundle and the JDSI registrations, then waits on DSI services nothing answers.

## Design

- Reachability is RTA from `main`, class initialisers and the runtime's roots (`ROOT_*` in `tools/j2c.py`): only
  reached methods are emitted, a virtual call whose instantiated receivers all run one method is a direct call.
- Each method is one C function `M_<class>__<name>__<descriptor>(J2cThread *t, ...)`. Stack slots and locals are C
  variables per index and kind (`s2_i`, `l3_a`); `jsr`/`ret` become a return-point id and a `switch`.
- Exceptions: the callee sets `t->exc` and returns; the caller checks after each call and jumps to the handler
  dispatch for that pc (`X<n>`), or returns (`XP`). Null, bounds and divide checks are explicit.
- Objects: `J2cObject` header (class, lock, identity hash) then the fields of every superclass in order;
  `S_<class>` structs, `K_<class>` class records with vtable, flattened interface list and itables.
- Natives are `src/j2c/rt/natives*.c`, named as the translator names them; a reached native with no implementation
  is a weak stub that prints `native not implemented` and throws `UnsatisfiedLinkError`. A `synchronized native`
  is called through a wrapper (`MS_`) that holds the monitor.
- Reflection: a reached string constant that names a class, or a package ending in `.` (every class below it), makes
  the class a root: initialised and, with a `()V` constructor, instantiated for `Class.newInstance` (`ctor0` in the
  class record). Properties files that reached code names (`"resources/bundles"`) are read for such names too.
- A reference to a class, method or field the image lacks throws `NoClassDefFoundError`, `NoSuchMethodError` or
  `NoSuchFieldError` where it runs, as J9 does; `linkage.txt` lists them.
- Bodies go to `gen_NNN.c` chunks of about 2 MB; null checks of one handler range share one throw block.
- Threads are pthreads (`thread.c`), one `J2cThread` each; `Thread.start` runs `run()`, then
  `uncaughtException` and `J9VMInternals.threadCleanup` as J9 does, and `main` waits for the non-daemon threads.
  Monitors are a mutex per object, allocated on first use (the object's `lock` word indexes the table);
  `wait`/`notify` keep a FIFO of waiters with a condition variable per thread, on the monotonic clock.
- GC (`gc.c`): non-moving mark-sweep over one heap of `J2C_HEAP_MB` (default 20, J9 runs the HMI with
  `-Xmx18432k`), size classes in 4 KB pages, large objects in page runs. Roots are the static reference fields
  (`j2c_static_refs`), literals, class objects, interned strings and every thread's registers and stack, scanned
  conservatively; objects are scanned conservatively, reference arrays exactly. Stop-the-world: loop heads poll
  `j2c_gc_pending`, and code that blocks (I/O, `sleep`, `wait`, contended monitors, class init) runs in the
  native state, which the collector does not wait for.
- References: a `WeakReference` or `PhantomReference` does not keep its referent alive; the collector clears it and
  a daemon thread enqueues it. A `SoftReference` is cleared only by the last collection before `OutOfMemoryError`.
  Objects of a class with a non-empty `finalize()` (`J2C_FINALIZE`) are listed at allocation; one the marking does
  not reach is kept alive and queued for a daemon finalizer thread.
- Thread priorities map Java 1..10 onto QNX around the main thread's priority (5 is unchanged); `J2C_PRIORITIES=0`
  turns them off. Objects JNI code creates stay GC roots until the native call returns.
- Member reflection: every used class carries its field table (`MF_`), and reflected or serializable classes their
  method table (`MM_`) with an invoker per signature shape that unboxes the arguments. Natives of classes outside
  the class library are JNI: the wrapper finds `Java_...` with `dlsym` in the libraries `System.loadLibrary`
  opened and calls it with the runtime's JNI function table (`jni.c`).
- Boot as J9: `String`, the system `ThreadGroup`, the main `Thread` (which runs `System.completeInitialization`
  and the class loaders), then `main`. J9 options are accepted: `-D` become system properties, `-jxe:<file>`
  (or `J2C_JXE`) loads the jxe's resources (everything but `rom.classes`) for the bootstrap loader's `Jxe`
  class path entry, `-X`, `-jcl:` and `-cp` are ignored.

## The HMI

`nix develop -c python3 tools/j2c.py --cp out/lsd/orig.jar --main de/dreisoft/lsd/LSD --out out/j2c/lsd` (startup
class from the jxe manifest; about 2 minutes) reaches 3545 classes and 36823 methods, 678 of the classes through
reflection, mostly the bundle activators in `resources/bundles.properties`. The 63 linkage errors are J9's too:
`initCause` in javac's `class$` helpers (not in J9's Foundation `Throwable`), the Windows simulator's `java.awt`
root window, `NLSTranscoder` and `SystemOutLogChannel`. `tools/j2c_sh4.sh out/j2c/lsd <exe>` builds it (devbox,
`J2C_JOBS=4`, under 3 minutes): 26.6 MB of SH4 code at `-Os`, the default (43.8 MB at `-O2` before the shared null
checks; `J2C_OPT` overrides).

The 366 reached natives: about 250 are J9 class library (`java.lang` and reflection, `java.io`, `java.util.zip`,
`java.net`, `com.ibm.oti.vm` jxe and resource access, threads); 95 are libhybrid's graphics (`fi.hybrid.hwg`,
`a2dg`, `commons`), 3 libsysutil (`mocca` trace) and 1 libjprof. DSI needs none: `QMPTransport` opens `/dev/dsi`
paths with `FileInputStream` and `FileOutputStream`. libhybrid, libsysutil and libjprof are JNI libraries we
have the source of, so a JNI function table in the runtime can call them unchanged.

## Facts to take from J9 on the car

- `System.getEncoding(0..3)` and `getPropertyList()`: the values in `natives.c` are placeholders.
- The detail messages J9's VM puts in the exceptions it raises itself (array index, divide by zero, class cast).
- `VM.useNativesImpl()` (ours: false, so the converters run their Java paths) and `BinarySearch` (Harmony's
  algorithm, not confirmed against J9's native).
- Identity hash codes are a xorshift sequence; J9's differ, so anything ordered by `Object.hashCode` may differ.

## Phases

0. Translator, single-threaded runtime without GC, J9 class library, tests against the host JDK on x86-64 Linux.
1. Bytecode and class library coverage: more tests, random program generation, the class library's natives.
2. Threads and monitors on QNX pthreads, `wait`/`notify`, priorities; GC (non-moving mark-sweep, conservative stacks).
3. The HMI in the VM against a fake `/dev/dsi` server replaying recorded traffic; reflection and `Class.forName`
   tables from the image.
4. SH-4A build with the QNX GCC, run on the car beside stock J9 (selected from `lsd.sh`), replay compared.
