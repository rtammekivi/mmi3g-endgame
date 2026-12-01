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
  first unit with `.rodata` gets `.p2align 3`.
- Code is `$GCC_3_3_QNX` `-O -fno-delayed-branch -fno-merge-constants -fno-zero-initialized-in-bss -fPIC
  -ffunction-sections` (context's zero `hwgFontMode` is in `.data`): the engine
  objects keep their own copies of `"Null array"` and the like, so no string is merged across objects. `0x46bbc` to
  the end is a separately
  built non-PIC object (filled delay slots, text relocations), not yet looked at.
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
- `hgegl.c` (from `0x1e774`) is the library's own EGL (`hgegl.h`, internals in `hgegli.h`): every entry point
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
  `0x2d1f8`-`0x2d610` and the matrix code from `0x2d64c`. `0x2d958` (matrix times vector) gets within 45 of 78
  with every operand in a local: the original keeps `z` in `fr6` and `m[2]` in `fr4`, and computes `&out[1]` before
  loading the second row.

## Parked

- `A2DGPath_appendData` (96 of 350): parked at first sight for its switch table (`9`-`12` swapped in pairs).
  Its C keeps the strings in order.
- `hgTargetManagerChooseConfig` (6 of 112): the original reloads `n` from its slot after the `alloca` for the
  count argument (`r11`, shared with the loop index); ours reuses the register it computed the size from. A VLA
  (block or function scope) saves `sp`; `i = n` after the alloca gets this close.
- `hgTargetManagerRelease` (26 of 58), `hgTargetManagerBind` (174 of 202): the original stores the image flags
  twice (`&= ~0x80`, then `|= 8`), ours merges them into one store; plain fields, bitfields, a pointer to the
  field and an inline helper all merge. Bind also tests the lock bits with `negc` into `r9`/`r3` and hoists
  `t->buffer`, the size, the stamps and the clock out of the slot loop; locals for them made it longer.
- `GradientPaint_setStopList`, `Path_appendData`, `Path_getPointAndTangentOnPath` (7 of 70-74): the two-array
  wrappers. The original keeps `ctx` in `r8` and the handle in `r9`, ours the other way round. Declaring `ctx`
  first, an array of descriptors, temporaries, a pointer local, an inline init and block scope don't change it.
- `Composite_setGroupOpacityModeEnabled` (4 of 58): the inlined invalidate uses `r2`/`r3` where ours uses
  `r1`/`r2`. Writing the `|= 0x100` through a pointer, a temporary, a setter helper or a copied pointer doesn't
  move it.
- `hglTextureCreate` (2 of 172): the original loads `0` into `r1` for both the border and pixels arguments of
  `glTexImage2D`, ours keeps one `r2` for both. `GL_NONE`, a cast null pointer, an `int` format, a split
  `nextTexture++`, an `if (t != 0)` block and an inline size helper don't change it.
- `hglDrawMesh` (122 of 252): the original keeps the part index in `r11` and two spilled copies of `&r->texTarget`,
  one for the bind and `GL_LINEAR` calls, one for `GL_NEAREST`; the wrap calls recompute it. Ours spills the index.
  The bind inline, a nested filter inline, a select inline around bind and `GL_LINEAR`, and the bind written out
  with only `GL_NEAREST` inline get no closer.
- `hglMeshCreate` (465 of 586): a first pass. The zeroed buffers as initializers and the counters declared before
  them got the prologue close; the frame slots of `buf` and its views still differ.
- `hgfDisplayCreate` (2 of 172): the original copies `r5` before `r4`, as in `hgfTargetCreate` below. Its
  zeroing is `memset`.
- `hgfTargetCreate` (2 of 120), `hgfMakeCurrent` (3 of 100): the original copies the last parameter into its
  callee-saved register first (`mov r5,r10; mov r4,r9`, `mov r6,r9` ahead of `r4`, `r5`), ours in order. A
  `p = d->p` local, assigning the allocation as a statement, local order, `&`/`|` conditions, a local copy of the
  parameter and a K&R definition with the declarations reordered don't move it.
- `hgListScan` (202 of 250, most of it a shift): the original keeps a `0` in `r13` for both the allocator's stack
  argument and `n->next`, which pushes `suffix` into `fr13`. Ours loads `0` twice. A zero local in the loop or at
  function scope is propagated away.
- `A2DGGradientPaint_setStopList` (230 of 298): the original spills both array parameters and keeps `max`, `k`
  and the buffer in `r8`-`r10`; ours keeps the arrays in registers and spills the counters.
- `A2DGGraphics2D_clearRect` (107 of 140): the original loads the stacked `h` into `r13` and keeps `x` and `w` in
  `fr12`/`fr13`; ours reads `h` from its stack slot and needs one float register fewer.
- `HWGComposite_grow` (2 of 46): the original tests the result before loading the `0` for its `ok` flag, ours
  after. `ok` declared first, assigned after the call, `if`/`else`, `e ? 1 : 0` and early returns (which lose the
  hoisted field addresses) don't give it.
- `HWGContextImpl_createFont` (2 of 108): the original zeroes `end` through `r0`, ours through `r1`. Declaring it
  later or casting don't move it. Its park entry carries `hwgFontMode@GOT` and `_Stderr@GOT` by hand.
- `HWGFont_create` (1 of 360): the original copies the stacked `size` into a frame slot and keeps `name` in `r13`;
  as a parameter ours stores `f->size` from the incoming slot, and a local copy takes `r13` from `name` (copy at
  the top, after the locals, name copied too).
- `HWGPlatform_deinitDisplays` (3 of 56): the original keeps `p + i * 4` in `r8` built as `i * 4` plus `p`;
  `&p->displays[i]` recomputes it after the call, an `int *` or a shifted `HWGPlatform *` keeps it but adds in the
  other order, an inline slot helper loses it.
- `HWGTextElement_setStringFromString` (2 of 202): the original zeroes `end` through `r0`, ours through `r1`
  (like `HWGContextImpl_createFont`); `== 0` tests, assigning it after the declarations or from an inline don't move
  it. `HWGTextElement_updateDrawList` (`0x1b504`) is a large float function parked at first sight; its C is a
  stub keeping the warning string.
- Drawable, parked at first sight or after a try or two: `HWGDrawable_updateShadow` (`0x16f3c`),
  `updateFade` (`0x1758c`), `drawShadow` (`0x17918`), `blurShadow` (`0x17a44`), `validate` (`0x17bfc`) and `render`
  (`0x17dc4`) are large float functions, their C is a stub keeping the two kernel tables; `drawSelf` and `fadeStops`
  are drafts (structure differs). `getScale` (9 of 74): `d`, the array and the pointer sit in `r8`-`r10` in the
  other order; local order doesn't move them. `setOpacity` (32 of 46): the original copies `d` into `r3` for an
  inlined setter and loads both clamp bounds first; an inline setter, a clamp inline (`if` or `?:`), a pointer
  clamp and bound locals don't give it. `fadeAlpha` (33 of 54): the original computes `x - start` into a fresh
  register and keeps `fadeLength` in `r3`. `intersect` (55 of 65) and `setFadeOutRamp` (39 of 43): the original
  clamps with `mov #0; cmp/gt; movt; tst; movt; neg; and` (`x & -!(0 > x)` unfolded); every `max`, mask and
  ternary form tried folds to `cmp/pz` or a branch.
- `hgAppendCmds` (24 of 154): the original keeps the result in `r1` and enters the chunk loop through its test at
  the bottom, with `&c->cmdEnd` and `c + 124` hoisted; ours copies the test to the top and returns through `r0`.
  An inline capacity helper (with or without a local), the loop in an inline returning the result, and a `do`/`while`
  entered by `goto` (keeps the shape but loses the hoisting) don't give it.
- The OpenVG implementation (from `0x27480`) has no strings or structure of a published one (Khronos RI, AmanithVG):
  the only paths are Hybrid's own `libs/hgjava/src/c/core/*.c`, so it is Hybrid's in-house engine, decompiled by hand.
- `eglChooseConfig` (`0x1ecac`), `eglCreatePbufferSurface` (`0x1f194`), `eglCreateContext` (`0x1fd6c`),
  `eglMakeCurrent` (`0x207ec`) and `eglCreateImageSurfaceHG` (`0x21b50`): large attribute parsers and state
  switches, parked at first sight; their C is a stub.
- `hgeglSurfaceRemove` (`0x22bd8`, 154 of 186): the original keeps the `0` it stores into `image` in `r11` across
  the release call for `buffer`, and addresses the fields past 60 through a copy of `sf`; ours rematerialises
  both. A draft.
- `hgeglContextCreateNative` (`0x23170`, 88 of 122): the original reads the stacked `version` at each test and
  sets the result to `0` before the switch; ours loads `version` once ahead of it. `switch` and `if`/`else` both
  hoist it.
- `hgeglConfigMaxSize` (`0x232a8`, 6 of 58): the original keeps the result in `r9` and the `2048` bound in `r8`,
  ours the other way round; declaration order and the clamp's operand order don't swap them, one bound variable or
  a clamp inline fold the clamp away. `hgeglConfigGet` (`0x2331c`) decodes the config number into four table
  indices and was parked at first sight; its park entry carries `__movstr_i4_odd@GOT` by hand.
- `vgiColorPack` (`0x2a6ec`, 11 of 182): the original keeps `c` in `r9` and `f` in `r8`, ours the other way round;
  locals at function or block scope, a copied `c`, a luminance inline and a quantize macro don't swap them.
- `vgiStateRelease` (`0x2a8ac`, 65 of 104): the original copies the read surface into `r3` and decrements through a
  copy of the count, and recomputes the binding base per block; pointer locals, `--`/`-1` forms and a binding
  pointer don't give it.
- `vgiContextSetTarget` (`0x2b648`, 9 of 240): only the call-address registers of the `t == 0` branch differ
  (`r1`/`r0` swapped). A `fence` local there or at function scope and a shared scratch-free inline don't move them.
- `vgiConfigToFormat` (`0x2bf38`): bitfield packing with two inlined leading-zero counts, parked at first sight;
  its C is a stub.
- `vgiImageConfigDiffers` (`0x2c198`, 5 of 121): the original keeps the width in `r3` and the data pointer in `r2`,
  ours the other way round. Every declaration order of the locals, the data computed in one statement or inside
  the condition don't swap them.
- `vgiPixelFill` (`0x2caa4`, 65 of 92, a two-instruction shift): the 32- and 16-bit loops store through a copy of
  the pointer (`mov r4,r1`), ours through the pointer itself. A typed pointer local in the case or at function
  scope and indexed loops don't keep the copy.
- `vgiQueueAdd` (`0x2adf4`, 35 of 54): the original tests `kind` before copying it to `r0` and loads the table as
  `mov.l @(r0,r1)` with the queue in `r0`; the `switch` that matches its find and remove siblings, and `if`/`else`,
  don't.
