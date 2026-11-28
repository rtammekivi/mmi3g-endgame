# libhybrid

Hybrid Graphics' Java binding library (`lsd/libhybrid.so`): the `fi.hybrid.a2dg` and `fi.hybrid.hwg` natives and
the 2D/OpenGL ES engine behind them. `make libhybrid` is byte identical; the JNI wrappers are C, the rest is asm
generated from the firmware file.

- Link: `crti crtbegin <units/objects> libGLES_CM.so.1 libEGL.so.6 libgf.so.1 libc.so.2 crtend crtn`, ld 2.16.1
  `-shared -s -z now`, version script exporting `Java_*`. `libm.so.2` links after the units before `0xf7e0`, and
  `libFF-T2K.so.2 libimg.so.1` before `0x46bbc` (`.dynstr` order). The GLES stub is built from `libGLES_CM.so.6`
  with soname `libGLES_CM.so.1`. crt objects are PIC but not `SHARED`; there is no libgcc object and
  `__fpscr_values` comes from libc. `usemsg` adds the `hb_high\libhybrid.so` note and `QNX_usage`.
- `.comment` has three `GCC: (GNU) 3.4.4` entries, so three C units at most; each C object brings one and unit0
  makes up the rest. Only the
  first unit with `.rodata` gets `.p2align 3`.
- Code is GCC 3.4.4 `-O -fno-delayed-branch -fPIC`. `0x46bbc` to the end is a separately built non-PIC object
  (filled delay slots, text relocations), not yet looked at.
- `jni.c` (`0x758c`-`0xc31c`, `.rodata` `0x47960`-`0x4797c`) is the JNI glue in one unit: the a2dg and hwg
  wrappers, the array and string accessors the core calls through the descriptors, and the `commons` natives.
  Wrappers are `if (h == -1) return 0;` (`||` for two handles), `ctx = *(void **)h`, the `HGJArray`/`HGJString`
  descriptors (`hgj.h`) initialised field by field, then lock (`0x1ca9c`), core call, unlock (`0x1cad8`). The
  natives that take the context as an argument copy it into their own `ctx` local. Flag accessors are
  `static __inline__` helpers in `hgj.h` (the setter's invalidate is an inlined parameter copy, `mov r8,r6`).
  `HGJArray.type` selects the Release function (byte, short, int, float), `write` its mode (`0` or `JNI_ABORT`).

## Parked

- `GradientPaint_setStopList`, `Path_appendData`, `Path_getPointAndTangentOnPath` (7 of 70-74): the two-array
  wrappers. The original keeps `ctx` in `r8` and the handle in `r9`, ours the other way round. Declaring `ctx`
  first, an array of descriptors, temporaries, a pointer local, an inline init and block scope don't change it.
- `Composite_setGroupOpacityModeEnabled` (4 of 58): the inlined invalidate uses `r2`/`r3` where ours uses
  `r1`/`r2`. Writing the `|= 0x100` through a pointer, a temporary, a setter helper or a copied pointer doesn't
  move it.
- `ContextImpl_createTextElementString` (39 of 74), `ContextImpl_createTextElementArray` (47 of 82): two-handle
  wrappers with a descriptor. The original loads a fresh `mov #0,r1` for the zero fields; ours reuses `r1`, known
  zero from the `movt`/`or`/`tst` handle check. An inline init and casted zeros don't change it.
- The accessors `0xbbf4`-`0xc0dc` except `0xbff0` (`hgjArrayLength`, the ten element getters, `hgjArrayRelease`,
  `hgjStringUTF`, `hgjStringChars`, `hgjStringRelease`; 3-77 halfwords each): wherever the `JNIEnv` comes from a
  descriptor field (`(*a->env)->Fn(a->env, a->array, ...)`), the original loads the stack and register arguments
  from the descriptor before the function pointer (`mov.l @(8,r4),r5` ahead of `mov.l @(r0,r1),r0`) and keeps
  the descriptor in `r4`; ours combines the argument loads into the hard-register moves after the function
  pointer. With the `JNIEnv` in a parameter (`getVersion`) the orders agree. Locals for env, table, function
  pointer and arguments, a `const` descriptor, a non-const table, inline helpers, C++'s `JNIEnv_` and the flags
  `-fschedule-insns`, `-fno-force-mem`, `-fforce-addr`, `-fno-regmove`, `-O2` don't reproduce it. The RTL
  before combine has the original's order (`out/rtl.sh -dr`: array load, then function pointer).
