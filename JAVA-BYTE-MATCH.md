# Matching firmware Java byte for byte

How Java code in the firmware is rebuilt from source into the same bytecode as the original, written as the procedure
to follow. The HMI in `lsd.jxe` (`src/lsd/`, `src/lsd-harman/`, `tools/lsd.py`, README.md Java HMI) is the worked example.

## Java in the firmware

| Component | Where | Form | State |
|---|---|---|---|
| HMI (`de.audi`, `com.harmanbecker`, `org.dsi`) | `ifs-root/lsd/lsd.jxe` | J9 ROM image | `src/lsd/` (Audi), `src/lsd-harman/` (Harman): every ROM class equal to the image (`tools/jxe_romcmp.py`) |
| Libraries (J9 class library, 3SOFT OSGi `de.dreisoft`, Hybrid Graphics `fi.hybrid`, `org.osgi`) | same image | J9 ROM image | original classes copied into `lsd.jar`; `src/lib/` is reference only |
| `DSITracer.jar` (`de.audi.tghu`, emulator/key panel/tracing) | `efs-system/lsd/` | jar of class files (major 45, no debug info) | `src/dsitracer/` plus patched upstream Ant 1.6.5 and Commons Codec 1.3 sources (`patches/dsitracer/`), `tools/dsitracer.py`: jar byte identical |
| 3GP (MU9498): `lsd.jxe` per variant, `texts.jar`, `TestFramework.jar`, `AppDevelopment.jar`, `myaudiconnect_nodataconnect.jar` | `firmware/3gp-k0942/` | image and jars | out of scope |

## Targets

- ROM image (`.jxe`): every class compiled from source is graded `same` by the comparator (`tools/lsd.py compare`):
  identical code for every method against the image unpacked by jxe2jar. `layout` (same control flow, different block
  order or local slots) and `equiv` (same statements) are progress, not done. The image itself cannot be byte
  identical: jar2jxe leaves bytes it never writes (byte 16 of every ROM method header, header word 25, padding) holding
  copies of earlier input class file bytes, and the vendor's class files (constant pool layout, debug attributes
  stripped by `-nog`) are not recoverable.
- Jar: the class files are the vendor's own, so the target is the whole class file (constant pool order, member and
  attribute order) and then the jar (entry order, timestamps, compression). A jar is also the best place to identify
  the original compiler: its constant pool order and `goto` layout are visible directly.
- Running on the unit: only what the VM executes has to match, and comparing the classes unpacked by jxe2jar shows it.
  The image on the unit is always written by IBM's jar2jxe with `-verify`, so it is well formed for any input, and the
  VM never reads the unwritten bytes. jxe2jar keeps everything the VM runs from a class file: members, flags, code,
  max stack and locals, handlers, `throws`, static constant values (`tools/jxe_roundtrip.py`, below). A `javap`
  match (`same`) is therefore enough to run; byte matching is only needed to show the source reproduces the original.

Compiler for the HMI: Sun javac 1.4.2_19 `-source 1.2 -target 1.1 -g` against the original libraries, unpatched
(`sun-jdk-1_4_2` in `nix/toolchains.nix`: `tools.jar` run on the Java 8 VM, its `rt.jar` after the original libraries
on the boot class path). `-g` matters: the firmware was compiled with debug info, which the romizer's `-nog` dropped,
and a local's debug range ends its scope where jumps are resolved (`-g:none` leaves 435 methods with other `goto`s).
`strip_debug` in `tools/lsd.py` drops the debug attributes right after compiling, so `lsd.jar` and the romize steps
see none (jar2jxe writes none into the image, with or without `-nog`).
`TARGETS` in `tools/lsd.py` lists files the firmware compiled for a later target (`DSILog.java` 1.4: outer instance
stored before the superclass constructor; `IRootWindowImplWin.java` 1.2: methods named by the receiver's type,
inherited fields written `super.f` to keep the declaring class). javac 1.5.0 (`sun-jdk-1_5_0`, the GA `tools.jar` from the 1.5.0_22 Windows installer's base image) compiled the Harman code,
kept apart in `src/lsd-harman/` (`com/harmanbecker`, `org/dsi`), and the two navigation map files in `JAVAC_1_5`. Its tells against
1.4.2: a wide `iinc` for `n += 256` (1.4.2 writes `iload; sipush; iadd; istore` for any constant outside -128..127 and
jar2jxe leaves that alone), the exit `goto` kept after a `synchronized` block that ends an `if` branch, and a second
`checkcast` for `(T)(e.clone())`. javac 5 for everything is worse (24 methods with `finally` laid out differently, 8
anonymous classes numbered differently against 1).

Compiler for `DSITracer.jar`: javac 1.5.0 `-g:none -source 1.2 -target 1.1` (the manifest names Ant 1.6.5 on
1.5.0_16, which is not in Nix; 1.5.0 GA and 1.5.0_22 both reproduce every class). The jar is Ant 1.6.5's: `META-INF/` first with the extra field
`fe ca 00 00`, then `META-INF/MANIFEST.MF`, then every directory and then every file, each group in sorted order.
Directories are stored, files deflated (zlib level 6, window -15, memLevel 8), with no data descriptors. Version made
by is 0x314 and version needed is 10. External attributes are `040755 << 16 | 0x10` for directories and `0100644 << 16`
for files. Timestamps are the build's DOS times: one for the files and directories, a later one for the manifest, and
the latest for `META-INF/`. The order of member classes in the outer class's `InnerClasses` is the reverse of their
declaration order, so a class that only differs there needs its nested classes reordered.

The source shapes and comparator rules below were found with javac 8 (`-g:none`, patched to choose `jsr` per `try`),
the compiler used before; where they say "javac 8" they describe that compiler, and a shape written to work around it
may be simpler under 1.4.2. To try another compiler, swap `JAVAC` in `tools/lsd.py` and run `build` and `compare`: it
takes a few seconds to compile and the grades show the fit.

## Loop

1. Pick a group of non-identical methods: `out/lsd/methods.txt` lists each with its grade; classify them by what
   differs (only local slot numbers, opcode multiset delta, branch shape) and take the largest group.
2. Look at both sides: `tools/lsd.py check -d src/lsd/<File>.java` (or `src/lsd-harman/`) prints the grades and the javap diff. Find the
   source shape the original was compiled from; the decompiler output in `src/lsd/` is only one of many sources for
   the same behaviour.
3. Change the source. For a pattern that repeats, script the rewrite and run it file by file: compile the file, score
   every method as (grade, number of differing bytecode lines), keep the rewrite in a method only if that method's score
   drops and no other method's score rises, revert it otherwise. Neutral rewrites are reverted too: they may move a
   method away from the original form.
4. Where several orders are possible (declaration runs, which cast to drop) try each alternative alone and keep the
   one that scores best.
   `tools/lsd_vcheck.py [-d] src/lsd/<File>.java ...` takes single files through the `jxe --vendor` class rewrites and
   compares them with the original instruction by instruction: `same` there is a class that romizes equal to the image
   (it ignores constant pool contents and method flags, so `tools/jxe_romcmp.py -v` on the full image is the final judge). It needs
   `out/lsd/lsd.jar` and `renamed.txt` from a full run; run `compare` before `jxe --vendor`.
5. Full `tools/lsd.py build` and `compare` (about 6 minutes). No method may get worse, `0 differ`,
   `locks.txt` empty. Commit per pattern with the new counts.

## Decompiler shapes and what the original was

| Decompiled | Original | Bytecode tell |
|---|---|---|
| `if (c) continue;` / `return;` / `break;` then the rest of the block | `if (!c) { rest }` | extra `goto`, inverted branch |
| `for (...; i < n && c; ++i)` | `for (...; i < n; ++i) { if (!c) break; ... }` | `if_icmpeq` + `goto` to the loop exit at the top of the body instead of a second loop test |
| `int n = 0; for (int i = 0; n != -1 && i < a.length; i += n) { n = read(a, i, ...); }` | `int n; int i = n = 0; while (n != -1) { if (i >= a.length) { break; } n = read(a, i, ...); i += n; }` | `if_icmplt` + `goto` to the exit after the loop test; `iconst_0; dup; istore; istore` |
| `if (c) { s; continue; } rest` at the end of a loop body | `if (c) { s } else { rest }` | jump straight to the loop head |
| `if (a[i] == null \|\| x != y \|\| ...) continue; rest` | `if (a[i] == null) continue; if (x == y && ...) { rest }` (the null test stays a `continue`) | `ifnonnull` + `goto` to the loop end, then the conjunction |
| `if (c) break; s` in a loop body | `if (!c) { s } else { break; }` | `ifeq` + `goto` to the exit instead of one `ifne` to the exit (the `break` after the then-part's `goto` takes over the pending jump) |
| `if (a \|\| b) break; rest` ending a loop body | `if (!a && !b) { rest; continue; } break;` | `iflt` + `goto` to the exit instead of `ifge` |
| `if (c) { T v; ...; break; } break;` in a switch case | `if (c) { T v; ... } break;` | jumps inside the block go to the shared `break` (a `goto` to the switch end) instead of the end |
| `blockN: { try { if (a) { ...; break blockN; } if (b) return x; ... } catch ... } return 0;` | `try { if (a) { ... } else if (b) { return x; } ... } catch ... return 0;` | exception ranges split at every `goto` (javac 8 gaps jumps that leave a `try`); the original's are split only at returns |
| `case X: { if (a) { s; break; } if (b) { t; break; } if (c) { u; break; } break; }` | `case X: { if (!a) { if (!b) { if (c) { u } } else { t } } else { s } break; }` | branch senses and block order: the original tests `a` first with the rest as its then-part |
| `if (!a) { s; break; } T v = ...; if (b) { t } else { u } break;` in a switch case | `if (!a) { s; break; } else { T v = ...; if (b) { t } else { u } } break;` | the `goto` ending `t` goes to the case's closing `goto` (the end of `v`'s scope flushes it there) instead of the switch end |
| `if (!c) break; s; break;` in a switch case | `if (c) { s } break;` | `ifne` + `goto` instead of `ifeq` |
| declarations hoisted to the top, in any order | declared in the order (and block) that gives the original slots | slot numbers only |
| loop variable declared in the loop body | declared before the loop (`T v = null;` where the original stores `aconst_null`) | slot numbers, `aconst_null`/`astore` before the loop |
| `T[] a = new T[]{x, y}` where the original stores `a` and reloads it per element | `T[] a = new T[2]; a[0] = x; a[1] = y;` (decide per array: an initializer the original kept has `dup` per element and the `astore` at the end) | `dup` per element instead of `aload` |
| `(a[i] = new T()).m(x)` | `a[i] = new T(); a[i].m(x);` | `dup_x2` instead of `aaload` |
| `int v = this.f; this.f = v - v % x;` | `this.f = this.f - this.f % x;` | `aload_0; dup; getfield; dup` (the romizer's dups) instead of a local |
| `int t = n; this.a[t] = this.a[t] - 1;`, `int[] a = this.a; ++a[n];` | `--this.a[n];` | `dup2; iaload; iconst_1; isub; iastore` instead of a temporary |
| `this.f = ++n;` | `++n; this.f = n;` | `iinc` before the `aload_0` instead of after |
| `this.f = this.f + 1; this.f = this.f % 3;` | `this.f = ++this.f % 3;` | `aload_0; dup; dup; getfield; ...; dup_x1; putfield` |
| `(this.f = new T()).m();`, `(C.sf = this).m();` | `this.f = new T(); this.f.m();`, `C.sf = this; this.m();` | `getfield` (or `aload_0`) after the store instead of `dup_x1` |
| `Object object;` reused for unrelated values, used through casts `((HWGManager)object).m()` | a typed local per value, declared where it is assigned (`HWGManager hWGManager = ...;`) | no `checkcast` per use, and the original slots |
| `T t; (t = (T)this.q).m();` with `t` unused afterwards | `((T)this.q).m();` | no store at all; such decompiler temporaries also shift every later slot |
| `final int n = 0; log(n); start(n);` with the uses folded to `iconst_0` but an `istore` of `n` in the original | `int n = 0; log(0L); start(0);` (the local unused) | the firmware's compiler kept the store of a constant local (debug info); javac 8 with `-g:none` drops it |
| `final String msg = "..."; System.err.println(msg);` where the original stores and reloads `msg` | `String msg = "...";` (no `final`) | the decompiler's `final` makes a constant variable, which javac 8 folds with no store |
| `this.a = 16; this.b = 16;` | `this.b = this.a = 16;` (chains of three or four fields too; the first `putfield` is the innermost assignment) | `dup_x1` |
| `((T)(expr)).m()`, `f((T)(x.get(i)))` | `((T)expr).m()` without the parentheses around the operand | a second `checkcast` (javac 8 casts twice when the operand is parenthesized and not already `T`) |
| casts around values already of that type: `(int[])arr`, `(Throwable)null`, `(boolean)false` | no cast | extra `checkcast` (javac 8 emits it) |
| `T o = this.mutex; synchronized (o)` | `synchronized (this.mutex)` | one monitor temp instead of two locals |
| `x = r < 0 ? 0 : (r < n ? r : n - 1);` | `x = r >= 0 ? (r < n ? r : n - 1) : 0;` (the value at the conditional jump's target is the `else` arm) | `iflt` + the nested arm first instead of `ifge` |
| `getMethod("m", (Class[])null)`, `invoke(o, (Object[])null)` | a bare `null` argument (javac 1.5 warns and passes it as the array) | `checkcast` after `aconst_null` |
| `T v = c ? a() : b();` where the original stores in both arms | `T v; if (c) { v = a(); } else { v = b(); }` | a store per arm instead of one after the join |
| `if (!b) return; x();` where the original has `iconst_1; if_icmpne` | `if (b == true) { x(); }` | `ifne` + `return` instead of a compare with `true` |
| `if (c) return false; return true;` | `return !c;` | `iconst_1`/`goto`/`iconst_0` instead of two returns |
| `((T)e).m(x);` with nothing stored | `T v; (v = (T)e).m(x);` | `dup`/`astore` before the call |
| `T x;` hoisted above other declarations | `T x;` (or `T x = e;`) where it is first used | slot numbers only |
| one supertype variable for several branches plus casts at each call | a typed variable per branch: `T v; (v = new T(x)).encodePayload(out);` | `checkcast` after `dup`/`astore` |
| arguments evaluated into locals before a call | expressions inline | extra `store`/`load` pairs |
| `?1:0` ints, ternaries, single-return rewrites | booleans, `if`/`else`, returns where they were | branch shape |
| field initializers in another order | declaration order of the original `<init>` | `<init>` order |
| `(T[])e` | `(T[])(Object)e` (outside `jdsi` and `mocca`) | javac 8 emits `checkcast` twice for a cast to an array type |
| captured locals named `n`, `string` | the original local names | `val$name` fields of the anonymous class |
| `T[] a = new T[]{e};` | `T[] a = new T[1]; a[0] = e;` | `dup; astore` right after `anewarray` |
| `!x.m()`, `x.m()` as a condition (DSI code: `com/harmanbecker`) | `false == x.m()`, `false != x.m()` | `iconst_0` and `if_icmp` instead of `ifeq`/`ifne` |
| `if (!c) throw ...; rest; return v;` (DSI code) | `if (c) { rest } else { throw ...; }` and one `return` | the throw after the normal path |
| a local initialized from a field and used once: `List l = this.f; l.m(l.size())` | `this.f.m(this.f.size())` | `getfield; dup` (repeated field load) |
| `x.getMessage()` on an exception in `DSILog` (compiled `-target 1.4`) | `((Throwable)x).getMessage()` | method named by its declaring class |
| `case N: { T v = ...; }` in every case | cases without braces: case locals share the switch scope, so each new one takes the next slot and a later case reuses an earlier variable | slots growing from case to case |
| `int nK = f(n2);` in many braced cases, all at one slot below the other cases' locals | one `int v;` declared before the `try`/`switch`, assigned in each case | the same slot in every case, lower than the case locals |
| a fresh local for a re-computed value (`T b = f(a)`) | the same variable reassigned (`a = f(a)`, `arr = insert(arr)`) | one slot instead of two |
| a loop-local or loop-header local (`for (int n = s.size(), i = 0; ...)`) | declared before the loop in the original order (`int n = s.size(); T v; for (int i = 0; ...)`) | slot numbers only |
| first locals of a method at slot 5 with nothing in 1-4 | unused locals declared first (two `long`s) | slot numbers only |
| `x.getGUIHandler().itemSelected(...)` on an interface that inherits the method from two interfaces (`ITunerGUIHandler extends ListListener, ChoiceListener`) | `((ListListener)x.getGUIHandler()).itemSelected(...)` | the method's owner: javac 1.4.2 and 5 name `ChoiceListener`, the image `ListListener`; an upcast names the one wanted and writes no `checkcast` |
| Bouncy Castle, Apache Ant classes (`de/audi/crypto`, `development/util/FileUtils`) | the library's own source of that version | its declarations give the slots |
| `switch` ending `case N: { s; break; } }` where the image has a `goto` to the next instruction after the last case | an empty `default:` after the last case (javac 1.4.2 drops the last `break` only when nothing follows it in the switch) | one `goto` fewer at the switch end |
| the same, switch last in a then-block with an `else` after it, image has two `goto`s at the switch end | `default: { break; }` | cases jump to the switch end instead of past the `else`, one `goto` fewer |
| `case N: { ...; if (c) { s } else { t } break; }` where the image's branch exits jump to a `goto` | `case N: { ...; if (c) { s } else { t } } break;` (the `break` after the case block; the block's locals end first, which fixes the pending jumps onto the `goto`) | exits jump past the `goto` |
| nested classes in any order, `access$NNN` numbers differ | nested classes declared in the reverse of the image's `InnerClasses` order (`out/lsd/ref/lsd.members`), ahead of the methods when the numbers of their accessors come first | accessor numbering (follows the declaration order of the nested classes using them) |
| anonymous classes numbered from 1 where the image starts higher or skips a number | an anonymous class in a branch on a `false` constant (`if (USE_AWT_GUI) { c = new Canvas(){...}; } else { c = label; }`): javac numbers it and writes no class | the anonymous class numbers |
| a nested class's anonymous classes numbered after the outer class's | the nested class declared before the outer methods that create anonymous classes, the nested classes keeping their order | the anonymous class numbers |
| `access$NN02` where the image has `access$NN03` (a protected field of a superclass in another package, assigned from a nested class) | `Outer.super.f = v` | the access code |
| `static /* synthetic */ T access$102(Outer o, T v)` written out and called | the assignment `Outer.this.f = v` in the nested class | the method lacks `ACC_SYNTHETIC` |
| `boolean a; boolean b = a = true;` | `boolean a = true; boolean b = true;` | `iconst_1; dup; istore` instead of two `iconst_1; istore` |

The generated DSI listener classes (`com/harmanbecker/dsi/*/DSI*ListenerImpl`) all follow one template: the listener
variable is declared before the dispatch loop (`T l = null;`), the loop body is `l = (T)...; try { if (null != l && ...)
{ try { ... if (500L < dt) { if (1000L < dt) ERR else WARNING } } catch (Throwable t) {...} } } catch
(ClassCastException e) { DSIListener d = l; if (null != d) {...} }`, and the first decoded element goes through an
extra local: `int v_; int v = v_ = s.getElementInt();`.

## Jumps out of try blocks

A branch inside a `try` that jumps straight to the loop head, splitting the exception range in two, comes from a
`continue` in the source; the original's chain (`goto` to the try's exit `goto`) comes from `if`/`else`. It looks like a
compiler difference but is not: the `if`/`else` rewrite fixed about 300 such methods with javac 8.

## Exits after a catch-all handler

javac resolves the jumps pending at a `goto` into it (a loop's back jump, an `if`'s then-exit) unless something asks
for the current pc in between; javac 8 does so at the scope end of every local, including the temporaries of
`synchronized` and `finally` (the lock, the caught exception), which `makeTemp` registers as locals since JDK 6. The
firmware's compiler did not register them, so after `aload n; athrow` ending a catch-all handler the exit of the block
jumps straight to the outer target and the `goto` is not written, unless a real local's scope also ends there (as in
javac 8). The comparator threads such a `goto` on both sides. javac 1.4.2 writes the original's form itself.

## Loop exits and body locals

The firmware's compiler jumps from the end of a loop body straight to the loop head even where a local declared in the
body ends its scope there; javac 8 resolves the pending jumps at that scope end and writes them to the loop's back
`goto`. Where the original also reuses the local's slot after the loop, declare the local before the loop inside a
block that wraps the loop: `{ String t; while (...) { t = ...; ... } }`. Without slot reuse, declaring it before the
loop is enough.

The same holds outside loops: javac 8 resolves pending jumps at the end of the scope of any local that was assigned.
Where the original jumps from a nested `if` past several block ends straight to the method's tail, the local in those
blocks was declared further out, often at method level (`HMIApplication a;` right after the first locals). Such a
declaration also explains a slot that looks taken in a sibling branch.

Where the original threads such a jump but the local's slot is reused by a sibling branch (a `File` in the then-branch
and a `ZipFile` in the else-branch, both slot 3), the local cannot move out. End the branch with a jump instead:
javac 8 folds the jumps pending at a `goto` into it and writes no `goto` after a `return`. Inside a loop that is
`continue;` after the branch's last `if`; elsewhere label the statement and `break` it, turning the `else` into the code
after the then-branch: `block: { if (dir) { File f; if ((f = ...).exists()) return ...; break block; } ZipFile z; ... }`.
The other way round, a jump the original resolves at the end of a branch (onto that branch's exit `goto`) means the
local was declared in that branch and the source had no `continue` there; a loop variable whose exit lands on a `goto`
was declared in that loop's `for` header.

## Other compiler differences the comparator normalizes

- A post-decrement whose value is used (`while (n-- > 0)`) is `iload; dup; iconst_1; isub; istore` in the firmware
  (it never has `iload n; iinc n, -1`); javac 8 writes `iinc`. The comparator rewrites the former into the latter.
- A `break` out of a switch whose end is a `goto` (the switch is the last statement of a then-block or case): the
  firmware's compiler sends the breaks straight to that `goto`'s target and writes a `goto` for the last case's break
  too; javac 8 sends them to the switch end and drops the last one. The comparator points such jumps back at the
  switch end and drops the extra `goto`.
- A `checkcast` repeated right after itself is dropped: javac 8 with `-source 1.2` writes some casts from `Object` twice
  (array casts on a call result like `(T[])list.toArray(a)`, `((T)(x.m()))`); the firmware's compiler never did.
- A `goto` nothing reaches (right after a `goto`, return, `athrow` or switch, and no jump to it) is dropped: javac 8
  writes one for a `break` or loop exit after code that cannot complete normally (`if (c) { ...; return; } break;`);
  the firmware's compiler, an older javac, did not.
- A chain of `goto`s to the next instruction is dropped entirely (the firmware wrote a `goto` per empty case).
- An exception range over a single store (a handler covering its own exception store) is dropped.
- A `checkcast` right after `aconst_null` is dropped: the firmware's compiler wrote one for `(Object)null`, which javac
  8 never does (and javac 8 writes one for `(T)null` where the firmware's did not).
- A class whose methods all match is `same` when it differs only in the `final` flag of an HMI anonymous class or in
  interface methods javac 8 declares abstract (both removed by `jxe --vendor`); synthetic members must still match.
  Accessors the decompiler wrote out as source take the original's form: `return c.f = v;` (`dup_x1`).

## Romizer

The firmware image was built by jar2jxe build `20051103_03795_lHdSMR` (`buildDate` in `JXE.MF`); the emulated one is
`20060316_05779_lEdFGq`. `tools/lsd.py jxe --vendor` reproduces the old build and the firmware's compilers where they
differ from javac 8; with it every library class (the original class files) romizes equal to the image, so what is left
in an HMI class comes from the source. Measure per class with `tools/jxe_romcmp.py out/lsd/lsd.jxe [-v]`, which masks
the unwritten bytes (byte 16 of each ROM method
header, header word 25, the padding after the constant pool shape table).

What the vendor romize does, in pipeline order:

- Class literals: the Harman code (`src/lsd-harman/`) was compiled against a library whose
  `Throwable` has `initCause`, so its `class$` throws `new NoClassDefFoundError().initCause(e)`; javac 1.4.2 and 5 pick
  the form by target alone (1.4 and later, whatever the library), and that target names the about 4000 inherited calls
  on `this` in the DSI classes by the receiver's type; javac 1.4.1 never writes it. Every Harman class with a
  `class$` has this form (55, all DSI) and every Audi one (102) the plain one. The firmware's own `Throwable` has no
  `initCause`, so a romizer did not add it. Rewritten in the Harman classes.
- `tools/jxe_cporder.py`: the ROM constant pool keeps the input pool order, so each class gets the order the old
  build's romizer produced. For the source-built classes that order follows from the class alone (`rom_slots`), no
  image needed. The pool is six groups: constants `ldc` loads; classes with the static fields read and static methods
  called; instance fields read and virtual calls; special calls and static fields written; instance fields written,
  classes instantiated and interface calls; long and double constants. An entry used in several ways has a slot in
  each of its groups (`putfield`, `putstatic` and `new` "twins", added as duplicate pool entries), and all of them
  are placed where the walk first meets the entry in any way. The walk: the class, its superclass and its interfaces
  (each only if code refers to it), the string `ConstantValue`s no code loads (they sit among the classes), the long
  and double `ConstantValue`s code loads, then per method in class file order its code, its caught exception classes
  and its declared (`throws`) ones. A member's class is met just before the member, so a `new` twin can precede the
  first `new`. `invokevirtual` of `Object`'s final methods (`wait`, `notify`, `notifyAll`, `getClass`) and of a final
  method of the class itself is in the special-call group. The code is walked as javac laid it out, before the
  romizer expanded `jsr`: a `finally` subroutine stands after the rethrow of its catch-all handler, not at the end
  of the method. NameAndType entries come first, in the order the code first uses them (the image's
  name-and-signature blocks). Equal constants are merged (javassist writes NaN twice). Library classes take the order
  of their own class file in `orig.jar`.
- `tools/jxe_peephole.py`, the old build's bytecode peephole: `x store n; x load n` -> `dup; x store n`, a repeated load
  -> `dup` (each one of a run; a repeated `getstatic f` too) unless it becomes `aload0getfield` (also right after a folded store: `store n; load n; load n` -> `dup; store n; dup`), a repeated int, long or string constant -> `dup` (never null or floats);
  `ldc_w` for a constant whose slot is 256 or more when the constants `ldc` loads are counted from 1 in pool order, a string taking two slots with its Utf8 first (the index it had in the old build's pool);
  no `nop`; max stack raised to what the code needs after the `dup`s (the emulated romizer falls back to a generic
  return otherwise). It is a no-op on every class of `orig.jar`.
- Repeated field load: `aload_0; getfield f` twice in a row becomes one and `dup` (the ROM's `aload0getfield` is one
  instruction, so the repeated-load rule applies to it), `dup2` for a long or double field, and a third in a row another
  `dup` (`Outer.this.a = Outer.this.m(Outer.this.f)` through accessors). The image never has the pair and has 609 `getfield; dup`;
  `this.r * this.r` and `Outer.this.f = (T)Outer.this.m()` are the sources, not a local copy. The comparator applies
  the same rule to both sides.
- A run of the same load becomes the load and a `dup` each (`aload_0; aload_0; aload_0` -> `aload_0; dup; dup`), except
  an `aload_0` that starts an `aload0getfield`; a repeated `getstatic f` becomes `getstatic f; dup`. The comparator
  applies both to javac's output.
- `tools/jxe_utf8order.py`: the shared string area before the classes holds the class names in reverse jar order,
  then, walking the classes in reverse jar order, each class's constant pool Utf8 entries in reverse that its ROM
  class references and no later class placed. The image's area thus gives the Utf8 order of the vendor's class files;
  the strings a class introduces are permuted among its Utf8 slots (no other index moves, so `ldc` widths hold).
- Jar order: the romizer writes classes in jar order, so the jar takes the image's ROM class order (not jxe2jar's).
- `JXE.MF`: `uuid` from the input jar's `JXE.MF`; `buildDate` is the romizer's build ID, patched to the old build's in
  the emulated `j9jar2jxe23.dll`.
- Abstract classes: javac declares (Synthetic) the interface methods an abstract class leaves unimplemented, for
  `-target 1.1`; the firmware's compiler wrote none, yet bound calls on such a class to the class
  (`invokevirtual AbstractModel.getModelType`). The sources declare the bound ones and `UNWRITTEN_ABSTRACT` in
  `tools/lsd.py` lists them; both kinds are dropped before romizing. javac 1.4.2 writes them only for `-target 1.1`;
  `-target 1.2` would rename calls in most of these classes. 1.4.2 (the 2003 source release and `_19` alike) adds them
  in `Gen`, after the class's own code is attributed, and skips methods of superinterfaces, so even a class's calls on
  itself go to the interface; javac 1.3.1 and 1.4.1_02 bind all 11 such calls of the image to the class and write
  none, but 1.4.1 lays out loops with the condition at the bottom (2429 methods off). jar2jxe 2006 keeps synthetic
  abstract methods, and the image keeps declared abstract methods that repeat an interface method (10 HMI classes).
- `finally`: javac 1.4.2 decides per `try` whether to inline the `finally` block or write a `jsr`/`ret` subroutine: a
  subroutine when its complexity estimate of the block is above 9, counting each variable reference once. javac 8 has
  the rule behind `-XDjsrlimit=9` but cannot follow it unpatched: one flag switches to subroutines at the first such
  `try` and stays set for the rest of the compilation, and a field read counts 2. Write the `finally` block without
  the decompiler's `this.` qualifiers, which raise the estimate.
- `jsr` in the image: the romizer replaced each `jsr` by a `goto_w` to a copy of the subroutine appended after the
  method, copies in reverse call order, each starting `aconst_null` before the return address `astore` and ending in a
  `goto_w` back to the instruction after the call; the subroutine itself is dropped. Its handlers are written once per
  copy, in place of the subroutine's (all copies of the first handler, then of the second). `jsr_copies` in
  `tools/jxe_peephole.py` does this to the built classes. jar2jxe does the same expansion itself when given the
  `jsr` classes, and repeats pieces of an outer range that held the subroutine (same handler, nested in the first):
  `jsr_copies` in `tools/lsd.py` romizes the `jsr` classes on their own and takes each expanded method's exception
  table from that image.
- `x & 0`: the romizer wrote `iconst_0; iand` as `pop; iconst_0` (same size); `zero_ands` in `tools/jxe_peephole.py`.
- `-verify`: the verifier `j9bcv23` is linked into `j9vmall23.dll`; `tools/jar2jxe.py` loads that for it.
- `tools/jxe_kindorder.py`: the kind-run stream (header word 19) lists the scalar and member slots; the old build wrote
  them in another order. The writer `j9vmall23` `0x10015E20(state, kind, index)` is called after `0x10015F84` starts a
  class, once per pass over the jar; the hook replays the image's order.

Hidden by the comparator but visible in the ROM: `x = e; return x;` against `return x = e;` (max stack), `this.f += x`
against `this.f = this.f + x` (`aload_0 dup` against `aload0getfield`), `a = 0; b = 0;` against `a = b = 0;`, explicit
default field initializers.

Round trip: the image unpacked by jxe2jar (`out/lsd/orig.jar`) and romized by `jxe --vendor` is byte identical to the
firmware's `lsd.jxe` except for the unwritten bytes (10770 in `rom.classes`: 8211 method header bytes 16, 1448 of
header words 25, 1111 of padding) and the zip CRC of `rom.classes`.

Unwritten bytes are not noise: jar2jxe first writes each class into the output buffer at a temporary place (the
strings it is the first to use, in constant pool order, then the class), and the final pass writes every class again
field by field at its final place, so the bytes it skips keep what the first pass left there: string bytes and
self-relative pointers to the first-pass strings. They therefore follow from the jar order and each class's Utf8
order; with the steps above, 2124 of 3980 classes of the round trip match them too. Taking the first-pass order the
original's leftovers imply (found by tracing the emulated romizer's string writer `j9vmall23` `0x10013C38` and
snapshotting the buffer) lowers the round trip's differing bytes from 10778 to 8193, but no further: the old build
placed some strings again in a later class's first pass (`containsKey` in `de/audi/atip/log/AbstractLogSink` although
`java/util/Map` placed it before; the outer class name in `de/audi/tghu/msg/MsgActivator$1`), so its first-pass
string table differs from the emulated build's, and that rule is not known yet.

## Round trip with real class files

`myaudiconnect_nodataconnect.jar` (3GP, `efs-system/scripts/Connectivity/`) is the only jar whose classes the firmware
also romized: 44 of its 52 classes are in the 3GP `lsd.jxe`. Its manifest names the compiler, Sun javac 1.4.2_17
(Ant 1.7.0), and its class files are major 45, some with debug attributes. `tools/jxe_roundtrip.py [-v] [class ...]`
(about a minute, `nix develop`) romizes those 44 with the emulated jar2jxe and unpacks the result with jxe2jar into
`out/roundtrip/`:

- jxe2jar of our jar2jxe against the jar: `javap` same in 44 of 44. The class file view the VM uses (instructions with
  constant pool operands resolved, branch targets and handlers as instruction indices) is equal in 44 of 44 too. What
  is lost: `Synthetic` attributes come back as the `ACC_SYNTHETIC` flag, `Deprecated` is dropped, `ConstantValue` on
  instance fields is dropped (the VM ignores it there), the class file version becomes 46, and the constant pool order
  and debug attributes are not kept. None of it changes what runs.
- Against the image: no use for matching. The 3GP image was built from obfuscated class files: private members renamed
  (`a`, `b`, ...), unused members removed, classes renamed (the 8 jar classes missing from the image are
  `de/audi/myaudi/impl/a` to `g` and `de/audi/connector/types/a`). 794 classes of the 3GP image have obfuscated names;
  the 3GH image has none. Of the 44, 16 are `javap` same as the jar and 13 differ only in renamed members.
- The 3GP image also lays out strings differently from 3GH: many sit inside the first class (ROM order) that uses
  them. Of its 6021 class names, 1408 are in their own class, 936 in an earlier class and 3677 in the shared area
  before the classes; in 3GH every class name is in the shared area. No jar2jxe option controls it, so ROM bytes of the 3GP image
  differ in size from any romization of ours; it may be the first-pass placement rule above.
