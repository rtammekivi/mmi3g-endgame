# libhybrid

Hybrid Graphics' Java binding library (`lsd/libhybrid.so`): the `fi.hybrid.a2dg` and `fi.hybrid.hwg` natives and
the 2D/OpenGL ES engine behind them. `make libhybrid` is byte identical; the JNI wrappers are C, the rest is asm
generated from the firmware file.

- Link: `crti crtbegin <units/objects> libGLES_CM.so.1 libEGL.so.6 libgf.so.1 libc.so.2 crtend crtn`, ld 2.16.1
  `-shared -s -z now`, version script exporting `Java_*`. `libm.so.2` links after the units before `0xf7e0`, and
  `libFF-T2K.so.2 libimg.so.1` before `0x46bbc` (`.dynstr` order). The GLES stub is built from `libGLES_CM.so.6`
  with soname `libGLES_CM.so.1`. crt objects are PIC but not `SHARED`; there is no libgcc object and
  `__fpscr_values` comes from libc. `usemsg` adds the `hb_high\libhybrid.so` note and `QNX_usage`.
- `.comment` has three `GCC: (GNU) 3.4.4` entries, written by the build; the objects are `-fno-ident`. Only the
  first unit with `.rodata` gets `.p2align 3`; `fontfileread.c` owns the start of `.rodata` (`0x47918`), so the build skips
  that and the object declares `.section .rodata.align,"a"` with `.p2align 3` (an empty section: the assembler's end-of-section
  padding adds nothing).
- Code is `$GCC_3_3_QNX` `-O -fno-delayed-branch -fno-merge-constants -fno-zero-initialized-in-bss -fPIC
  -ffunction-sections` (context's zero `hwgFontMode` is in `.data`): the engine
  objects keep their own copies of `"Null array"` and the like, so no string is merged across objects. `0x46bbc` to
  the end is a separately
  built non-PIC object (filled delay slots, text relocations): a resource-manager client keeping its connection in
  pthread-specific data (`hgsfree.c`, `hgsconnect.c`, `hgsfd.c`). Those objects carry `cflags <object> -Os
  -fdelayed-branch` in the link description; `-O2` gives 32-byte function alignment, `-Os` the original's 4.
- `jni.c` (`0x758c`-`0xc31c`, `.rodata` `0x47960`-`0x4797c`) is the JNI glue in one unit: the a2dg and hwg
  wrappers, the array and string accessors the core calls through the descriptors, and the `commons` natives.
  Wrappers are `if (h == -1) return 0;` (`||` for two handles), `ctx = *(void **)h`, the `HGJArray`/`HGJString`
  descriptors (`hgj.h`) initialised field by field, then lock (`0x1ca9c`), core call, unlock (`0x1cad8`). The
  natives that take the context as an argument copy it into their own `ctx` local. Flag accessors are
  `static __inline__` helpers in `hgj.h` (the setter's invalidate is an inlined parameter copy, `mov r8,r6`).
  `HGJArray.type` selects the Release function (byte, short, int, float), `write` its mode (`0` or `JNI_ABORT`).
- `platform.c` (`0xc31c`-`0xe688`, `.rodata` `0x4797c`-`0x47bf8`) is the OpenGL ES renderer (`hgl.h`): extension
  checks, the `GL_OES_vertex_buffer_object` and `GL_NV_register_combiners` entry points, state, viewport, textures
  and meshes, then the libimg image loader.
  Helpers shared by two functions (texture bind, power-of-two rounding) are `static __inline__`. Its `.data` is the
  two function tables the core reaches through `hglGetFunctions` and `hgiGetFunctions` (`0x4b948`-`0x4b9bc`).
  Its `.rodata` is in the order GCC emits it: a file-scope `static const` (`hgiEndian`) where it is defined, a
  literal with its function.
- `gf.c` (`0xe688`-`0xf318`, `.rodata` `0x47bf8`-`0x47c64`, `.data` from `0x4b9bc`) is the gf/EGL display
  backend and the directory listing. `"error with clock"` has no user left and is a top-level `.string`.
- `sys.c` (`0xf318`-`0xf7e0`, `.rodata` `0x47c64`-`0x47c6c`) wraps threads, mutexes, condition variables, the
  console and slog output and `malloc`.
- The engine from `0xf7e0` is one object per `A2DG` class in alphabetical order, each with its own strings:
  `gradientpaint.c` (`0xf7e0`-`0xffb0`, `.rodata` `0x47c6c`-`0x47cc8`) starts with the null mutex stubs the
  context locks with. The next object, Graphics2D, starts with a static helper at `0xffb0` and has `.data` from `0x4b9f8`.
  The engine underneath is OpenVG (`vg.h`: `vgSeti`, paths and paints from `0x27480`), `a2dg.h` holds the shared
  object layouts. `hgRef`, `hgUnref` and `hgObjectInit` are declared `int`: as `void` the call address moves from
  `r1` to `r0` in `setPaint`.
- `graphics2d.c` (`0xffb0`-`0x11020`, `.rodata` `0x47cc8`-`0x47e14`, `.data` the flip matrix `0x4b9f8`-`0x4ba1c`,
  `.bss` the clear colour `0x4bdc8`-`0x4bdd8`).
- `lineargradientpaint.c`, `paint.c`, `path.c` (`0x112b0`-`0x12154`, `.rodata` `0x47e30`-`0x47f74`),
  `radialgradientpaint.c` and `solidpaint.c` follow. Path's `.rodata` starts with the file-scope coordinate count
  table, then the strings, then the segment offset arrays of the shape appenders: function-scope statics would go
  ahead of their function's strings, so they are file-scope, declared at the top and defined at the end. Failed
  reallocations are `if (o != 0) { ... } else { error }`. The parameter arrays of the gradient setters are
  function-scope statics in `.bss`.
- `targetmanager.c` (`0x12408`-`0x13464`, `.data` the pbuffer attributes `0x4ba1c`-`0x4ba30`) keeps one EGL
  surface per bound image in ten slots, evicting the oldest. Its EGL is the library's own (`hgegl.h`, from
  `0x1e774`), not libEGL. Attribute lists are filled through a pointer (`*a++ = ...`); a switch value only used in
  one store is an inline helper. `if (s != tm->current) { ... } return 0;` gives the shared `return 0`.
- `transform.c` (`0x13464`-`0x13d6c`, `.rodata` `0x47f74`-`0x47f98`) is the matrix helpers and the Transform
  natives. The products only match with every operand read into a local in the original's load order. A
  comparison whose value is tested (`negc`) is an inline helper returning `a != b`.
- `loadqueuebatch.c` (`0x13d6c`-`0x14504`, `.rodata` `0x47f98`-`0x47fb8`) is `hgByteToUnit` and
  `HWGLoadQueueBatch`, whose entries are `volatile`; its flags are bitfields, read into a local and stored back
  whole. Float results moved through an integer (`lds`/`fsts` to `fr2`, then `fmov`) come from an `HGFloat` union
  copied into a float local; the engine's sine and cosine at `0x42b24`/`0x42b7c` take and return the bits in
  `r4`/`r0`, wrapped in inline helpers. A size computed before the stack argument is pushed is a local; a field
  read before a test that only feeds an inline helper is that helper's local.
- `bitmap.c` (`0x14504`-`0x150e4`, `.rodata` `0x47fb8`-`0x481f8`) and `composite.c` (`0x150e4`-`0x15b28`, `.rodata`
  `0x481f8`-`0x48270`) are the HWG drawables. Their objects embed `HWGDrawable` (`hgj.h`) as `base`; flag updates go
  through inline helpers taking a `HWGDrawable *` (`hwgSetFlag(d, f, on)`): written on `b->base.flags` directly the
  next field is not reloaded and constant `|=` merge. Flag tests are an inline `hwgHasFlag(flags, mask)` returning
  `!= 0` (`negc`), a null test `!(p == 0)` an inline `hwgIsNull`. A parameter copied into a local after the first
  field load (`int id = rid;`) moves its register copy behind that load.
- `context.c` (`0x15b28`-`0x16620`, `.rodata` `0x48270`-`0x48398`, `.data` `0x4ba30`-`0x4ba34`) is `HWGContextImpl`
  (`hwg.h`: the renderer function table is `platform.c`'s `hglFunctions`, the display behind `context->display`).
  A product used twice is a local; a struct filled for a call reads its fields into locals first.
- `drawable.c` (`0x16620`-`0x185e4`, `.rodata` `0x48398`-`0x48478`) is the `HWGDrawable` base (full layout in
  `hgj.h`). Its `.rodata` ends with two function-scope `float[18]` 3x3 offset tables (`1.5`, `2.25`) of the shadow
  blur and the renderer. A setter whose flag constant is loaded before the field (`mov.w ...,r7` first) keeps the
  flag in a local (`int f = 0x2000;`); the engine's float cleaner `0x42ea8` and unit-to-byte `0x4229c` take bits.
  SH4 little-endian passes float arguments in `fr5`, `fr4`, `fr7`, `fr6`, `fr9`, `fr8`, `fr11`.
- `font.c` (`0x185e4`-`0x18f1c`, `.rodata` `0x48478`-`0x484c4`) is `HWGFont` over the T2K wrappers below `0x758c`
  and the glyph cache. A clamp that stores its register in both paths (`cmp/ge`, `bt`, `mov r2,r1`) is an inline
  `if (b < a) a = b; return a;`; a pair of zero words stored with two registers is one `long long` store. The
  array accessors take `(a, offset, count)`.
- `glyphcache.c` (`0x18f1c`-`0x196a4`, `.rodata` `0x484c4`-`0x485a8`) is the font's glyph cache, `hash.c`
  (`0x196a4`-`0x19b98`, `.rodata` `0x485a8`-`0x485bc`) the open-addressing hash under it (Jenkins mix on the key).
  Zero stores alternating between two registers (`r2`, `r1`, ...) are an inlined `memset(p, 0, sizeof *p)`:
  GCC clears it in `DImode` pieces, split after CSE, and drops the pieces later stores overwrite; an explicit
  zero store after it gets its own register. A local initialised to `0` and assigned later gives its register
  to the zero stores of the locals declared after it. A `return` inside the `if` whose branch skips it shows as
  a branch past the following code. A stack pop that comes straight after a call, ahead of the next store, is
  the call wrapped in an inline function (`A2DGGraphics2D_create`'s `hgObjectInit`).
- `error.c` (`0x19b98`-`0x19c34`) is the `HGError` helpers; a result register set to `0` on every path is a
  `switch` with `case 0: return 0;`. `loadqueue.c` (`0x19c34`-`0x1a184`, `.rodata` `0x485bc`-`0x485d8`) is the
  loader thread and its two batch lists, ending with its own context getter. A loop test reached from the bottom
  that jumps back to a test at the top of the body is a `for` with `if (...) break;` first.
- `hwgplatform.c` (`0x1a184`-`0x1ab54`, `.rodata` `0x485d8`-`0x487bc`) is `HWGPlatform` (version check, font
  path list, displays, current context and surface, image backend, load queue) and `HWGDisplay`; `surface.c`
  (`0x1ab54`-`0x1ace4`, `.rodata` `0x487bc`-`0x487dc`) is `HWGPlatformSurfaceImpl`. `HWGDisplay_create` frees
  and clears the platform instead of the display on failure, as in the original.
- `textelement.c` (`0x1ace4`-`0x1b9a0`, `.rodata` `0x487dc`-`0x488dc`) is `HWGTextElement`. Its glyph
  reference loops are inline helpers taking the font, characters and count: their parameters get their own frame
  slots, which is how they show.
- `texturemanager.c` (`0x1b9a0`-`0x1c298`, `.rodata` `0x488dc`-`0x489e4`) is the texture pool behind
  `context->pool`: pools of equal cells sorted by cell area, pages of one texture each, and single textures outside
  the pools. `hgPoolAlloc` returns `void *`: as `HWGTextureEntry *` `HWGFont_getPage` allocates its registers
  differently. Running maxima are an inline `if (b > a) a = b; return a;`, the bytes per texel a multiplication by
  `(format == 3 ? 1 : 4)`.
- `string.c` (`0x1c298`-`0x1c700`, `.rodata` `0x489e4`-`0x489f0`) is the C string helpers and the path
  normalizer, `bytefloat.c` (`0x1c700`-`0x1c7b4`) `hgByteToFloat`, the same code as `hgByteToUnit`.
- `hgjcontext.c` (`0x1c7b4`-`0x1d508`, `.rodata` `0x489f0`-`0x48a44`) is `hgjContext.c`: the context behind every
  `ctx` (reference count, recursive lock, allocation wrappers over its memory object, the pending exception) and
  the command buffer the Java side fetches, 4096-word chunks. It defines its own types and does not include `hg.h`.
- `hgjmemory.c` (`0x1d508`-`0x1d904`, `.rodata` `0x48a44`-`0x48ab0`) is the memory object over the heap at
  `0x41bd8` with the failure pattern and the temp stack. Its `.rodata` ends with a file-scope `static const` read
  through `@GOTOFF` (C does not fold it), defined after the last function.
- `hgjobject.c` (`0x1d904`-`0x1dc5c`, `.rodata` `0x48ab0`-`0x48ac8`) is the native object base (`ctx`, destroy
  callback) and the reference commands it queues: a failed append cancels the opposite command still pending with
  `hgReplaceCmds`, each function with its own `{ 4, 0, 0 }`.
- `hgjstring.c` (`0x1dc5c`-`0x1e774`) is the string transcoder (Latin-1, UTF-8, modified UTF-8, CESU-8, UTF-16,
  UTF-32) behind `hgjStringDecode`. Range checks are an inline `c - lo <= hi - lo` (`sub` of two pool constants: the
  difference is folded only in RTL, where the register is cheaper); a test whose value is branched on with `cmp/hs`
  and `bf` is such an inline, not a written comparison. The decode loops are `for (;;)` with a declaration and the
  `break` first, so they are not rotated.
- `hgegl.c` (from `0x1e774`, `.rodata` `0x48ac8`-`0x48b3c`, `eglChooseConfig`'s default attribute list) is the
  library's own EGL (`hgegl.h`, internals in `hgegli.h`): every entry point
  gets the state (`0x218bc`), clears the error through the thread (`0x21a78`), then looks up the display. Its
  `.data` (`0x4ba34`-`0x4bae8`, the static first thread, display and the state) is still asm, reached through the
  GOT. A guard written `a && b` gives `negc`/`movt` into `tst`; an inline helper `&` gives `and #1`. Locks are
  a mutex word followed by a `short` count and a dead flag (`HGEGLRef`); objects found in two loops of one
  function hold their lock in separate (block-scope) locals, or the registers swap. A `return 0` reached from a
  test of a value still in `r0` is one `&&`/`||` condition, not nested `if`s; a lookup whose `return 0` sits at
  the end, after the unlock, is a guarded block `if (d != 0 && d->lock != 0) { ... } return 0;`. A result moved
  through `fr1` (`lds`/`fsts`) is a pointer assigned in both arms of an `if`/`else`, one of them `0`. Two
  equality tests or-ed with `movt` are inline `a == b` helpers; written out GCC folds them to a range check.
  A range test branched on with `cmp/hs` and `bf` into the body is the `hgeglInRange` inline. Many functions
  start at `2 mod 4`; a C object may only end on a 4-aligned one, or the next unit moves.
- The OpenVG API from `0x295a8` (`vgpathquery.c`, `vgpaintapi.c`) and the colour and pixel format helpers
  (`vgformat.c`, `0x2a150`-`0x2a6ec`, ending in zero fill) use `vgi.h`: the context (`0x247a0`), the API lock
  (`0x24688`/`0x24714`), the error setter and the handle checks. Pixel formats are bitfield descriptors in an asm
  `.rodata` table, colours four `1.14` fixed-point `unsigned short`s. A pointer argument computed before the stack
  argument is pushed (`ctx->pathCache`) is a local; `return -1.0f` after the context test reuses the constant
  loaded for the first return when the result variable is initialised after the test.
- `vgcontext.c` (`0x2a6ec`-`0x2aea8`) starts with the pixel packer, then the render queue: 64 `VGIState`s of 804
  bytes in a ring, each with a `VGIBinding` at `764` (surfaces, fence), and the three handle tables behind
  `vgiIsPath` and the like (the API context's `handles` is this queue). An element reached as `&q->states[i]` then
  `&st->bind` keeps the two offsets apart (`add #12`, `add 764`); `&q->states[i].bind` folds them.
  It ends with the queue's allocator wrappers (`0x2af58`).
- `vgapicontext.c` (`0x2b424`-`0x2bda0`) is the API context's lifetime, target binding, handle tables (`kind` 0
  image, 1 path, 2 paint) and paint snapshots pushed on the render queue. The context's fields from `828` are
  reached through one `ctx + 828` base GCC builds itself; the scratch reallocator handed to the rasterizer is
  `static` (a GOTOFF word).
- `vgbackend.c` (`0x2bda0`-`0x2c720`) converts between pixel formats and the EGL-side surface descriptions (format
  table at `0x48d2c`, colour space and alpha format as EGL enums) and fills the backend function table the EGL layer
  calls (two of its entries, `0x27328` and `0x273cc`, are API functions in the low half). A function stored in the
  table is global (a GOT word); `VGIFormat` is 8 bytes.
- `vgimage.c` (`0x2c720`-`0x2cb60`) is the image object: mip levels, parent and child links, creation over caller
  memory and the pixel readers and writers (`switch` on the bits-per-pixel log2, `0`-`2` packed in bytes). The
  pixel address is computed in the parameters (`x = (x << order) + xoff; base += stride * y + (x >> 3)`).
- `vgmath.c` (`0x2d034`-`0x2d1f8`) is the gamma conversions over four `unsigned short` tables in `.rodata` and the
  engine's own byte-to-float and float-to-fixed conversions (the former is `hgByteToUnit` again, with its
  `return 0.0f` after the computation). `vgfixed.c` (`0x2d610`-`0x2d64c`) is the smaller of two mantissa-exponent
  pairs, passed and returned by value in registers (an 8-byte struct is `DImode` on SH).
- `vgpaintobj.c` (`0x2f2ac`-`0x2f37c`) creates and frees paint objects; `vgobject.c` (`0x2fcb8`-`0x2fdbc`) is the
  handle accessors, the path coordinate count over the segment table at `0x49918` and the Bezier evaluators
  (an inline `a + (b - a) * t` lerp, float code between the `__fpscr_values` switches GCC emits for `-m4`).
- Left in asm at first sight: the API context's constructor `0x2af58` (1228 bytes), the fixed-point helpers
  `0x2d2f0`-`0x2d610` and the matrix code from `0x2d64c`. `0x2d958` (matrix times vector) gets within 45 of 78
  with every operand in a local: the original keeps `z` in `fr6` and `m[2]` in `fr4`, and computes `&out[1]` before
  loading the second row.
- The OpenVG implementation (from `0x27480`) has no strings or structure of a published one (Khronos RI, AmanithVG):
  the only paths are Hybrid's own `libs/hgjava/src/c/core/*.c`, so it is Hybrid's in-house engine, decompiled by hand.
- The state API from `0x272e0` is C: `vgmatrixmode.c` (current matrix by mode), `vgerror.c` (`vgGetError`), `vgset.c`,
  `vgsetv.c`, `vgget.c`, `vggetv.c`, `vgvectorsize.c` (`vgSet*`, `vgGet*`, `vgGetVectorSize`), `vgparam.c`,
  `vgparamset.c` (`vg(Get|Set)Parameter*`) and `vgmatrix.c`, `vgloadmatrix.c` (`vgLoadIdentity`, `vgLoadMatrix`).
  `vgchain.c`, `vgchainreset.c`, `vgfreeobj.c` (`0x45b58`-`0x45d90`) are the path segment chain, `vgrelease.c`, `vgpathfree.c`,
  `vgslotnext.c`, `vgchecked.c`, `vgfont.c` and `vgpathcache.c` small queue-side helpers.
  Fifth pass: `vgparamquery.c`, `vgparamstore.c` (parameter dispatch by object kind), `vgdestroypath.c`,
  `vgclearpath.c`, `vgremovecaps.c`, `vgpathinit.c`, `vgpathidentity.c`, `vgpathlength.c`, `vgfinish.c` (the backend
  table's finish and flush), `vgbounds.c`, `vgpaintinit.c`, `vgpaintopaque.c`, `vgpendingflush.c`, `vgstatesetup.c`,
  `vgstatecreate.c`, `vgchainops.c`, `vgtargetcall.c`, `vgtargetcheck.c`, `vgfill.c`, and `hgeglbindvg.c`,
  `hgeglpost.c` in the EGL block.
- `vgrecip.c` (`0x2d1f8`-`0x2d2f0`) is the fixed-point reciprocal over the table at `0x49678`: the struct result is
  built in one local and copied to another, the early `return o;` of the zero branch keeps its own copy of the
  result (cross-jumping merges only the tail), and the first table load goes into the result variable
  (`r = k[0]; r = (r * m + k[1]) >> 14;`).
- `hgeglplat.c` (`0x24d80`-`0x253fc`) is the EGL layer's platform glue: the allocator wrappers over libc, the
  mutex and thread stubs, the pixmap and window checks, `hgeglConfigPatch`, `vgiSetError` and the
  parameter accessors (`vgiParamGeti` and friends). A float read passed to the engine's integer helpers goes
  through an inline `vgiBits(float)`; written as a union at the call the load is folded into an integer load.
  A store whose address is computed ahead of the call on its right side is `(int *)((i << 2) + (int)a)`.
- `vgtablecreate.c` (`0x37858`-`0x3794c`) and `vgtable.c` (`0x379c4`-`0x37b1c`) are the handle tables behind the
  render queue (256 buckets hashed by `(p >> 2) % 255`, nodes of `refs`, `obj`, `next`, the count at `0x400`). The
  queue functions called `Add` and `Remove` were each other's: the table's `Add` (`0x37a10`) allocates the node,
  `Remove` (`0x37a94`) takes the kind it releases with. `vgiTableDestroy` (`0x3794c`) stays asm between the two
  objects: it matches except for the call address of its `vgiTableRemove` call, `bsrf r0` in the firmware and
  `r1` here. With `vgiTableRemove` declared `void` it matches, but `vgiQueueRemove`'s three calls then take `r0`
  where the firmware has `r1`.
- `fontface.c` (`0x6dd4`-`0x709c`) is the font manager over the T2K scaler (list of faces, lookup by name and style,
  `hgFontSetSize`, metrics rounded away from zero by an inline `hgRoundOut` on 16.16 values read through the
  scaler's `int` array at `face + 0x42c`). `0x709c` (`hgFontGetMaxGlyph`) stays asm: it gets within 5 lines
  with an `unsigned short` helper and `p` pinned to `r1`, the last rounding pinned to `r3`; the original ends `extu.w r3,r2` where ours uses `r1`; the original keeps `b` in `r1` (`mov r3,r1; add #64,r1`, then `r2 = b[11]; r1 = b[13]`),
  ours in `r2`. `hgjheap.c` (`0x40bc8`-`0x40d0c`) and `hgjheaprun.c` (`0x40d9c`-`0x40dc0`) are the heap's cell
  accessors, free-run list helpers and lookup. `hgHeapRehash` (`0x40d0c`) stays asm: the original copies the bucket
  base into `r4` after the `memset` (`mov r9,r4`) and hoists `4`, `-27`, `-23` into `r5`, `r8`, `r0`, with the key's
  address computed ahead of the length test; ours keeps the base in `r9` and hoists into `r4`, `r5`, `r6`. The
  key mix is `(v << 5) | ((unsigned)v >> 27)` on an `int`: an `unsigned` `v` folds to `rotl` chains.
- The engine's float helpers: `hgunittobyte.c` (`0x4229c`), `hgfloat.c` (`0x42440`, float bits to int), `hgfloatsquare.c` (`0x42074`: the product `m * m` goes through a `union` of `long long` and two words so the high word is read once, `sts mach,r0`; `m`, the `0x80000000` constant and the result are pinned to `r2`, `r3`, `r0`), `hgtrig.c`
  (`0x42b24`, sin and cos over asm kernels), `hgfloatclean.c` (`0x42ea8`, denormal/NaN and infinity cleaners).
  Parked in asm: `0x42490`, `0x424ec` and `0x42548` (float to int rounding either way, scale by a power of two) and
  `0x422f8` (retried: the result variable and the sign mask are one register, `r = (int)x >> 31; ... r ^= v;`, and pinning the parameter copy to `r2`
  and the exponent to `r5` gives the original's start `mov r5,r2` but still `mov r4,r5; add r5,r5` without the temporary) all compute `(x + x) >> 24` into a temporary and move it into the parameter's register (`mov r1,r4`);
  ours adds in place. `0x41e54` (float multiply) differs by `sts mach,r7; nop; mov r7,r0` where the original reads
  `sts mach,r0` and keeps the sign in `r7` (ours `r8`). Also parked: `hgFixedToBits`, `hgFontName`, `hgHeapInit`, `hgHeapFind`, `hgSetBits` (register
  allocation or `sts mach` reads differ), `hgeglConfigMatches`, `hgeglIsBoolean` (alone it ends at 2 mod 4 and shifts the
  next unit), `vguRect`, `vguPolygon`, `vgiUnk371e8`. `vgiLock`, `vgiUnlock` and `vgiGetContext` (`0x24688`-`0x2481c`)
  match mnemonic for mnemonic but four bytes differ. Parked in the fourth pass: `hgeglIsBoolean` (`0x23714`, an object ending at `2 mod 4` before an asm unit moves
that unit by 2), `0x431d4` (`vgiHolderCreate`: the original tests the call result with `negc`, ours folds the
`!(p == 0)` into `tst`/`bf`, with an inline helper, a local, a second helper), `0x45d90`
(`vgiChainAdd(l, x0, y0, unused, x1, y1)`: the stack arguments `x1`/`y1` are read from their slots at each use,
ours cache them in `r9`-`r13`; as a by-value struct or through a pointer it does not change), `0x3cc84` (`vgiMapPoint`: the shift gets `r6` and the flag `r3`, the original `r8` and `r0`), `0x4306c` (`hgFloor`
over the float bits: the original works on one `r0` copy of `x` and compares before masking, ours masks first; retried with the compare
before the mask, `x + x` kept live by an `__asm__` use so that it is copied (`mov r1,r7`) and a pinned `r0`: the mask goes to `r4` and `~mask & s` to `r2` in
the original, ours `r1`/`r2`/`r7`),
`0x281b8` (`vgMultMatrix`: same nine cleaned values as `vgLoadMatrix` but the local `float[9]` changes which of them
spill and which stay in `r10`, `r9`, `r8`). Not tried: `0x3f8f0`, `0x41268`, `0x41ab0`, `0x41d14`, `0x42190`, `0x42358`, `vgClear` (`0x28390`), `0x23d04`, most of the engine at `0x25xxx`-`0x3exxx`.

Parked in the fifth pass:

- `0x2e9b0` (`vgiNormalize`, unit vector as an 8-byte struct): everything matches but the two products, the original
  reads `mul.l r4,r7; sts macl,r2; neg r0,r3; mul.l r5,r7`, ours `sts macl,r3` and the `neg` after the second `mul.l`.
  `0x2ea4c` (same with the exponent passed in a third word): the original keeps the squared length in `r6`, ours `r7`.
  `0x4269c` and `0x42738` (table square roots): the original uses no callee-saved register, ours five.
- `0x3188c` (quadratic roots): `negc` on the sign test and the square root result reloaded from `fpul`.
- `0x40ee4` (heap lookup by key): the key is copied to `r11` after the bucket test, ours holds it in `r10` from the
  start, with a `kk = key` local, an inline equality helper or both. `0x3bed4`: the original reuses `r10`/`r11` for the
  rectangle after the zero pair. `0x2fdbc` (cubic Bezier tangent): the products go through a dead stack slot.
- `0x652c` (case-insensitive substring search over UTF-16): the original keeps six callee-saved registers, with the
  first character folded once per outer iteration; plain loops give two or three.
- `0x23e30` (`hgeglBindGL`): the stack argument `f` is read from its slot at each use, ours caches it in `r13` and
  spills `native` to `fr12`. `0x28618` (`vgCreatePath`): `datatype` and `scale` swap registers, the original tests
  the range with `cmp/hs`. `0x27e10` (`vgGetParameterVectorSize`): the paint case ladder and the shared `return` differ.

Facts from the fourth pass:

- An object may end at `2 mod 4` only when the next unit is a C object: `hgeglcaveat` (`0x249a4`-`0x249e2`) then
  `hgeglconformant` (`0x249e2`-`0x249fc`). An asm unit after it moves by 2.
- A call whose pushed argument (`add #-4,r15`) is popped by the epilogue's `add #N,r14` is the last statement of a
  function that returns early elsewhere: `if (cond) { error; return; } call(...);`. With an `if`/`else` join the pop
  is emitted straight after the call (`vgSetf`, `vgSetiv`, `vgGetParameterfv`).
- Parameter checks of the OpenVG API: `if (a | b)` of two `==` tests is two inline `==` helpers (`vgiTypeIs`), a flag
  reused later (`z <= 0 && ...`) is a local assigned once, `z = values == 0; c = count > 0; if ((z & c) || ...)`.
  `vgGetVectorSize` is a `switch` listing every case of the byte jump table.
- A float result chosen between `0.0f` and a stored field through `lds`/`fsts` to `fr1` is `int r; if (ctx == 0) r =
  0; else { int e = ...; ...; r = e; } return r;` (`vgGetError`).
- Constants loaded as a pair (`mova; fmov @r0+,fr1; fmov @r0+,fr2`) are two locals assigned right before the stores,
  after the call that precedes them (`vgLoadIdentity`, `vgLoadMatrix`).

Facts from the fifth pass:

- A hidden function referenced by address through `@GOTOFF` is declared `__attribute__((visibility("hidden")))`,
  or the table gets a GOT entry and the file grows by 4. A data address typed into a declaration (`d_0004a7c4`) is
  not checked by the function compare: the build verify is.
- A table of function pointers filled in a struct (`vgchainops.c`) and a `switch` on `n & 7` with `default:` and
  `case 7:` stacked (Duff's device, `vgwordfill`) compile as is.
- Float constants loaded as a pair (`vgiPathApplyIdentity`) are `one` and `zero` locals assigned before the stores.
  A min or max of a field with its address reused is an inline `float o = *d; if (!(v > o)) o = v; *d = o;`, and when
  the second operand is a load from an array it is taken inside the helper as `s[i]` with the index a parameter.
- A stack argument pushed after a call that computes a pointer argument needs that pointer in a local first
  (`vgiParamQuery`); an error exit shared by two tests is a `goto` into the block (`vgiParamStore`).
- A zero kept across a call in a callee-saved register is a local assigned after the pointer it follows
  (`vgiPaintInit`: `c = p->color; z = 0;`); `unsigned k = 0x1b00` as a variable keeps `cmp/hs` against one register.
- Large frames of the EGL binders are one `int buf[N]` with `buf + 24` style pointers at each use.

Parked in the sixth pass:

- 0x429ec (float times 1/ln2 fixed, hand-expanded 64-bit shift): structure matches in the first try but the original keeps the product halves in r1/r9 and the mantissa in r7, saves r8 unused, exponent in r3; ours r2/r3/r4/r5/r6/r7 differently allocated (76 vs 80 insns)
- 0x2e7e4 (normalize two ints to a shared exponent, 12-byte struct returned through r2): leading-zero ladder is `if (v <= N) n += k; else v >>= k;` and matches; the original has a 24-byte frame with the shifted pair stored at 12/16 and the exponent at 8 and then copied out (x computed after y, x in r8), ours keeps 12 bytes and x/y in r8/r9; `ax`/`ay` locals, a pair struct and an inline pair-shift helper did not change it
- 0x42a8c (int to float bits): the abs, count-leading-zeros ladder (`if (v <= N) n += k; else v >>= k;`) and shifts all match; the original keeps the absolute value in r7 and the argument's r4 untouched (`mov r1,r2; xor r4,r2; mov r2,r7; sub r1,r7`), ours folds it into r4 (an inline abs helper, an `x ^ s` temporary and the expression written twice give the same)
- 0x420cc (float from mantissa and exponent, clamps to 0x7f7fffff and 0): everything matches in the second round except the position of one move: the original copies the mantissa (`mov r4,r3`) ahead of `cmp/pz r2; neg r2,r1`, ours after the `neg`; the `if (sh < 0) m = a << -sh; else m = a >> sh;` form, a ternary, `m = a` first and the reverse order do not change it or are worse; the clamp mask is `int pos = e > 0; r & -pos` and the abs is `t = s ^ x; a = t - s`; retried: `if (sh < 0) r = a << -sh; else r = a >> sh;` with `t = s ^ m; a = t - s` and `pos = e > 0; f & -pos` leaves only `mov r4,r3` after `cmp/pz r2; neg r2,r1` instead of before (about twelve shift forms tried)
- The tail command family (`0x46d8c`, `0x46e04`, `0x46ed0`, `0x46f20`, `0x46f84`, `0x46ffc`, `0x4704c`, `0x4709c`,
  `0x470ec`, `0x4715c`, `0x471d0`, `0x47240`, `0x472b0`, `0x47358`, `0x473c8`, `0x47418`, `0x47484`): shape is
  `if (t == 0 || *t == -1) return 4; if (hgsSend(*t, cmd, &m, n) == 0) return 3; return 0;`. The only difference is
  that the original loads the call address of `0x47570` right after `mov r0,r4`, ahead of the command constant in
  `r5`; ours loads `r5` first. Return types, an unprototyped or variadic declaration, a function pointer, hidden
  visibility, `-fno-function-cse` and `-O2` did not change it. Retried (`0x46d8c`, whose draft is exact but for that order): the address pseudo is reloaded right before the call after
  `r4`..`r7` are set and sched2 puts `r5` first; a pinned `r5` or `r0`, a function pointer local, an `__asm__` laundered address, `fd = *t` in a
  local, `-fno-schedule-insns`/`-fno-schedule-insns2` and the other `-fno-*` passes leave it.
- `0x46d3c`, `0x46d50`, `0x46d64`, `0x46d78`: the original saves `pr` and a frame before the `jmp` tail call, ours
  is a plain tail call.
- `0x46b1c`, `0x46b70` (wrappers of `0x46420` with `q = p + 0x100`, `r = q + 0x200`): the original loads the call
  address into `r2` and copies `q` to `r0`; ours uses `r1` and holds `q` and `r` in other registers.
- `0x47644`, `0x476e0`, `0x47768`, `0x47804` (devctl): the original loads the call address before the stack push
  and puts the failure exit at the end with its own store (`cmp/hi` for the length test in `0x47768`); ours
  crossjumps the store and orders the pool loads differently. `0x47804` is closest.
- Not tried: `0x47570` (send with timeout, 64-bit time math), `0x30ab4`, `0x3e334` (float), `0x241d8` (540 bytes).

Seventh pass (`vgchaintake.c`, `vgstrokeedge.c`, `fontfacedestroy.c`, `hgeval.c`, `fontname.c`):

- `vgstrokeedge.c` (`0x3bdf8`): word pairs copied through the same two registers (`mov.l @(36,r9),r1; mov.l @(40,r9),r2`, then both stored) are 8-byte
  `struct { int x, y; }` copies; the function takes two such pairs by value (`r5:r6` and the first stack slots, `r7` an unused int
  between them). Written as single words the loads go through `r1` alone.
- `fontfacedestroy.c`: the `mov.w 0x3fc,r1; add` base repeated before each access is a nested struct at that offset (`f->t.scaler`), not
  flat fields. The T2K calls are PLT stubs; `out/` scripts can map a stub to its GOT slot (`mov.l pool,r0` then `@(r0,r12)`) and the
  slot to its import through `objdump -R`.
- `hgeval.c` (`0x461e4`): a plain `switch` over operator codes 19-36 with `return a OP b` per case; `a / b` is the `__sdivsi3_i4` call
  through the GOT. `&&`/`||` of two `!= 0` tests and `!=` come out as the `negc` forms without helpers.
- `fontname.c` (`0x63f4`): two zero locals declared one after the other share a register, so `err` is stored from the register of
  `len` (`int len = 0; int err = 0;`); a loop counter initialised inside the branch (`i = 0;` before the `strlen` call, `for (; i < len; i++)`)
  keeps its `mov #0,r8` there.
- An asm function that C code already names (`vgiPathBounds`, `vgiPathGet`, `hgFontFaceDestroy`) has an `__asm__("FUN_...")` label in a
  header or another C file: remove it when the function moves to C.

Parked in the seventh pass:

- `0x32918` (`vgiPathBounds`, `if (x0 > x1 || y0 > y1)` write four outputs `0, 0, -1, -1` else the four fields): the original recomputes
  `o + 68` and `o + 72` for every use (`mov r8,r1; add #68,r1; fmov @r1,fr1`); ours keeps them in `r2` for the later store. Everything else
  matches once the parameter is the struct itself (a cast local moves `mov r4,r8` behind the first load); `<=`/`&&` form, swapped operands
  and `volatile` fields are worse.
- `0x344a0` (`vgiPathGet`, copy path coordinates, the float type through the cleaner `0x42ea8`, others `memcpy`): the original keeps `o` in
  its stack slot (`mov.l r4,@r14`, reloaded at each use) and `before` in `r10`; ours keeps `o` in `r11` and spills `before`.
- `0x2e898` (normalise an array of pairs to `bits` and a limit; ladder, min, shift loops all as in `0x42a8c`): the original keeps `n` in
  `r13`, `bits` in its stack slot and the limit read from its argument slot, `o` in `r0`; ours uses `r8`-`r10` for `n`, `bits`, `limit`.
- `0x40324` (clip up to 32 rectangles to the surface, bounding box): matches except `cmp/hs r6,r1` (`n <= 32` kept as `mov #2,r0; bf`)
  where ours emits `cmp/hi r1,r6`, the `ctx + 0xfc` base in `r3` (ours `r2`) and the first rectangle address built as `mov.w ..,r1;
  add r4,r1` (ours `mov r4,r0; add r1,r0`); an array of rectangle structs, a pointer set inside the empty branch and an `n <= 32` wrapper
  did not change them.
- `0x31328` (`vgiPathCreate`: allocate 104 bytes, clamp both capacities to `0x10000`, floats `0` and `-1` stored without locals, caps in the
  first stack word): matches except `mov r11,r0` ahead of `tst r11,r11` for the datatype size (`0` gives 1, `1` gives 2, else 4); the
  copy follows the test in ours with nested `if`s, a ternary, a `switch` and an inline helper (the last is worse). The clamp is
  `int m = 0x10000; if (m > v) m = v;` and a failed data allocation still stores the header.
- Looked at, not tried: `0x43c2c` and `0x43af0` (texture coordinate wrap with fixed-point fractions), `0x448d0`, `0x2d514` (eight-step
  float bisection through a two-element stack array), `0x3e604` (as `vguRect`), `0x3a2a8`, `0x6944` (font face constructor, 400 bytes), `0x37ef8`,
  `0x40468`, `0x28390` (`vgClear`, 700 bytes), `0x23d04` (field copy with seven products).

Eighth pass (sweep: `fontfileread.c` `0x6628`, `hgssend.c` `0x47570`):

- Ghidra here loads at base `0x10000` (add it to every address) and its project directory must be outside `.claude` (a leading `.`
  in a path element aborts the headless import). `-noanalysis` plus `DecompileAt.java` is enough for single functions; a full
  `FindFunctions` export misses almost all of the untried entries.
- `hgFontFileRead` (`0x6628`): `for (i = 0; i <= 1; i++)` retry loop over `fopen`/`fseek`/`fread`/`ferror`/`fclose`; a `return n` inside the
  loop duplicates the `mov r9,r0`, a `break` to the shared `return n` matches.
- `hgsSend` (`0x47570`): the two 64-bit limits are read from memory (`mov.l @(4,r1),r2; mov.l @r1,r1`), not folded: GCC folds a `static
  const` scalar or array. Two labels defined in file-scope `__asm__` in `.rodata` (`hgsLimit`, `hgsSpan`) and declared `extern const
  unsigned long long` keep them as loads, each with its own address; their `.rodata` range is the object's own (`0x4a820`-`0x4a830`).
  The `0x104` branch lands at the end when written as `if (!(used > hgsLimit)) { ... } else r = 0x104;`.
- Objects are assembled with the assembler's default section padding; `--no-pad-sections` turns the `.text` padding between function
  sections from nops into zeros.

Parked in the eighth pass (tried, one main difference each):

- `0x6724` (font stream read through a 1 KB cache): the original keeps len in r8 and the copy count in r9 (ours the reverse), and tests a constant 1 at the loop top and bottom (mov #1,r1; tst r1,r1); an ok flag local spills it
- `0x345ac` (ceil/floor of four bounds against lo/hi, 0x329d8 fills them): matches except the return-0 exits: ours loads mov #0,r0 before each bt, the original shares one mov #0,r0 at the end with mov #1,r0 before the last bf; || chain, else-if chain and an ok flag are worse (extra r11)
- `0x23d04` (hgeglSurfaceFormat, fill config from surface and attribute array): matches with a nested tail struct at +64 and a surface struct with kind at +64 / flags at +104 (gives the @(0,rn) stores) except the running value v of the two add/sub chains sits in r2 (original r1), b = d + 64 is built before the first store (original after the first two), and the copies of r6/r7 are swapped; advancing p in place instead of a p2 copy loses callee-saved registers
- `0x41ab0` (hgHeapRealloc): all control flow matches (cap ternary, 'size > cap ? 0 : p', 'memcpy(n, p, size > cap ? cap : size)'); differs in the load of the word before p (ours add #-64,r1; mov.l @(60,r1) where the original has add #-4,r1; mov.l @r1,r1), cap built straight in r8 (original builds it in r1 and copies at the join) and the memcpy address in r2 (original r1)
- `0x3a2a8` (vgiStateSync on the nested 64-byte state blocks at 0xfc..0x1fc of the context: refresh, copy a pair, z = f28 reused as the flag, zero pair, call 0x3cc84): logic is clear and the pair copies match as 8-byte structs; the original keeps the flag in r11 and the two zeros in r9 and r10 (ours flag r10, zero regs differ), and builds the 0x17c block pointer before the zero test; a stack VGPair zero was worse
- `0x30ab4` (float code): compare materialisation differs and len is copied to fr0
- `0x3773c`: final boolean comes out double-negated
- `0x3c8a0` (vgiClipUpdate): stack pair offsets and frame size differ (original saves r8-r12), block pointers sit in different registers

Ninth pass (breadth sweep, `vgpathreserve.c` `0x32bf0`):

- `vgiPathCacheReserve` (`0x32bf0`): the segment loop tests `d->numSegs` in its condition (the count is also read once into a local for the later tests); the coordinate count is a `switch (seg & 30)` with cases 0-8 adding 1, 10-16 adding 3, default 16. An error exit calls `vgiPathCacheDestroy`. `VGIPathCache.unk00` is the source path pointer.
- A matched callee has no `FUN_` label any more: declare it by its C name (`vgiTargetCheckStep`), not with an `__asm__` label, or the link reports it is not in a unit.
- An object is one contiguous range: a matched function cannot sit behind an unmatched one inside the same file's range (`vguRect` needs its own file, not `vgu.c`).
- Little-endian SH4 passes the first float argument in `fr5`, the second in `fr4`, the third in `fr7`, the fourth in `fr6`.

Parked in the ninth pass (tried, one main difference each):

- 0x3e220 (vguPolygon: seg byte, loop of vguAppend per point, closing 0): ours puts seg at sp+0 and p at +4 where the original has p at +0, seg at +8, &p[1] spilled and 4 hoisted in r13; locals order, ps/py pointers and a block-scoped seg did not move it
- 0x38878 (add segment lists to a target: begin, per-short-quad vgiTargetCheckStep with <<4 and x/y offsets, end 0/1): matches except registers, the original has descriptor in r13, x r9, y r10, list node r11, ours d r10, x r13, y r11, n r9; declaration order of locals did not change it
- 0x28b38 (vgModifyPathCoords: handle, caps & 4, argument range, alignment 2 for datatype 1 / 4 for 2 and 3, vgiPathGet): everything matches except the datatype test, the original loads it twice and tests 'cmp/eq #2; bt; cmp/eq #3' sharing one aligned-4 call and one error block, ours folds the pair to 'add #-2; cmp/hi #1'; separate ifs duplicate the error block, a switch with goto moves it to the end
- 0x28964 (vgAppendPathData, same wrapper shape as 0x28b38 with the segment loop 'seg & 30 > 24' / 'seg & -32' errors): the same datatype 2/3 test difference
- 0x2d7c0 (3x3 matrix inverse, cofactor determinant, returns 0 for det == 0, source copied to a 36-byte stack matrix before the stores): formulas and stores are as the original, but it loads m4,m8,m7,m5 up front and computes m4*m8 first (ours multiplies m7*m5 first, loads in a different order, fr12 for the first cofactor); separate product locals did not change it
- 0x3e334 (vguRect: p = {x, y, x + w, y + h, x}, vguAppend 5 segments, w <= 0 or h <= 0 gives 0xf001): everything matches except the size test, the original materialises each compare (fcmp/gt; mov #-1,r2; negc r2,r1; tst r1,r1; bf/bt) where ours branches on T directly; '<=', '!(a && b)', '!(a > 0) == 1' (xor form) and an int 'bad' local did not give it; 0x3e42c (vguRoundRect) is the same shape with 7 arguments and 26 coordinates
- 0x31144 (cubic control-polygon length: three point distances through hgFloatCleanFinite and the soft sqrt 0x42738, chord, tolerance (chord + poly) * 0.5 * 0.001 through hgFloatClean, then 0x30bb4 with depth 0, the eight coordinates, the tolerance bits and FLT_MAX): pointers advance with post-increment loads (*a++) and the result matches in shape, but the original keeps the x difference in a stack slot (12-byte frame, b.x at +8, differences at +0 and +4) where ours keeps everything in float registers; HGFloat unions for the difference and the sum did not force it
- Soft-float routines (clz ladders, reciprocal table, polynomial `dmuls`): `0x42598` (divide, byte table through the GOT), `0x41ed0` (add), `0x427d0` and `0x428d4` (sin and cos cores: `long long` accumulators kept in stack pairs), `0x42f20` (fraction): not drafted, each is as long as the parked `0x42a8c` and `0x420cc` with the same ladder
- Looked at, not drafted (many callees on unnamed asm helpers and nested context blocks, each needs a prior pass over its callees): `0x24be8`, `0x3ccf0`, `0x384b4`, `0x386d4`, `0x3a3bc`, `0x3a090`, `0x3b384`, `0x3c6d8`, `0x3ddc8`, `0x430c4`, `0x45e48`, `0x46304`, `0x6c0c`

Tenth pass: matched vgiTexelRow, vgiPointBisect and hgPatchField. Parked (tried, one main difference each):

- 0x43c2c (texel mip blend, two vgi fetches at 0x43af0 then vgiColorLerp): matches except t is in r11 and &b in r13 where the original has them swapped; declaration order, an explicit pointer to b did not change it
- 0x430c4 (block read: check, table entry, 64-bit fetch kept in a volatile stack pair, big-endian word swap guarded by the 0x12345678 byte, write, queue clear): matches except the original keeps idx in r9 and a in r8 (ours reversed) and the loop end in r5 (ours r6)
- 0x3ddc8 (chain of 8-byte point steps through vgiForwardTarget with two 14-bit matrix products per step): ours spills the fourth argument into fr12 and builds zero pairs from fresh registers where the original keeps u/v zeros in r9/r10 and the sub-block pointers (+64, +124, +0x1fc) in different registers
- 0x42358 (float bits to 64-bit fixed with exponent offset: clamped shift ladder of 32-bit words, 64-bit add of the sign, saturate through a stack long long, xor sign): transcribed word by word; GCC folds the mask selects and the (s & 31) == 0 test into movt/neg forms and drops the zeroed stack pair
- 0x24be8 (hgeglConfigPick, the choose-one loop over config ids with the exclusion list): logic and call sequence as the original; the original keeps wanted spilled in fr12 and list in r13 where ours keeps wanted in r13 and spills list, count and pixmap together
- 0x40468 (vgiRasterPush, append a row to the raster slot table): matches except the four limit stores: the original loads both constants first, stores the first at @(32,r9) and the other three through r1 = p + 32 (ours reloads a constant and addresses all through one base); sub-block pointers through (char *)r + 0xfc recomputed per use matched everything else
- 0x39f1c (vgiLevelsSetup, per-axis float exponent max over n points, shifts clamped to 26 - exp, hgFloatToFixed 0x422f8 per coordinate, optional low/high split at +0x13c block): shape and the block pointer at +0x13c as in the original; the exponent loop differs in registers (original keeps ex r7, ey r8, the offsets 0x10c/0x110 in r9/r6 and two separate -23 shift constants, ours r3/r7 with one shift constant)
- 0x375a4 (vgiColorSlotSet, four floats to 14-bit components at +0x2b4 through vgiFtoi): matches except the three fmov saves of fr4/fr7/fr6 into fr12-fr14, which the original schedules after the dirty store and the pointer setup (ours before)
- 0x316ec (vgiBoundsQuad: extend by p0, p2 (and p1 when second), else derivative roots of the quad per axis through vgiQuadAt and vgiBoundsAddX/Y): call sequence and logic follow the original; the original keeps the 16-byte a/t block in memory with a load after every store while ours promotes the float array to registers, and a struct pair instead zero-initialises it
- 0x6c0c (hgFontManagerInit: scan each path for .ttf, hgFontFaceInit 0x6944 per file, drop duplicates by name and style, count): registers and every call match; the original lays the shared success tail (last = face; n = n->next; count++) after the init-failure block where ours emits it right after the found/not-found test; rodata is the 5-byte ".ttf" at 0x47940
- 0x384b4 (vgiPathApply(o, c, h): probe 0x386d4, find 0x38204, flush and fence sync retry, bind 0x38878 with 0x40000 twice through vgiRefRelease): logic and callees as the original; the original holds c in fr12, 0x40000 in r8 and a copy in r9 and keeps flushed and result in the frame, ours keeps c in r13 and reloads the constant through fr12
- 0x42598 (soft float divide, byte table at 0x49c80 through the GOT, three Newton steps, dmulu): drafted from the Ghidra shape; the original tests (x+x) and (y+y) for zero, indexes the table from (d << 8) >> 23 and sequences the multiplies differently, ours is far from it
- 0x427d0 and 0x428d4 (sine and cosine polynomial cores on 64-bit products of the reduced angle): drafted from the Ghidra shape with long long products; the original keeps three zeroed 8-byte stack locals (frame 24) holding every dmulu result and reloads them, ours keeps the products in registers (frame 72-80), far from a match
- 0x42f20 (hgFrac, float fractional part): the original tests (x+x)>>24 with signed compares and keeps the exponent in r3; ours differs from the third instruction (cmp/hi against a mask, different register for e), 166 vs 156 lines

- Lessons: add a new object before `@libimg` in the link file (address order); switch callers from the `__asm__("FUN_...")` label to the C name (hidden visibility when `@GOTOFF` is used); a jump-table switch needs five case labels; a clamp `~(pos >> 31) ^ 0xc0000000` matches where a ternary does not; a volatile union stack pair reproduces a 64-bit fetch kept in memory; sub-block pointers as `(char *)p + off` recomputed per use.
- Still untried: `0x46420`, `0x37d00`, `0x35b18` and the longer engine functions from `0x3728c` up (`0x33fd4`, `0x31964`, `0x43cec`, `0x40618`, `0x3bf88`, `0x346e0`, `0x3aefc`, `0x3d904`, `0x3fe5c` and the rest of the list).

Eleventh pass (sweep; each entry one draft plus at most two shape changes, no match):

- 0x42190 (long long to float bits with exponent: sign, negate through `negc`, clz ladder, shift split on the 31 test): ours folds the 64-bit abs and the sign copy into other registers (`mov r4,r9` first, `or` on a zero pair); a branch on `hi < 0` form is closer but still copies the pair
- 0x2430c (path coordinate append: allocate segments, size by datatype 0/1/other, copy, cleaner loop for floats, free old, `FUN_0003157e`): the original keeps its seven locals in the frame (16 bytes) with coords in `fr12`; ours promotes them
- 0x241d8 (`hgeglContextDestroy`): the original has a 20-byte frame with the surface fields held in stack slots and tests `a == native` and `a != 0` as two branches; nested ifs gave 199 against 204 with the frame at 16
- 0x386d4 (clip rectangles to a bounds box, `0x40324` set, floats of the box): ours 195 against 210; the original spills the running maximum to the frame and uses `r10`/`r11` for the minima
- 0x432fc (texel fetch with wrap modes `0x1d00`-`0x1d02`, border colour copied to a return buffer, `vgiPixelColor`): 259 against 264, the original builds the border in the frame before loading the constants
- 0x31cd4 (segment extents through identity matrix and two callees): 191 against 202, the original saves `fr12` for the second argument
- 0x3ccf0 (rectangle against clip box, `-(x >> 31)` mask): `x & ~((int)x >> 31)` gives the `shll; subc; not` form, but the original keeps seven callee-saved registers and the arguments in `r8`/`r9` ahead of the constants
- 0x45e48 (line between two fixed-point points with exponents, 0x2eaf0 split, `0x45d90` per piece): 199 against 258, the original zero-initialises three pairs in the frame first
- 0x3c6d8 (step of the clip walker, matrix products and `0x2e7e4`/`0x2e9b0`): 199 against 228, a 44-byte frame in the original with zeroed pairs
- 0x3b384 (stroke begin: four `0x2e7e4`/`0x2ea4c` lengths, `0x3b598`, `0x3bdf8`): 247 against 266, the original zero-initialises pair locals
- 0x3a3bc (clip walker end): 211 against 238, a 24-byte zeroed frame in the original
- 0x3a090 (clip box update from the 0x14c.. fields, per-point products): 237 against 268, pair temporaries in the original
- 0x4499c (texel mip fetch loop, hgFrac, float to fixed, `0x43c2c`): 203 against 234, the original keeps the argument pair in the frame

Twelfth pass: matched vguAppend (`0x3df40`). Retried and parked (draft compiled; the original keeps pair locals and out structs in the frame, ours promotes them) or untried before, now drafted (compiled, not matching):

- Lessons: a `switch` on an `unsigned` index with cases 0, 1, 2 gives `cmp/eq #1; bt; cmp/hs #1; bf; cmp/eq #2` (a signed index gives `cmp/gt #1; tst`), with the case-0 body first when it is written first; one `int i` per case block gives the per-case loop registers. Variable shifts in soft-float code are plain `x >> n` and `x << n` (`neg; shld` / `shld`), not a signed-count helper (that gives a compare ladder). A pointer used by a loop only through a copy (`const float *c = coords;`) keeps the parameter itself in `fr12`. Struct results (`V3 f(x, y)`) arrive through `r2`. Ghidra addresses are file address plus `0x10000`, also in its callee names; its output for float code is unreadable (read the asm), integer code translates one to one.
- 0x3e42c vguRoundRect: draft 227 vs 236, args/pool/stores follow, float compare w>0 not materialised (negc/tst), h/aw swap fr13/fr14
- 0x7278 (glyph fetch: bitmap and metrics out, 0x5b50 with stack args 3,0x82,&err, copy rows into the context's buffer): draft 333 vs 352; draft keeps dst pointer in fr12 as the original, differences in register order (r11/r13) and frame 16 vs 12
- 0x40fac (cache allocate: sum free list, evict oldest, compact by moving, hash-chain insert, returns pair ptr/moved): draft 321 vs 350; the original keeps the frame (28 bytes) with the pair result and several locals in memory, ours promotes them
- 0x3fb74 (fixed-point lerp with a 64-bit restoring division in two loops, clz ladder, two 64-bit products): draft 187 vs 372; the original zero-initialises about twenty pair locals in a 120-byte frame, ours keeps the division state in registers
- 0x3c3ec (clip walker: two 0x2e7e4 results, exponent min, shifted products, bisect with recursion): draft 389 vs 374; the original zero-initialises six pair locals in a 96-byte frame and holds the out structs at frame 0 and 12, ours frame 64
- 0x41ed0 (soft float multiply-add a*b+c: masks in place, dmulu, clz ladder, variable shifts are plain >> and <<): draft 209 vs 210; header and ladders as the original, the original keeps the product in r8 (no copy), the exponent in r7 off a copy of a and dmulu.l r2,r1 where ours has r1,r2
- 0x3ca18 (set the winding flag and four matrix products at 0x78..0x94 with <<-shift, store 0x210..0x21c, three 0x3df00 calls or 0x3ddc8): draft 245 vs 310; the original zero-initialises eight pair locals and passes them as stack arguments, ours omits them
- 0x3ac50 (stroke start: three segment deltas, degenerate case to 0x3a598, perpendicular through 0x2e7e4/0x2e9b0, 0x3bed4 or 0x3b384): draft 245 vs 342; the original zero-initialises six pair locals and passes them to the callees
- 0x28390 (vgClear: lock, bounds check, saturating x+w and y+h as floats, 0x37200/0x375a4/0x37728 setup, rectangle job through 0x38608): draft 267 vs 324; the original keeps the 0x288/0x290 pair as a 64-bit fetch and builds the job through frame temporaries before the stores
- 0x243f4 (hgegl table getter: kind 0..2, lazily allocate 0x3c/0x40 byte tables, init through the function from 0x251d4, check with 0x24370/0x2439a, free on failure): draft 285 vs 330 with one guarded block; with the early return and the duplicated unlock returns 325 vs 330 (original branches kind > 2 to the end)
- 0x3a980 (stroke segment: 0x3ac50 shape with the third-of-delta products through 0x55555555 and 0x3c3ec): draft 315 vs 360; the original zero-initialises pair locals and keeps the stack argument pairs in the frame
- 0x42bbc (acos: polynomial through 0x41ed0 multiply-add, 0x41d14 sub, 0x42598 divide, 0x42738 sqrt, signed compares on x & 0x7fffffff): draft 371 vs 374; the original keeps x in r9 and the address of 0x41ed0 in r11 (a call through a register), ours loads it per call
- 0x3e73c (coverage mask of one cell row: 16-way fall-through switch of compare bits, byte-wise saturating adds from the table at 0x49b40, optional second sample mask from sixteen offsets): draft 580 vs 500; the original uses a 8-byte frame and keeps the running offsets in registers, ours spills the sixteen sums
- 0x3eb24 (coverage of one raster row: collect the pending edges into the list, per edge the span in 1/16 units with the 0x49b40 byte-wise adds or the winding sum, shrink the active x range, store minx/maxx): draft 424 vs 426; not compared further
- 0x3d550 (round join: fan of rotated unit vectors by the cos/sin pair at 0x98/0x9c, products at 0x78..0x94 with << shift, 0x3df00 pairs, closing quad): draft 451 vs 474; the original keeps pair zeros and the four points in the frame
- 0x3a598 (stroke end cap: perpendicular via 0x2e7e4/0x2e9b0, 0x2d610 squared lengths, round-cap loop with 0x396bc/0x3971c steps and 0x3ccf0/0x3ca18 per step): draft 405 vs 500; the original zero-initialises pair locals and keeps the loop state in the frame
- 0x41778 (pool free: boundary-tag chunk with size from the tag or the next pointer, bin index through the byte table at 0x49bc0, coalesce with both neighbours, return the whole page to the owner through h+8 or h+0x18, small-block path with the per-page count): draft 421 vs 412; not compared further
- 0x2396c (surface pixel data buffers: size query by mode 0/2/other, width/height change frees the three buffers, formats sizes from 0x2331c, allocate with 0xff fill for the third, rollback on failure): draft 443 vs 460; not compared further
- 0x34b48 (edge setup from the context matrix at 0x284..0x2a8: three 64-bit affine products, common clz shift, nine fixed-point words stored, vtable call at +0x20): draft 347 vs 486; the original keeps each 64-bit product as a stack pair and shifts them word by word, ours lets GCC use the 64-bit shifts
- 0x42190 (hgScaleLL, retried): `long long` parameter 130 against 134 (v == 0 gives tst/bf/tst where the original has mov; or; tst, and it negates in place where the original copies the pair to r7/r8 first), a union pair 132 against 134 (two callee-saved registers where the original saves three, s kept in r10); not matched
- 0x3430c (path coordinate append, retried; the pass brief said 0x2430c): plain locals instead of a struct and a block-scope copy of the coordinate pointer (`const float *c = coords;` read through a float helper) give the original's registers (r11 segs, r13 sz, fr12 coords) and 199 against 202; remaining: the original spills total, cb and the counts through r2 (ours r5/r1) and keeps nc at frame 16, declaration orders of the locals (seven tried) move the slots but not the temporaries
- 0x35d70 (gradient ramp setup: axis delta and its squared length, reciprocal, two projected components, exponent from the float bits, copy of the 8-byte colour for the degenerate and far cases, or the 0x2f0..0x2fc fields): draft 233 vs 224, the stores after the exponent test are approximate

Thirteenth pass (last sweep; each entry one compiled draft plus at most two shape changes, no match):

- 0x37d00 (render state equality: two words, three 3x3 float rows through the pointer at +0xc against b[2], a 5-float block at +0x30 against c, then kind 2 shortcut or the nine mixed words and the float array loop): draft 248 vs 252; the original keeps the row pointers in r4/r0 and builds each float address with mov/add into r1 where ours uses r1/r2 pairs, and the early failure shares one return
- 0x35b18 (ramp texel base: two int to float conversions through 0x420cc, projected w = x*p + y*q + z, shifts by 22 minus the level from +0xc0 >> 14 through 0x42f20/0x422f8 per mode 0x1c01/0x1c02/other, other clamps the exponent of the larger scaled sum to 0..31 and stores it at +0xc4, then the vtable call at +0x24): draft 297 vs 300; same code, the original keeps the context in r9 and the level in r10 (ours r10/r8)
- 0x23726 (EGL config match: wanted -1 means any, per field wanted > have or have != wanted or mask test, the second block at +64 through its own base): draft 286 vs 291 with non-short-circuit `&` inline helpers (helper argument order have, wanted gives the original's load order) and the +64 block recomputed per use; remaining: the original keeps -1 in r3 across fields and normalises the final result through movt/tst/negc
- 0x3728c (paint state set: copy a 3x3 float block field by field to +0x21c, refcount the paint through 0x2fcc6, 0x2f650 check for kinds 0x1b01/0x1b02, four colour floats scaled by 16384 and clamped to ushort through 0x42490 bits at +0x2ac, 0x2a60c with a table entry, mode 4/2/1 from a flag word, 0x2cb60 for mode 4): draft 391 vs 396; only the float argument registers (original fr15, fr12, fr13, fr14 for the four colours, ours rotated by one) and one pointer copy differ
- 0x33fd4 (dash walk: skip leading segments whose flag byte `& 0x1e` is 2, 0x32de0 to build the cumulative table, binary search over the lengths with a clz ladder start, per-segment 0x30ab4 or 0x305c4 loop in steps of 3 points, normalise the tangent through 0x42ee4/0x4269c): draft 387 vs 412; the original keeps the zero constants loaded together before the loop (fmov @r0+ twice) and the max(x,0)+base as one test with the add shared, ours splits the add per branch
- 0x31964 (cubic bezier extrema: derivative coefficients of the four control points in a 12-float frame, two quadratic root solves through 0x3188c, each root in [0,1) evaluated by 0x2fd60 and emitted by 0x31598, or four 0x31630 point calls when the context flag is set): draft 403 vs 440 with a volatile float frame array; the original keeps the coefficients in the frame addressed from r14 with fewer reloads
- 0x43cec (surface row blit with conversion: flag 0 copies by memcpy of rows or per pixel 0x2c974 fetch, 0x2a40c pattern, 0x2ca00 store; flag 1 reduces each of the four 16-bit channels to the format's bit counts with a 4x4 ordered dither table, replicated bits through a doubling loop): draft 515 vs 522; frame 48 against 44 and the argument loads in the original go through r11/r13 with the flag tested first
- 0x40618 (edge list build for one cell row: bounds test of the row box, per segment record at +0x150 (16 bytes) two inlined span inserts [clamp to the row, take or grow the 20-byte node pool at +0x124/+0x128 through the allocator at +4, link into the row's bucket at +0x60 with the node offset >> 4, rev flag in bit 31], pool failure through 0x41cb0/0x3f8f0): draft 499 vs 536; the original keeps the segment fields and the node in a 72-byte frame, ours keeps them in registers
- 0x3bf88 (cubic flatness walk: three 0x2e7e4 normalised vectors, shifted dot and cross products, the 0x1a0 flag choosing the two bound forms, culling against the box at +0x18c, de Casteljau split with a recursive call and the loop on the second half, then 0x3c6d8): draft 547 vs 562; the original zero-initialises 17 words of out-struct locals in a 144-byte frame before the loop, ours has 56 bytes
- 0x346e0 (edge setup for one texel row/column: out[14] and out[15] from the second object, six matrix words scaled by 2n+1, kind 4 or wrap 0x1d02/0x1d03 takes the plain 32-bit products, else eight 64-bit products with the leading-zero ladder on the abs of the sums, exponents from ctx+0x27c/0x280 clamped to 2..31, shifted words stored at out[4..9], vtable call at +0x20): draft 413 vs 564; the 64-bit shifts compile to libgcc calls where the original shifts word by word with shld and masks, and keeps the products as zeroed pair locals in a 144-byte frame
- 0x3aefc (stroke cap/join emit: 0x2d9f4 setup, trivial case through 0x39f1c/0x3a598, else 0x2e01c fills the point buffer, two cross products of the unit vectors with exponent from the float bits, 0x2d1b4 scale, 0x2e9b0 normalise, 0x3ce70 or 0x3d550/0x3d904, per segment four points copied to +0x10c, 0x39f1c, 0x3bed4 or 0x3b384): draft 515 vs 580; the original zero-initialises the pair locals in a 284-byte frame, ours 240 bytes
- 0x3d904 (end of the round join: points a/b from the matrix products at 0x78..0x94 shifted by the exponent, shrink with the leading-zero ladders when the box is too large, side tests of the cross products, 0x3df00 fans for each side doubled in the original, stores the new points at 0x210..0x21c): draft 503 vs 610; the original zero-initialises eight pair locals in a 112-byte frame and passes some to the callee, ours 20 bytes; the first call of the second fan (two stack words) is approximate
- 0x3fe5c (line segment into a cell row: order by y then x, clip against the row box fields 0x30..0x3c, 0x3fb74 cut at the window edges, unsigned divide for the slope of 6-bit fraction, update the row extents, take or grow a node in the pool as in 0x40618): draft 611 vs 612; the original keeps the window, flip, flag and slope locals in the frame (56 bytes, read back from r14) where ours keeps them in registers (40 bytes)
- 0x305c4 (cubic split at a length parameter: four chord and leg lengths through 0x42ee4/0x42738, tolerance 0.001 of their blend through 0x42ea8, 0x2fe74 finds the parameter, de Casteljau split into the mid point, tangent with three fallbacks when a pair is zero, returns the remaining parameter): draft 512 vs 632; the original keeps every intermediate pair in a 132-byte frame (stores then reloads), ours promotes them to registers
- 0x4350c (bilinear texel fetch: four 0x43290 fetches with border colour fallback for mode 0x1d00, clamp 0x1d01, repeat 0x1d02, mirror and type 4 index forms from 64-bit products, three 0x3a300 lerps by fraction >> 18): draft 625 vs 754; the original zero-initialises the product pairs and holds the four colours and border in an 88-byte frame with stack argument copies per fetch
- 0x26410 (paint parameter setter, vgSetParameter for a paint: type 0x1a00, colour 0x1a01 stored as four floats and 14-bit ushorts through 0x42490, spread 0x1a02, ramp stops 0x1a03 in 20-byte records through the 0x24de8 allocator tag 0xdefa110c, linear 0x1a04, radial 0x1a05, tiling 0x1a06, premultiplied 0x1a07): draft 741 vs 770; the original keeps the four colour floats in fr12..fr15 and the object pointer in the frame (r14), ours spills differently and holds the value pointer and type in r11/r13
- 0x2d9f4 (arc setup, ellipse radii and rotation in degrees through 0x5610 abs, 0x42b7c/0x42b24 sine and cosine, unit-circle centre test of the half chord, two direction pairs normalised through 0x42ee4/0x4269c, nine-float matrix out): draft 553 vs 788; first third read from the asm, the matrix and direction tail approximated, original frame 44 bytes with pair spills
- 0x2f650 (colour ramp table build: 0x24d8c allocation of 0xff8 bytes with the stop offsets and 14-bit colours at +0xf70/+0xe60, stops clamped and kept monotonic, default transparent to opaque pair when empty, 256 entries by 0x2a300 lerps, box-filtered levels, premultiply loop down from entry 0x1fe): draft 731 vs 820; the middle (segment search, level loop) approximated
- 0x3ce70 (stroke step: first call sets the start and the two offset points from the matrix products at 0x78..0x94, later calls choose the turn side by the cross product, the 0x3d1f8 length test against 0x18/0xac and the 0x14-bit round join threshold, emit two fans with 0x3df00 or 0x3ddc8 for style 0x1801): draft 695 vs 880; the original zero-initialises six pair locals in a 104-byte frame and passes the offsets through them, ours 0
- 0x2fe74 (parameter at a given length along a cubic, recursive: leg and chord lengths as in 0x305c4, depth limit 20, flatness against tol and mx/4, de Casteljau halves at 0.5 with every result cleaned through 0x42ee4, 0x2fdbc evaluations, recursion into both halves): draft 1008 vs 936; the subdivision body and the leaf are approximated from the asm, the original keeps the half curves in a 140-byte frame
- 0x39790 (path stroke driver: lock the object, 0x38b7c setup, per segment byte (op = byte & 0x1e, bit 0 relative, count table by op) fetch coordinates through 0x314cc, resolve the end point (close to start, hline, vline), smooth reflections for ops 0xe/0x10, then per op 0x39f1c with 2/3/4 points and 0x3a598, 0x3a980, 0x3ac50 or the arc 0x3aefc, pending sub-path ends with 0x3a2a8/0x3a3bc): draft 577 vs 966; the segment geometry is approximated (floats, relative cases and the arc operand shuffling), the original zero-initialises about 18 pair locals
- 0x2e01c (arc to cubic points: start/end from two pairs, step 1/5 of the angle through 0x2d514/0x2d2f0, rotation of the radii by the cosine/sine pair, the 4/3 tan factor, every product cleaned through 0x42ee4, points out through the point buffer): skeleton draft only, 343 vs 996 (first rotation and the first points read from the asm; the per-segment loop not drafted)

Fourteenth pass (the twelve entries without a draft; drafts in out/wip/hyb14/d):

- 0x46420 (font bytecode interpreter: opcode byte loop, operand count from the nibble table at 0x4a7c8, a 57-way switch for branches, locals and storage, call and return with 12-byte frames, copies through 0x5878, callees 0x46118..0x46304): Ghidra transliteration compiled, 897 vs 894 insns; the original zeroes the pair locals first and keeps the frame at 0x234 with array bases off r14, ours stores the arguments first; not tuned
- 0x3698c (paint/draw state setup: early exits for kinds 0x2002/0x2004, tile kind through 0x3773c/0x2f580, ramp setup through 0x35d70, then the texture mode switch): Ghidra transliteration compiled, 1097 vs 1070 insns; frame 40 vs 28 and the register copy of the context parameter moves; not tuned
- 0x25aec (vgGetParameter-style getter on the context: one case per parameter 0x1100..0x1121 with count < 2 or 5 checks, error 0x1001, array copy loops, float constants through 0x253b0): hand-fixed Ghidra draft compiled, 1161 vs 1170 insns, whole function covered; the jump table makes the diff unreadable, the float cases pass the constant as a float argument to 0x253b0
- 0x3ee78 (cell row coverage walk: a 16-byte mask of the replicated byte, 0x3eb24 builds the row, then a bit-scan over the 32-bit bitmap at +0x394 with clz ladders for the runs): Ghidra transliteration compiled, 1576 vs 1340 insns; Ghidra tracks the frame as a pointer (`puVar25 + -0x178`) so the locals are one pointer plus offsets, ours keeps the frame arithmetic; skeletal on the locals, complete on control flow
- 0x44b70 (per-pixel draw loop: colour fetch through 0x2c974, paint colours via 0x2a40c/0x2a500/0x2a6ec, two switches over the blend modes 0x2000..0x2008, store through 0x2ca00, 0x2caa4 at the end): Ghidra transliteration compiled, 2215 vs 2036 insns, integer only, not tuned
- 0x44100 (textured span fetch with the reciprocal table at 0x4a684, per-pixel clz normalise and 64-bit products, callees 0x532fc, 0x3a300 colour lerp, 0x5878 copy): Ghidra transliteration compiled, 1501 vs 1000 insns; the `ulonglong` products and CONCAT44 macros expand where the original keeps the pairs in two registers; skeletal
- 0x31e68 (path bounding boxes: init the box at +0x3c or +0x50 by the flag, per segment byte op = b & 0x1e and relative bit through the coordinate count table at 0x49918, coordinates from 0x314cc, move, close, line, h/v line, quad 0x316ec, cubic 0x31964, smooth forms with the reflected control point, arc 0x31cd4, six floats of pen/start/control in the frame): hand-written skeleton from the asm, compiled, 1169 vs 1368 insns; every op covered, the callee argument conventions (floats in fr4/fr5, out pointers, stack pointers) are guesses and the float temporaries are fewer than the original's frame pairs; Ghidra's float output (SZ-bit branches, dr pairs) was unusable
- 0x38b7c (stroke setup: output words 7..0x70 from the matrix exponents (0x1e - max exponent shifts, 0x2d1b4 scale constants), 0x345ac range test of the extended box, miter limit and cap/join constants through 0x42738/0x42bbc/0x42490, dash array of up to 16 entries scaled by 0x422f8 with the shift normalisation, dash phase by division and the 0x3971c/0x396bc walk): hand-written skeleton from the integer parts of Ghidra and the asm, compiled, 1021 vs 1440 insns; the float constants and the two dash branches are approximate
- 0x34f14 (edge setup for one texel row: matrix rows copied from two pointers, scale by 1/(count-1) when degenerate, 0x42358 64-bit products, per pixel 0x42190/0x4269c/0x420cc fixed to float, writes out[2n], vtable call at +0x28, rows copied by 0x5878): skeleton compiled, 667 vs 1512 insns; the original has two near duplicate halves (plain and clz-normalised) and ours only one, argument order guessed
- 0x35f30 (sampler setup for the second or first paint transform: descriptor fields (vtable from +0x2fc, kind, wrap 0x1d01 or the context's, colour byte, flag masks), identity test of the nine floats at +0x21c/+0x240, divide by the last element, scale by 1/size, exponent maximum for the shift 0x9d - e, nine 0x422f8 fixed conversions, 0x1d02/0x1d03 wrap shifts, kind 4/3/5, six words stored at +0x264/+0x284): hand-written skeleton, compiled, 623 vs 1326 insns; the original duplicates the conversion block per branch and clamps each term with the 0x7f000000 exponent tests, ours only has one pass
- 0x32de0 (path length table: per segment op as in 0x31e68, cumulative length cleaned through 0x42ee4 into table[1], (point count << 26 | first point) into table[2], points into table[4] as float pairs, segment lengths by 0x42738 of the squared distance or 0x31144 for curves, arcs through 0x2d9f4 setup and 0x2e01c cubic pieces, 0x32bf0 prepares the table first, flag at +0x60 on exit): hand-written skeleton, compiled, 1585 vs 2222 insns; callee argument lists after the third are guesses
- 0x28cbc (vgDrawPath: lock, handle check 0x1000, mode mask check 0x1001, surface at +0x354, 0x31570 path data, matrix from +0x2b4/+0x2bc cleaned through 0x42ee4, fill job (modes & 2) through 0x2d64c/0x2d7c0, paint 0x2fcc/0x2bc84, 0x37200/0x3728c/0x37728/0x3773c setup and 0x384b4 submit with the 0x3698c callback, then the stroke job (modes & 1, line width at +0x21c) the same way): hand-written skeleton, compiled, 825 vs 1142 insns; the job record layout and the cleaned matrix temporaries are approximate, the original builds the job and the nine-float matrices in frame temporaries
