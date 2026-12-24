# libhybrid

Hybrid Graphics' Java binding library (`lsd/libhybrid.so`): the `fi.hybrid.a2dg` and `fi.hybrid.hwg` natives and
the 2D/OpenGL ES engine behind them. `make libhybrid hnav` is byte identical; the JNI wrappers are C, the rest is asm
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
  pthread-specific data (`hgsfree.c`, `hgsconnect.c`, `hgsentry.c`, `hgscmd.c`, `hgsfd.c`, `hgssend.c`) and the
  resource reader over its own device (`hgsdev.c`). It is GCC 3.4.4, the version in `.comment`, not the QNX 3.3 of
  the engine: those objects carry `cflags <object> -gcc=3.4 -Os -fdelayed-branch -fno-rerun-cse-after-loop` in the link
  description (3.3 loads a command constant ahead of the call address; with the second cse pass the reversed copy loop of
  `hgsCmd05` loses its `add #0`). `-O2` gives 32-byte function alignment, `-Os` the original's 4.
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
  (`vgformat.c`, `0x2a150`-`0x2a6ec`, ending in zero fill) use `vgi.h`: the context and the API lock
  (`vgilock.c`), the error setter and the handle checks. Pixel formats are bitfield descriptors in an asm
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
  `0x2d2f0`-`0x2d610` and the matrix code from `0x2d64c`. `vgmatrixapply.c` (`0x2d958`, matrix times vector) is three
  `vgiDot3(a, b, c, x, y, z)` value helpers over a field-wise copy of the vector.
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
- `vgnormalize.c` (`0x2e9b0`-`0x2eaf0`) is `vgiNormalize` (unit vector as an 8-byte struct over the table at
  `0x496d8`) and `vgiInvLength` (the length's reciprocal of a by-value `{x, y, e}`, table `0x497f8`). The result
  pair is built in a block-scope struct copied out; the first product is pinned to `r2` and the negated shift to
  `r3`, declared between the two products as the original schedules it; `vgiInvLength` keeps `r` pinned to `r7`.
- `vgmappoint.c` (`0x3cc84`-`0x3ccf0`) is `vgiMapPoint`: the bounds test is two `vgiInRange` inlines, the shift
  difference is computed in a block with its own pointers and the first load pinned to `r2`, and the shift right
  is assigned inside the first store (`>> (k = ...)`). `vgfont.c` starts at `vgiFontCreate` (`0x431d4`), whose
  `negc` test of the stored object is an inline `p != 0`.
- `vgrecip.c` (`0x2d1f8`-`0x2d2f0`) is the fixed-point reciprocal over the table at `0x49678`: the struct result is
  built in one local and copied to another, the early `return o;` of the zero branch keeps its own copy of the
  result (cross-jumping merges only the tail), and the first table load goes into the result variable
  (`r = k[0]; r = (r * m + k[1]) >> 14;`).
- `hgeglplat.c` (`0x24d80`-`0x253fc`) is the EGL layer's platform glue: the allocator wrappers over libc, the
  mutex and thread stubs, the pixmap and window checks, `hgeglConfigPatch`, `vgiSetError` and the
  parameter accessors (`vgiParamGeti` and friends). A float read passed to the engine's integer helpers goes
  through an inline `vgiBits(float)`; written as a union at the call the load is folded into an integer load.
  A store whose address is computed ahead of the call on its right side is `(int *)((i << 2) + (int)a)`.
- `vgrampbase.c` (`0x35b18`-`0x35d70`) is the ramp texel base, `vgstateequal.c` (`0x37d00`-`0x37ef8`) the render
  state comparison, and `vgstatesetup.c` (`0x37200`-`0x375a4`) also sets the paint, its matrix and the colour.
  A value passed as the shift of two calls and computed again for the second (`neg; sub; add #22` twice) is one
  local assigned before each call (`k = 22 - s - e;`): GCC builds it in place, so CSE has nothing to reuse.
- `hgeglmatch.c` (`0x23714`-`0x2396c`) is `hgeglIsBoolean` and `hgeglConfigMatches`; the two together end the
  object 4-aligned. `hgeglbuffers.c` (`0x2396c`-`0x23e30`) is `hgeglSurfaceBuffers` (the colour, depth and mask
  buffers of a surface) and `hgeglSurfaceFormat`; a running value whose last use is a store in both arms is
  block-scope in each arm with the store written in both (cross-jumped), or it takes `r2` instead of `r1`. `hgacos.c` (`0x42bbc`-`0x42ea8`) is the soft-float arc cosine: calls whose result is negated
  for the next call are nested (`f(a, g(b) ^ 0x80000000)`, `xor` in place on `r0`), and which value lands in which
  `fr12`-`fr15` (integers parked in float registers) follows the reuse of the result variables.
- `vgtablecreate.c` (`0x37858`-`0x379c4`) and `vgtable.c` (`0x379c4`-`0x37b1c`) are the handle tables behind the
  render queue (256 buckets hashed by `(p >> 2) % 255`, nodes of `refs`, `obj`, `next`, the count at `0x400`). The
  queue functions called `Add` and `Remove` were each other's: the table's `Add` (`0x37a10`) allocates the node,
  `Remove` (`0x37a94`) takes the kind it releases with. `vgiTableDestroy` calls it through a `void` function pointer
  cast (`bsrf r0`); `vgiQueueRemove` uses its `int` result (`bsrf r1`).
- `fontface.c` (`0x6dd4`-`0x7124`) is the font manager over the T2K scaler (list of faces, lookup by name and style,
  `hgFontSetSize`, metrics rounded away from zero by an inline `hgRoundOut` on 16.16 values read through the
  scaler's `int` array at `face + 0x42c`). `hgFontGetMaxGlyph` (to `0x7124`) rounds through an `unsigned short` copy of the helper, with the row pointer and
  the second result pinned to `r1`/`r2` and the last rounding's `i` to `r3` (a second helper). `hgjheap.c` (`0x40bc8`-`0x40d9c`), `hgjheaprun.c` (`0x40d9c`-`0x40dc0`),
  `hgjheapinit.c`, `hgjheapfind.c` and `hgjheaprealloc.c` are the keyed cache's cell accessors, free-run list helpers, rehash,
  setup and lookup, and the allocator's realloc. Their copies (`mov r9,r4` of the bucket base, the per-node `mov r7,r6`, the key in `r11`)
  are parameters of inline helpers (`hgHeapLink(t, n)`, `hgHeapHash(key, n)`, `hgHeapKeyEqual`). The
  key mix is `(v << 5) | ((unsigned)v >> 27)` on an `int`: an `unsigned` `v` folds to `rotl` chains.
- The engine's float helpers: `hgunittobyte.c` (`0x4229c`), `hgfloat.c` (`0x42440`, float bits to int), `hgfloatsquare.c` (`0x42074`: the product `m * m` goes through a `union` of `long long` and two words so the high word is read once, `sts mach,r0`; `m`, the `0x80000000` constant and the result are pinned to `r2`, `r3`, `r0`), `hgtrig.c`
  (`0x42b24`, sin and cos over asm kernels), `hgfloatclean.c` (`0x42ea8`, denormal/NaN and infinity cleaners).
  `hgfloat.c` runs on to `0x42598` with the floor and ceiling conversions (`vgiFtoi`, `vgiFtoiCeil`) and
  `hgFloatScale`. `hgfloatsquare.c` continues with `hgFixedToBits` (`0x420cc`) and `hgtrig.c` starts at
  `hgIntToFloat` (`0x42a8c`); both normalise with the leading-zero ladder and shift with `m = a; if (sh < 0) m <<=
  -sh; else m = a >> sh;`. Parked in asm: Also parked: `hgFixedToBits`, `hgFontName`, `hgSetBits` (register
  allocation or `sts mach` reads differ), `vgiUnk371e8`. Parked in the fourth pass:
`0x281b8` (`vgMultMatrix`: same nine cleaned values as `vgLoadMatrix` but the local `float[9]` changes which of them
spill and which stay in `r10`, `r9`, `r8`). 

Parked in the fifth pass:

- `hgeglBindGL` (`0x23e30`, `hgeglbindgl.c`) was parked here and matches with two failure blocks: `if (draw != read)
  { if (!B(draw) || !B(read)) { destroy; return 0; } } else if (!B(draw)) { destroy; return 0; }`. Cross jumping
  merges them after reload, and the block that is gone still took its turn of the reload registers: the third
  `bsrf` has `r1` after an `r1`. `native` sits in `r13` through `register void *vg __asm__("r13") = native;`
  followed by local copies of `draw`, `read` and `on`, which gives the order of the parameter moves.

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


Ninth pass (breadth sweep, `vgpathreserve.c` `0x32bf0`):

- `vgiPathCacheReserve` (`0x32bf0`): the segment loop tests `d->numSegs` in its condition (the count is also read once into a local for the later tests); the coordinate count is a `switch (seg & 30)` with cases 0-8 adding 1, 10-16 adding 3, default 16. An error exit calls `vgiPathCacheDestroy`. `VGIPathCache.unk00` is the source path pointer.
- A matched callee has no `FUN_` label any more: declare it by its C name (`vgiTargetCheckStep`), not with an `__asm__` label, or the link reports it is not in a unit.
- An object is one contiguous range: a matched function cannot sit behind an unmatched one inside the same file's range (`vguRect` needs its own file, not `vgu.c`).
- Little-endian SH4 passes the first float argument in `fr5`, the second in `fr4`, the third in `fr7`, the fourth in `fr6`.

Parked in the ninth pass (tried, one main difference each):

- 0x2d7c0 (3x3 matrix inverse, cofactor determinant, returns 0 for det == 0): the source is copied to a 36-byte local before the stores.
  With `vgiDet2(a, d, b, c)` as `float t = b * c; return a * d - t;` the operations are those of the original, and `det = 1.0f / det`
  (no second variable) gives its division. Left (101 of 204 halfwords): the original reads elements 1 and 2 of the copy back through
  `r2` and `r3`, each twice. One `float x` that carries both into the copy and is reassigned gives the address registers, the
  re-reads and the prologue, but each is read once and `x` stays out of `fr1`. Plain, helper, cast and row-pointer copies, two
  temporaries and temporaries on every subset of the later reads did not give the second read. What the listing shows: the two values go through `fr1` into the copy and die there, the seven others stay in registers. Element 2 is loaded at its first use, reused across the stores to `out` + 4, + 16 and + 28 and loaded again after the store to `out` + 8; element 1 is loaded, loaded again after the store to `out` + 4 and then reused across + 28, + 8 and + 20. So for these two cse drops the value exactly at the store with the same offset: an alias decision by field (two `->` accesses to the same member may overlap, to different members not), which an array member with constant indices does not give in GCC 3.3. A matrix of nine named members, or these two read through something whose base cse cannot place in the frame, is the next thing to try; that also fits `0x2d64c`. The plain copy (`t.m[0][1] = m->m[0][1]`, reads of `t` everywhere) keeps all nine in registers and saves `fr13` and `fr14`, which the original does not touch: its two values are not pseudos that lost a register. For `0x2d64c` the way a load can vanish after reload: reload_cse turns `fr1 = [r2]` into `fr1 = fr10` when cselib still knows the slot, the register copy pass (`.rnreg` runs at `-O`) forwards `fr10` into the store and drops the copy. cselib keeps the slot across the store to the other element only when both are plain member accesses of the local (same declaration, different offsets); through `*p` and `*q` every store kills it, which is why the pointer forms keep their loads. Open is what stops cse1 from forwarding exactly these two reads.
- 0x2d64c (3x3 matrix product into a local, then copied to `out`): the original keeps the stores of elements 1 and 2 of the local
  (`r2`, `r3`), all other stores to it are dead. Storing those two through pointers that are set twice (`p++`, `q += 2`) and filling
  `out` from the scalars leaves 6 of 186 halfwords: both addresses land in `r1`. Such a pointer with one use is moved down to that
  use. Reading them back through `p` and `q` into `out`, with only these two stored in the local, gives `r2` and `r3` too, but
  the values then come from memory through `fr1` (188 halfwords for 186) where the original uses `fr10` and
  `fr0`; making the variables locals of the function, reading by field and every mix of the two did not forward both. Field, row, cast and stepped-pointer copies were tried. What the listing says about the registers: the two address pseudos take `r2` and `r3` because their lives overlap each other and the `r1` address of `out + 4`, so both are still used at or after the store to `out->m[0][1]`, and that use leaves no instruction. A read-back there (`out->m[0][1] = *p`) has the registers but its load stays: reload_cse only turns it into a register copy, and no pass after reload at `-O` joins a load and a store. The seven other stores to the local go because flow drops frame stores of the last block whose address is `fp + const` or a pseudo set once to that; a pointer set twice is what keeps the two. With only those two stores and `out->m[0][1] = *p`, `out->m[0][2] = *q` everything but the two loads is the original's (`fmov @r2,fr1; fmov fr1,@r1`, 20 halfwords shifted): the loaded pseudo prefers memory and its load is a reload. Loading back into the variable that was stored (`m01 = *p`) puts the load in the same register (`fmov @r2,fr14` after `fmov fr14,@r2`) and it stays, also with no store between: an SH4 float move is a `parallel` with a `use` of `fpscr`, which reload_cse does not delete as a no-op. So the original has no load there after reload; a spilled copy whose home is the element (`y = m01; *p = y; out->m[0][1] = y;`, the copy stored at its set and inherited at its use) would fit, but cse folds such a copy. Both this function and the inverse `0x2d7c0` treat elements 1 and 2 of the local like pseudos that got no hard register and live in the element (stored where they are set, re-read at each use in the inverse), which is what `update_equiv_regs` makes of a value set once and then stored to a frame slot; aggregate initialisers (`VGIMatrix t = {{...}}`, `float t[9] = {...}`, a compound literal) lose all nine stores.

Tenth pass: matched vgiTexelRow, vgiPointBisect and hgPatchField. Parked (tried, one main difference each):


- `fontrun.c` (`0x46b1c`-`0x46bbc`) wraps the font bytecode interpreter `0x46420` with its two work areas carved from
  one buffer; the interpreter returns `long long` (the `bsrf` address takes `r2`).
- Lessons: add a new object before `@libimg` in the link file (address order); switch callers from the `__asm__("FUN_...")` label to the C name (hidden visibility when `@GOTOFF` is used); a jump-table switch needs five case labels; a clamp `~(pos >> 31) ^ 0xc0000000` matches where a ternary does not; a volatile union stack pair reproduces a 64-bit fetch kept in memory; sub-block pointers as `(char *)p + off` recomputed per use.

Eleventh pass (sweep; each entry one draft plus at most two shape changes, no match):


Twelfth pass: matched vguAppend (`0x3df40`). Retried and parked (draft compiled; the original keeps pair locals and out structs in the frame, ours promotes them) or untried before, now drafted (compiled, not matching):

- Lessons: a `switch` on an `unsigned` index with cases 0, 1, 2 gives `cmp/eq #1; bt; cmp/hs #1; bf; cmp/eq #2` (a signed index gives `cmp/gt #1; tst`), with the case-0 body first when it is written first; one `int i` per case block gives the per-case loop registers. Variable shifts in soft-float code are plain `x >> n` and `x << n` (`neg; shld` / `shld`), not a signed-count helper (that gives a compare ladder). A pointer used by a loop only through a copy (`const float *c = coords;`) keeps the parameter itself in `fr12`. Struct results (`V3 f(x, y)`) arrive through `r2`. Ghidra addresses are file address plus `0x10000`, also in its callee names; its output for float code is unreadable (read the asm), integer code translates one to one.
- 0x3e73c (coverage mask of one edge in a cell: bits of the inside samples through a 16-way fall-through switch, byte-wise adds from the table at 0x49b40, optional second mask from sixteen sample offsets): every instruction in place, 85 of 500 halfwords differ in registers only. The original gives the mask r6, the bits r5 and the slope copy of the switch r10; ours gives the slope copy r6. The mask needs a higher priority than the slope copy: a helper-local mask separate from the caller's one has it (dead `mask = 0` before the call keeps the copy), but then prefers r0 through the caller's variable and is evicted to r13; writing the caller's mask through a pointer gives r6 but keeps it in the frame. Measured since (priority = `floor_log2(refs) * freq / live length` from the `.lreg` dump, which reproduces the order printed in `.greg`): the slope copy of the switch has 16 references, frequency 2994 and length 100, priority 119.8, and takes r6 ahead of the mask (107.9) and the bits (89.8); the bits then take r0, lose it to the `mova` reload of the switch and are given r13. The original's registers follow when the copy alone drops to between 37 (the cell x, r11) and 65 (the copy of `y0`, r9): then the mask has r6, the bits get r5 back after losing r0, and cover, `y0` copy, slope copy, x and edge take r8, r9, r10, r11 and r13. A live length near 200 does that; frequencies do not (`__builtin_expect` on the clip test also moves `xb` behind `y1`, 488). One variable for the slope copy and the `~0x7f7f7f7f` of the byte adds (both r10 in the original) fixes mask, bits, x and edge (266 left) but scores 85 and lands on r8. No effect: a `const` slope parameter, early return or `goto` forms of the helper, a dead sixteenth subtraction, `case 1:` for `default:`. Also ruled out: `VGIEdge` struct or bitfields, 16-bit (`unsigned short`) `mask`/`bits`/`y0`/`n`, signed `bits`/`mask`, unsigned `slope`, explicit local copies without an inline helper (same 500 halfwords, slope copy still in r6), sample loop in an inline helper, `if (n > 1)` around the switch, and `if (xb <= 0x3fffu) bits |= 1u;` in `default:`/`case 1:`; `addBytes` needs `unsigned m = 0x7f7f7f7fu; unsigned hi = (a ^ b) & ~m; return ((a & m) + (b & m)) ^ hi;` for the exact temp registers (`r1..r3`) and 85-halfword diff. Checked `.lreg`: `update_equiv_regs` doubles `REG_LIVE_LENGTH` for constant-initialised pseudos (giving `bits` 222 and `~0x7f7f7f7f` 362) but cannot double `slope_copy = slope`. Copying `e` after `cellY` (or wrapping the tail in a second inline helper) gives the copy `preferences: 6`, making `slope_copy` skip r6 for r0 (`mask` takes r6, `bits` takes r5) and get evicted by `mova` at reload, but `~0x7f7f7f7f` (priority 99.4 with doubled length) still trails `x` (126.9) and `e` (121.6), so `x` claims r10 before reload and `slope_copy` lands on r9/r11 instead of r10.
- 0x3eb24 (coverage of one raster row: collect the pending edges into the list, per edge the span in 1/16 units with the 0x49b40 byte-wise adds or the winding sum, shrink the active x range, store minx/maxx): `out/drafts/vgrastercoverage-best.c`, 200 of 426 halfwords, registers only (`-alt.c`: 28, with the other bottom helper). What gave the original's shapes: the block start right after the parameter moves is a constant set under a test (`unsigned m; if (count != 0) m = 0x7f7f7f7f;` before the locals are loaded; the pseudo gets no register, reload deletes its set and the branch goes in flow2, but the label was there for reload inheritance); the edge sign is an inline helper with two returns (`if ((int)e->span < 0) return -1; return 1;`), which gives the store flag in `r0` and `mov #1; or`; the bottom sub-row is a two-return helper too, and which return stands first picks the arm ce2 hoists (`if (y <= top + 15) return y & 15; return 16;` gives the original's reload registers for `top`); the top sub-row is computed in place (`a = y0; a &= -(y0 >= top); a &= 15;`). Left: in the collect loop `edges` and the row index have r4 and r7 swapped (`edges` is tied to `r` and allocated after the index; the original has it ahead and untied), and in the span part the direction flag takes r7 and the bottom sub-row goes to the frame where the original has them the other way round: their priorities are 82.5 and 79.8, so the flag needs a live length of 44 insns for 42 or the sub-row less than 26. Ruled out: the test on `r`, `cover`, `r->edges` (same code), on `j` or `y` (worse), declaration orders, while/for/index forms of the collect loop, six forms of the top sub-row.

Thirteenth pass (last sweep; each entry one compiled draft plus at most two shape changes, no match):

- 0x346e0 (span setup for clamped and repeated texels, sibling of `vgspansetup.c`): `out/drafts/vgrepeatsetup-best.c`, 562 halfwords for 564, every instruction in place but one, registers differ in four spots (89 differing lines). Found: the shift helper takes the count first (`vgiWideShift(int k, unsigned low, int high)`: the copy of `k` stands before the copy of `low`) and ends `r |= low; return r;`. The second gives the helper's `r` two more references before combine, and that puts `r` ahead of `low` in local-alloc (`r3`/`r7` in shifts two to four), `nx` in `r4` and the second `abs` pair in `r7:r8` (`REG_FREQ` is summed over both life passes, see `C-BYTE-MATCH.md`). The first branch computes into two temporaries and copies them (`u += c; v += f; x0 = u; y0 = v;`, which puts `v` in `r1`). Left: in the first shift (`x0`, the result is spilled) the original has `r`, `low`, `m` in `r2`, `r3`, `r7` and ours `r7`, `r2`, `r3`: `r` needs a priority above `low` there too (11 or 12 references before combine for the 8 it has, or the `or` and the copy to `x0` not combined); `dx` is `r8` (ours shares `r4` with the dead `nx`), from which `ny` `r9` (ours `r8`), `y0` `r6` (ours `r9`, so the first branch adds in place and is one `mov` short) and `dy` `r0` (ours `r1`) follow. `dx` is allocated ahead of `nx` and `ny` and does not conflict with `nx`, so in the original some lower allocno that conflicts with `dx` but not with `nx` prefers `r4`, or `r4` is in `dx`'s conflicts; not found which. `dy` prefers `r1` and `r3` (it inherits `r1` from `d` through the sign extension pair in `r1:r2`), so `r0` needs a preference of its own. Ruled out: macro for helper, `long long`, union or pointer parameter, `a << 1` and `a + a` for `dx`, a dot helper for the first branch, a local for the operand table, declaration orders, nine forms of the helper's tail (same code), `volatile x0` (ties `r` to the `not`).
- 0x2f650 (colour ramp table build: 0x24d8c allocation of 0xff8 bytes with the stop offsets and 14-bit colours at +0xf70/+0xe60, stops clamped and kept monotonic, default transparent to opaque pair when empty, 256 entries by 0x2a300 lerps, box-filtered levels, premultiply loop down from entry 0x1fe): draft 731 vs 820; the middle (segment search, level loop) approximated
- 0x39790 (path stroke driver: lock the object, 0x38b7c setup, per segment byte (op = byte & 0x1e, bit 0 relative, count table by op) fetch coordinates through 0x314cc, resolve the end point (close to start, hline, vline), smooth reflections for ops 0xe/0x10, then per op 0x39f1c with 2/3/4 points and 0x3a598, 0x3a980, 0x3ac50 or the arc `vgiStrokeArc`, pending sub-path ends with 0x3a2a8/0x3a3bc): draft 577 vs 966; the segment geometry is approximated (floats, relative cases and the arc operand shuffling), the original zero-initialises about 18 pair locals

Fourteenth pass (the twelve entries without a draft; drafts in out/wip/hyb14/d):

- 0x46420 (font bytecode interpreter: opcode byte loop, operand count from the nibble table at 0x4a7c8, a 57-way switch for branches, locals and storage, call and return with 12-byte frames, copies through 0x5878, callees 0x46118..0x46304): Ghidra transliteration compiled, 897 vs 894 insns; the original zeroes the pair locals first and keeps the frame at 0x234 with array bases off r14, ours stores the arguments first; not tuned
- 0x3698c (paint/draw state setup: early exits for kinds 0x2002/0x2004, tile kind through 0x3773c/0x2f580, ramp setup through 0x35d70, then the texture mode switch): Ghidra transliteration compiled, 1097 vs 1070 insns; frame 40 vs 28 and the register copy of the context parameter moves; not tuned
- 0x25aec (vgGetParameter-style getter on the context: one case per parameter 0x1100..0x1121 with count < 2 or 5 checks, error 0x1001, array copy loops, float constants through 0x253b0): hand-fixed Ghidra draft compiled, 1161 vs 1170 insns, whole function covered; the jump table makes the diff unreadable, the float cases pass the constant as a float argument to 0x253b0
- 0x3ee78 (cell row coverage walk: a 16-byte mask of the replicated byte, 0x3eb24 builds the row, then a bit-scan over the 32-bit bitmap at +0x394 with clz ladders for the runs): Ghidra transliteration compiled, 1576 vs 1340 insns; Ghidra tracks the frame as a pointer (`puVar25 + -0x178`) so the locals are one pointer plus offsets, ours keeps the frame arithmetic; skeletal on the locals, complete on control flow
- 0x44b70 (per-pixel draw loop: colour fetch through 0x2c974, paint colours via 0x2a40c/0x2a500/0x2a6ec, two switches over the blend modes 0x2000..0x2008, store through 0x2ca00, 0x2caa4 at the end): Ghidra transliteration compiled, 2215 vs 2036 insns, integer only, not tuned
- 0x44100 (textured span fetch with the reciprocal table at 0x4a684, per-pixel clz normalise and 64-bit products, callees 0x532fc, 0x3a300 colour lerp, 0x5878 copy): Ghidra transliteration compiled, 1501 vs 1000 insns; the `ulonglong` products and CONCAT44 macros expand where the original keeps the pairs in two registers; skeletal
- 0x31e68 (path bounding boxes: init the box at +0x3c or +0x50 by the flag, per segment byte op = b & 0x1e and relative bit through the coordinate count table at 0x49918, coordinates from 0x314cc, move, close, line, h/v line, quad 0x316ec, cubic 0x31964, smooth forms with the reflected control point, arc 0x31cd4, six floats of pen/start/control in the frame): hand-written skeleton from the asm, compiled, 1169 vs 1368 insns; every op covered, the callee argument conventions (floats in fr4/fr5, out pointers, stack pointers) are guesses and the float temporaries are fewer than the original's frame pairs; Ghidra's float output (SZ-bit branches, dr pairs) was unusable
- 0x38b7c (stroke setup: output words 7..0x70 from the matrix exponents (0x1e - max exponent shifts, 0x2d1b4 scale constants), 0x345ac range test of the extended box, miter limit and cap/join constants through 0x42738/0x42bbc/0x42490, dash array of up to 16 entries scaled by 0x422f8 with the shift normalisation, dash phase by division and the 0x3971c/0x396bc walk): hand-written skeleton from the integer parts of Ghidra and the asm, compiled, 1021 vs 1440 insns; the float constants and the two dash branches are approximate
- 0x34f14 (edge setup for one texel row: matrix rows copied from two pointers, scale by 1/(count-1) when degenerate, `hgFloatToWide` 64-bit products, per pixel `hgWideToFloat`/0x4269c/0x420cc fixed to float, writes out[2n], vtable call at +0x28, rows copied by 0x5878): skeleton compiled, 667 vs 1512 insns; the original has two near duplicate halves (plain and clz-normalised) and ours only one, argument order guessed
- 0x35f30 (sampler setup for the second or first paint transform: descriptor fields (vtable from +0x2fc, kind, wrap 0x1d01 or the context's, colour byte, flag masks), identity test of the nine floats at +0x21c/+0x240, divide by the last element, scale by 1/size, exponent maximum for the shift 0x9d - e, nine 0x422f8 fixed conversions, 0x1d02/0x1d03 wrap shifts, kind 4/3/5, six words stored at +0x264/+0x284): hand-written skeleton, compiled, 623 vs 1326 insns; the original duplicates the conversion block per branch and clamps each term with the 0x7f000000 exponent tests, ours only has one pass
- 0x32de0 (path length table: per segment op as in 0x31e68, cumulative length cleaned through 0x42ee4 into table[1], (point count << 26 | first point) into table[2], points into table[4] as float pairs, segment lengths by 0x42738 of the squared distance or 0x31144 for curves, arcs through 0x2d9f4 setup and 0x2e01c cubic pieces, 0x32bf0 prepares the table first, flag at +0x60 on exit): hand-written skeleton, compiled, 1585 vs 2222 insns; callee argument lists after the third are guesses
- 0x28cbc (`vgDrawPath`): `out/drafts/vgdrawpath-best.c` has the whole function, 947 vs 918 insns; the diff is the
  first matrix. The original copies `matrices[0]` elements 0 to 5, sets 0, 0, 1 and cleans 0 to 8 in order, and there it
  rereads 1, 2, 4, 5, 7, 8 from the stack while 0, 3 and 6 come from registers (3 and 6 are never stored first); in the
  fill matrix 6 comes from the register too, in the stroke matrix 6, 7 and 8 are all reread. Copying six elements gives
  a reread of all nine, copying all nine a reread of none. Ruled out: row, struct and pointer helpers, column order.

Fifteenth pass (stroker, soft-float, VGU, keyed cache; drafts in out/drafts):
- Stroker (`VGIStroker`, context block at `0xfc`..`0x224`), one file per function: `vgstrokestart.c` (`0x3a2a8`), `vgstrokeend.c`,
  `vgstrokecap.c`, `vgstrokeline.c`, `vgstrokebegin.c`, `vgstrokecubic.c`, `vgstrokequad.c`, `vgstrokeround.c`, `vgstrokemove.c`
  (`0x3c8a0`), `vgstrokesegment.c` (`0x3ccf0`), `vgstrokejoin.c` (`0x3d550`), `vgchainadd.c`, `vgscalevec.c`. Fields: `0x1c` active,
  `0x24` cap, `0x28` join, `0x2c` tolerance, `0x8c` flip, `0x90` shift, `0x94` round, `0x98`/`0x9c` cos/sin, `0xa0` limit, `0xa4` steps,
  `0xa8` miter, `0x100`/`0x104`/`0x108` dash start, phase, flag, `0x160` first, `0x180` firstExp, `0x184`..`0x190` box, `0x18c`/`0x194`
  lo/size, `0x19c` exp, `0x1a0` mode, `0x1a4` fill, `0x1a8` turn, `0x1bc` flags, `0x1f0` last, `0x1f8` lastExp, `0x1fc` started, `0x200` dir,
  `0x208` startNormal, `0x210`/`0x218` startLeft/startRight, `0x220` count, `0x224` closed.
  The zeroed register pairs all over this code are inline
  pair helpers (`vgiPairAdd`, `vgiPairSub`, `vgiPairZero`) that fill a `VGIPair r` field by field.
- Soft-float: `hgfloatadd.c`, `hgfloatmul.c`, `hgfloatmuladd.c`, `hgfloatdiv.c`, `hgfloatsqrt.c`, `hgtrigreduce.c`, `hgtrigcore.c`,
  `hgfrac.c`, `hgfloor.c`, `hgfloattofixed.c`; texel fetch `vgtexelwrap.c` (`0x43af0`), `vgtexelmip.c` (`0x43c2c`).
- Float code on the FPU (`vglineadvance.c` `0x30ab4`, `vgquadroots.c` `0x3188c`, `vgmatrixapply.c` `0x2d958`, `vgpathbounds.c`
  `0x32918` and `0x329d8`, `vgpathfitsrange.c` `0x345ac`, `vguellipse.c`, `vgurect.c`, `vguroundrect.c`, `vgupolygon.c`): the source does its arithmetic through value helpers
  (`hgAdd(a, b)`, `hgMul`, `hgDiv`, `hgNeg`, `hgMax`, `vgiDot3`), compares through `int` helpers (`hgLessEqual`, `hgGreater`, `hgLess`,
  `vguNonPositive`: the `negc`/`tst` after `fcmp/gt`) and vectors through `VGIVec { float x, y; }` pointer helpers.
- Plain constructors and copies: `vgrasterbegin.c` (`0x40468`: job slot from the raster's `realloc`, the box reset an inline
  `vgiBoxSet(b, lo, hi)` whose constant parameters are loaded before the stores), `vgpaintcopy.c` (`0x2f37c`), `vgpathdatacreate.c` (`0x37ef8`, the 0x62c-byte block `vgiPathDataDestroy`
  frees: chain list, scratch, a four-segment path), `vgrenderstatecreate.c` (`0x37b1c`: key and clip structs copied, the nine matrix
  floats and the dash words appended, `0x39790` builds the chain).
- 0x2d64c (3x3 matrix product into a temporary, then nine stores): `out/drafts/matmul-best.c`, 64 of 180 halfwords with
  `vgiDot3(a0, b0, a1, b1, a2, b2)` per element and a field-wise copy. Left: the original stores the temporary's `[0][1]` and `[0][2]`
  to the frame just before the output stores (ours has no frame store left) and numbers the callee-saved float registers from `fr14`
  down where ours starts at `fr11`; `*out = t` is a block move and far off. Tested since: a matrix of nine named `float` members
  (and 3 named `float[3]` rows, `VGIVec3` rows, a union of `float[9]` and named fields, `vgiMatrixSet`+`vgiMatrixCopy`, pass-by-value,
  inline `(r,c)` accessors, and `-fstrict-aliasing` as a check) all compile identically to 180 halfwords (64 code halfwords differ,
  48-byte frame and reload spills at `r14+36,+40,+44` match): `cse1` still forwards all nine elements of `t` because `base_alias_check`
  separates `r14` from `out`, and `flow1` deletes all nine stores. Keeping the six insns for the two stores lengthens `c00`'s live span
  in `.lreg` from 70 to 74 (`6/74 < 4/47`), which fixes every FP register `fr0..fr15` across all 139 insns `2d64c..2d760` and leaves only
  the two `fmov @r2/@r3,fr1` loads (188 vs 186 halfwords).
- `vgpointmid.c` (`0x2d2f0`, bisector of two directions with a flip flag) is value helpers throughout: `vgiDot(ax, ay, bx, by)`,
  `hgAverage(p, q)` written `p = hgMul(p, 0.5f); p += hgMul(q, 0.5f);`, a setter `vgiSet(&t, x, y = ...)` whose second value is
  also kept in a local, the first output component kept in a local and the second read back, `hgNotEqual` for the zero test.

Never drafted: `0x46420`. Every other function in asm has a draft and an entry above.
