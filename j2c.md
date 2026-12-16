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

## Design

- Reachability is RTA from `main`, class initialisers and the runtime's roots (`ROOT_*` in `tools/j2c.py`): only
  reached methods are emitted, a virtual call whose instantiated receivers all run one method is a direct call.
- Each method is one C function `M_<class>__<name>__<descriptor>(J2cThread *t, ...)`. Stack slots and locals are C
  variables per index and kind (`s2_i`, `l3_a`); `jsr`/`ret` become a return-point id and a `switch`.
- Exceptions: the callee sets `t->exc` and returns; the caller checks after each call and jumps to the handler
  dispatch for that pc (`X<n>`), or returns (`XP`). Null, bounds and divide checks are explicit.
- Objects: `J2cObject` header (class, lock, identity hash) then the fields of every superclass in order;
  `S_<class>` structs, `K_<class>` class records with vtable, flattened interface list and itables.
- Natives are `src/j2c/rt/natives.c`, named as the translator names them; a reached native with no implementation
  is a weak stub that stops with `native not implemented`.

## Facts to take from J9 on the car

- `System.getEncoding(0..3)` and `getPropertyList()`: the values in `natives.c` are placeholders.
- The detail messages J9's VM puts in the exceptions it raises itself (array index, divide by zero, class cast).
- `VM.useNativesImpl()` (ours: false, so the converters run their Java paths) and `BinarySearch` (Harmony's
  algorithm, not confirmed against J9's native).
- Identity hash codes are a xorshift sequence; J9's differ, so anything ordered by `Object.hashCode` may differ.

## Phases

0. Translator, single-threaded runtime without GC, J9 class library, tests against the host JDK on x86-64 Linux.
1. Bytecode and class library coverage: more tests, random program generation, the class library's natives.
2. Threads and monitors on QNX pthreads, `wait`/`notify`, priorities; GC (non-moving mark-sweep, conservative stacks);
   run in the QNX 6.3 VM (`../qnx-vm`).
3. The HMI in the VM against a fake `/dev/dsi` server replaying recorded traffic; reflection and `Class.forName`
   tables from the image.
4. SH-4A build with the QNX GCC, run on the car beside stock J9 (selected from `lsd.sh`), replay compared.
