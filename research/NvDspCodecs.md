# NvDspCodecs.elf

The media DSP's program (`etc/NvDspCodecs.elf`, efs-system, 3G High only): nVidia's mixer and video tasks, TI's DSP/BIOS
and the Ittiam and TI codecs, for the TI DM642 (C64x, little endian). `src/NvDspCodecs/build.py` rebuilds it byte for byte.

## Build facts

- The file is an SH ELF wrapper around one section, `.nvidia.dspcode`: load records `{u32 address, u32 size, bytes}`
  back to back, no checksum. Each record is one output section of TI's linker. `layout/NvDspCodecs.sections` lists them in
  file order with their kind; `tools/dspelf.py` writes the wrapper.
- `tools/dspasm.py` writes one assembly file per section from the firmware file (`out/build-hnav-eu/NvDspCodecs/asm`),
  assembled and linked with GNU binutils for `tic6x-elf` (`$BINUTILS_TIC6X`). 470801 instruction words, 121 of them left as
  `.word` because gas has no way to write them or they are data between functions.
- Branch targets, `mvk`/`mvkh` pairs up to 64 words apart and aligned data words that hold an address inside a section become
  symbols. A pair further apart, an address split over registers and every address of uninitialized memory stay plain
  numbers, and a number that happens to look like an address becomes a symbol too: the bytes are right, but moving
  code or data needs each reference checked.
- `layout/NvDspCodecs.symbols` names addresses (`address name`); the generated assembly uses the names.

## C units

- `layout/NvDspCodecs.units`: `address size source [flags]`, one object per file, sorted by address. The object must be
  global and named like the file. `tools/dspunit.py` strips the directives from GCC's assembly and the section's assembly file
  includes it in place of the original bytes. Alignment is dropped too: the size in the list has to be the exact size.
- GCC is for data only. GCC 16.2 (`$GCC_TIC6X`) does not make TI's code at any option tried: `return 0;` is `bnop .S2 b3,4; mvk .L1 0,a4` in
  the firmware and `b .S2 b3 || mvk .D1 0,a4; nop 5` from GCC, and TI's packets padded with `|| nop 1` have no counterpart.

## C functions

- `layout/NvDspCodecs.functions`: `address size source section [flags]`, sorted by address, compiled by TI's CGT 5.1.0 with
  `-mv6400 -g --mem_model:data=far` (no `-o`: nVidia's code is not optimized, every variable lives on the stack). The two McASP
  drivers need `--mem_model:code=far` as well.
- A file whose functions all match is listed once, as `.text`. Until then its functions are listed one by one as `.text:_name`, which
  adds `-mo` (a section per function). Some functions match only in the whole file: the assembler pads a packet with `|| nop 1` depending on
  its position. The names of the functions inside a `.text` come from `layout/NvDspCodecs.symbols`. `.const` and `.switch` sections are listed the same way, and a `.far` one whose
  address is uninitialized memory only defines its symbol.
- `.text=_name` lists one function cut out of the whole-file compile, for a file with functions that do not match yet: its `|| nop 1`
  pads are those of the whole file, as long as everything before it has the right length. `dspmatch.py --whole` prints these lines.
- `.gap=_name` gives the original size of a function that does not match yet: `tools/ticompile.py` replaces its body in the compiler's assembly by
  a gap of that size, so everything after it keeps its place and pads and can be listed as `.text=`. The image takes the function itself
  from the firmware file. Its draft stays in the source, because the compiler uses what it knows of a callee's registers in the callers; without a
  draft an empty function will do. `dspmatch.py --whole` reads these lines, `--gap name=size` tries one.
- A gap keeps the first packet of its draft, because the pads of the function before it depend on it. That packet needs the original's length.
- A gap has the alignment of its draft: if the original starts on a 32-byte boundary after a padded function, the draft needs an
  aligned loop too, or everything behind it moves. Until it has one, list the padded function before it as a gap as well.
- `dspmatch.py` masks call targets and addresses: a wrong callee or variable shows only in the image build. A `.switch` table
  refers to offsets in its function, so it can be listed only with that function.
- `tools/dspcoff.py` turns the listed sections of the object into `.word` lines and relocations against the names in
  `layout/NvDspCodecs.symbols` or of other units. nVidia's functions are only 4-byte aligned, and a branch offset counts from its 32-byte
  fetch packet, so it moves the offsets to the function's real address, as a linker does.
- `python3 tools/dspmatch.py <source.c>` compiles a file, finds each function in the image, prints its layout line and the address of
  everything it uses, or the differences (`--at name=address` for a function that does not match yet or is there twice). It needs
  one build first, for the compiler and the firmware. `--whole` compares the file's `.text` as one section
  (`--at <file>_text=address` to see where it differs).
- A `near` variable is addressed from `b14`, which is 0x809d8a60 (`STATIC_BASE` in `tools/ticoff.py`).
- A file's initialized variables make its `.cinit` section, which can be listed as well and replaces the `cinit_*.c` tables.
- `assert` is the one of TI's `assert.h`. Its texts hold the original file name and line, so name the source like the original,
  begin it with `#line 1 "<name>"` and put the asserts on their lines. The strings of a file are one `.const` section in source order: with every
  assert of the file in place it can be listed and replaces the `*_strings.c` file, also while some functions do not match yet.
- The linker sorted the files by size, and a file's functions are together in source order.
- Source shapes: `if (c < n) n = c;` matches where `if (n > c) n = c;` and `?:` do not, the operand order of a comparison shows. A
  parameter reloaded from the stack right before a call is converted there, `unsigned` to `int` for example.
- A braced `if`/`else` body ends with a debug boundary (`nop 2` before the branch); an unbraced one has the branch in the delay slots.
  Statements from one macro have no boundary between them. `x = x ^ 1` matches where `x ^= 1` does not. Register fields are written
  `(x & ~mask) | ((value << shift) & mask)`.
- Signedness steers registers through the whole function, its callers included: when only a few registers are swapped, try `int` against
  `unsigned` on locals and parameters first.
  A conversion elsewhere in the function does it too: an address passed as a pointer where the called function takes `unsigned`.
- Nested `if` differs from `a && b`. `a = b = x` loads the value once, two statements load it twice. A stray `nop 1` after a store at the end of a
  block marks a loop boundary, for example `do { ... } while (0)` over several lines.
- These pairs differ too, try both: `0 == f()` and `f() == 0`; `x ? 1 : 0`, `x == 0 ? 0 : 1` and an `if`; `i++, n++` and `n++, i++`;
  a call with and without a prototype. A `const void *` parameter copied to a local pointer differs from a typed parameter.
- A loop test that is duplicated in our code and not in the image goes away when the counter or limit is a struct member.
- `x == 0 ? a : b` and `x ? b : a` branch differently, `offset + i * 16` and `i * 16 + offset` give different registers further down.
- `register` locals stay in registers even without `-o`. `memcpy` of 16 or 32 constant bytes becomes `ldndw`/`stndw` pairs. `_extu(x, a, b)`
  with variable counts packs them itself, a hand-written `_extur` does not match.
- `mvk .S`/`mvkh` loads a symbol's address, `mvk .L 0`/`mvkh` a plain constant.
- Consecutive `.cinit` records in address order show which functions share a file.
- `if (0)` and an empty extra `case` leave code. A `switch` of 5 or more cases is a binary search.
- An `if` with an empty body emits nothing but changes registers, also far away; in the original these were probably debug checks compiled out.
  When a few registers are left, search sets of them. The conditions in our sources are guesses.
- A statement without effect after another one (`continue;`, `(void)0;`) gives a real `nop 1`.
- One variable used for two values keeps the compiler from moving an expression into later branches.
- `{0}` on a local array leaves its data in `.const`; plain assignments or a `memcpy` from an extern table do not.
- Two small tables next to each other without 8-byte alignment were one struct.

### Optimized files

- Not all code is unoptimized. The sample rate converter is `-o2` without `-g` (`-o2 --symdebug:none` in the list: it cancels the build's
  `-g`), as are the SBC encoder (0x809a2c80), DTS (0x807a2820-0x807a43a0, 0x807a9260-0x807aaa80), the outer layer of WMV9 (0x807354c8-0x807376f4,
  with data=far) and the DTCP library (0x80737708-0x8074f680, one
  file with its functions in source order): functions tried in each match. `ac3dec_wrapper.c` and `NvMixer_AudioUtils.c` are `-o3`, which emits
  functions in descending name order with callees pulled in front, so the names have to sort that way; `most_frames.c` is `-o2`.
- `#pragma UNROLL(n)` and `MUST_ITERATE` steer loops, intrinsics stay visible. A size put in a local before an unrelated store, or a value
  loaded early and used late, shows in the registers.
- Fields of different types get separate zero constants. Levels copied into locals before a loop avoid extra loop versions.
- A local pointer to a nested struct (`WmvCoreIn *in = &wmv->in;`) changes base registers: fields addressed from one base are usually a
  nested struct or an array. A pointer declared inside the outer loop fixes nested copy loops.
- Use the types of TI's headers: a size as `unsigned` keeps the mask -8 in a register, with `int` it is folded. DMA channel handles are integers.
- In runs of `p += a * b` the order of the statements and of the factors changes the schedule; a short search over both finds it.
- `==` on `unsigned long` (40 bits) is `xor` and `cmpeq 0`, on `long` a plain `cmpeq`.
- The compiler knows which registers a callee in the same file uses: compile a caller with its real callees above it.
- `(int)p + 80` is `mvk`/`add`, `(char *)p + 80` is `addk`. The operand order of a product decides `mpylh` or `mpyhl`.
- DTS needs `-mt -mh` as well: without them even functions of plain assignments differ. It uses one variable per bitstream word, `_extu(word, l, r)`
  for fixed fields and `_extur` with a stepped shift for variable ones, and multiplies as
  `_sadd(_sadd(_mpyhslu(a, b), _mpyhslu(b, a)) >> 16, _mpyh(a, b)) << 1`. `restrict` helps its filter and output loops only.
- An `unsigned` count in the struct turns `cmpgtu limit, i` into `cmpltu i, limit`. A local `end` read before the loop makes it count down. The same
  function can compile differently behind other functions: compare it in its real file.
- WMA Pro (4.32) needs `-o2 -ml3 -mt`; `-o3` makes the same code but reorders the functions of a file. Unused parameters still reserve registers.
  Minimum is `a < b ? a : b`, not an `if`; `acc = acc << 8; acc |= *p++;` is two statements; sizes are `sizeof(type)`, not a literal.
- MPEG-4 needs `4.32 -o2 -ml3 -mi10` and its files compiled whole. It uses `static inline` helpers that take a struct pointer. A callee defined
  further down in the file counts too: `mpeg4_restore_vector_row` matches only with `mpeg4_copy_rows` after it.
- Software-pipelined loops that save `csr`, clear its lowest bit and restore it are what 4.32 makes without `-mi`; with any `-mi` it does not. So `csr` alone
  does not prove hand-written assembly: try the function without `-mi` first. A conditional restore inside the loop is a better sign.
- CAL and DivX need `4.32 -o2 -ml3`, `frame_pool.c` and `buf_alg.c` also `-mt`, two DivX DMA functions `-o1`. Pointers are read after the `if`/`else`
  that picks a channel, not in the declarations. The blocks of a `switch` come out in reverse source order. A `void *` local stops repeated loads.
- Registers follow the declaration order of the locals: with 4.32 try reordering them first when only registers differ.
- `unsigned magnitude = _abs(x)`, tested against zero, gives the extra copy into a predicate register. `next = a; next -= b; next += c;` keeps the order of a sum.
- Casting a handle to another struct type loses what `-mt` knows about aliases and causes reloads. Kernels need `_nassert`, `MUST_ITERATE` and `UNROLL(4)`.
- The compiler pads so that function entries and return points do not cross 32 bytes: the place in the file and the image's offset mod 32 matter. WMA: `4.32 -o2 -ml3 -mt`.
- Loops that load ahead need `-mh<n>` with a number (MP3 encoder: `4.32 -o2 -ml3 -mh64`, from `-mh24` on); plain `-mh` is far off. Its interface file needs `-ms2`.
- `#pragma UNROLL(2)` for a loop the image unrolled twice. The order in which sums are set to zero decides their registers. An `unsigned` table index stays a value
  of its own, an `int` one is folded into the address.
- Pipelined copy loops: `restrict` on parameters and locals, pointers set just before each loop, stepped with `*out = *in++; out += 2`. Index forms gave serial loops.
- Two loads of one field: read one through another pointer type, e.g. a `void *` local cast where it is used. `lddw` on an `int` array needs
  `_nassert(((int)p & 7) == 0)`; `_memd8` gives `ldndw`. `int *p = a[i]; p[0] = 0` gives one `stndw`, `a[i][0] = 0` two `stw`. A `double` member aligns the whole struct.
- With many constant offsets the index registers `a16`-`a31`, then `a0`-`a2`, are handed out in source order, and stores of one value come out in reverse
  source order: read the order off the image. Swapping two neighbouring stores can fix an `a10`/`a11` swap in the whole function.
- MPEG-2 needs `4.32 -o3 -ml3`: callees come first, then the other functions in reverse alphabetical order, so the names must fit the image. AC-3 needs
  `4.32 -o2 -ml3`, some files `-ms2`. A run of `nop 1` up to 32 bytes marks a new source file.
- An inlined add function schedules differently from `_sadd` written directly. The base address is the array element the source mentions first. A value
  cached in a local before a `while` keeps its counters in registers. Recheck a caller once its callee matches.
- H.264: Baseline `4.32 -o2 -ml3 -mt -mi10`, Main `4.32 -o2 -ml3 -mt`. Exp-Golomb reads use a local `position` and `data`, `position` read after the marking `if`.
  Fields reached by `mvk offset; add base` are two-element arrays accessed as `[0]`. Stores in a call's delay slots stand before the call. Conditions joined
  with `&` and `|` avoid conditional loads. An empty gap function is inlined into its callers: give it a body.
- AAC: 0x8093ee00 `4.32 -o2 -ml3 -mt`, 0x80984e00, 0x809b9d00 and the interface also `-ms2`. Unlike AC-3 its loops want indexes, `out[i * stride]` and
  `window[63 - i]`, and one result computed and stored before the next. The order of `_smpy`'s operands shows. A `short` stride gives shifts and 16-bit
  multiplies, an `int` one `mpyli`; an `ext` before a call means a wrong parameter type. `error = f(); return error;` differs from `return f();`.
- `aac_interface.c` needs `-ms3 -mo`: `-ms3` makes its `switch` linear. Repeating `config->field[i]` instead of a local pointer closed `aac_channel_mask`.
  `*p++ = count++` in a nested `if` gives reloads that a separate `count++` does not. Padding can also depend on the next function in the file.
- H.264's Baseline and Main decoders share source: score a draft against both images. A field that the image reads twice for one step is `+=` on the struct
  field, not a local. `dspmatch.py` checks only the first packet of a `.gap` function: its MATCH there means nothing.
- A function next to one with a 32-byte aligned loop gets `|| nop 1` pads: it matches only with that neighbour in the file.
- `z = _mpyli(..); sum = _lo(z); *y++ = _ext(_lo(z), 0, 16)` keeps a store that `sum >> 16` drops.
- `NULL == p` gives `cmpeq 0,p` and a branch, `p == NULL` a test of `p` itself. A named local for a call's result, and the block it is declared in,
  changes registers far from the statement. A store that runs on both paths stands before the `if`.
- The element type of a pointer picks its zero register: `int` shares the loop counter's, `unsigned` gets its own, `void *` makes the loop reload the list.
- An argument register loaded from memory and untouched at a call is one more argument. `a = load; b = a` loads into a scratch register and copies.
  `x = expr; flag = 1; return x;` keeps the last store from being copied into each predecessor.
- `x = -x; x = x < 31 ? x : 31;` as two statements makes a stack temporary, as one it compares with -31. `(short)_norm(x)` keeps the `ext`. A struct with one
  member puts a `short` in an 8-byte stack slot. An inline function passed to a macro that uses its argument twice is expanded twice.
- `*out++ = *node->picture` copies a struct differently from `memcpy`. Loop pads depend on the function's offset mod 32 in its file, so a file has to start
  where the image's file does.
- Exp-Golomb reads: the reader takes the `Bitstream *`, not the address of its position. Read into an `unsigned char` local, store `value + 4` in the field and
  check the field. Each count has its own local, declared in the order that gives the registers. `!(a == 66 || b == 1)` and `a != 66 && b != 1` differ in registers.
- `restrict` on the decoder parameter and reading `chroma_qp[qp]` twice instead of through a local closed `qp.c`.
- `max = 32; if (!flag) max = 16;` gives `mvk 32; [!b0] mvk 16`, `?:` other registers. A loop bound read through a struct field with a `signed char` counter is
  read again every time, one in a local gives a counted loop. Two bytes of one struct read into locals before both are stored share the load of its pointer.
- Loads through other pointers are scheduled before the stores to a struct that is passed by value, not before those to one passed as `&copy`.
- The pending map typed `int (*)[3]` (Main `int (*)[4]`) in the struct, not only in the function, closed `h264bp_delete_gap_frm_mmco`. Main's `PictureBuffer` has 84 bytes.
- The image is older than libavc 2015: where a libavc comment describes another form (packed weights in `form_pred_weight_matrix`, the index formula of the implicit weights),
  the image has that one. Motion vector indexes are 16-bit in the image, 32-bit in libavc.
- Take libavc's exact signedness first: an `unsigned` parameter with `(int)` casts and an `int` for a value read from an `int` field took `do_mmco_buffer` from 8 to 470
  exact words without another change. `if (i == n && gaps) .. else if (i == n)` branches differently from the nested form.
- A `void *` local cast at every use stops the compiler from building one shared base for two fields far from the pointer. A callee's `short` parameter gives an `int`
  counter one sign-extended copy that is reused; the callee's own code stays the same.
- A struct of two `short` gives `*+p(2)`, `array[1]` an `add 2,p` first. `x += y` loads `y` first, `x = y + x` loads `x`. A `const` array with an initializer inside a
  function is copied from `.const` with two `lddw`/`stdw` pairs.
- An `unsigned` field read into an `unsigned short` local gives `ldhu` with an address add for offsets above 62, an `unsigned short` field a hoisted index constant.
  Locals set after an early `return` choose the load registers by their order. `(mb_y != 0) * margin` gives `mpysu`.
- A compare with an unsigned constant, `x == 5u`, is not shared with a later `x == 5`. An `unsigned short` stride assigned to an `unsigned` variable gives `mpyhlu` and `mpyu`.
  A draft that is much too short lacks logic: read the image's branches before trying forms.
- `_nassert` on the pointers' alignment and `#pragma MUST_ITERATE(64,,64)` with a `short` counter make 4.32 unroll by 4 and use `lddw`, without an `UNROLL` pragma.
  A result set at the end of a long `else`, not before its branches, saves a register and merges the return paths. `old = n; n++; if (c) n = old + 2;` keeps the add of 2.
- `int n = pad * width;` in a local before the `if` keeps `(height - 1) * width - n` from being folded into `(height - 1 - pad) * width`.
  `(unsigned char)(x >> 4)` gives one `extu`, `unsigned char b = 1 - flag; if (b)` a `sub`, `extu` and branch.
- One file, several sections: a function can sit in another section than its file mates by `#pragma CODE_SECTION`. The caller then keeps values in `a16`-`a31` across calls to
  functions defined above it, which a separate file never does. High registers live across a call name the file the function belongs to. Confirmed on 0x809326c4 and 0x80935820.
- A function that does not start on a 32-byte boundary shares file and section with the one before it: the linker aligns every file's section. `drafts/dsp-neon-layout/files.md` (outside the tree)
  lists the probable original file of all 520 H.264 functions. One file each in both decoders: concealment (`conceal_frame.c`); output window with the deblocking reference;
  output rows with the picture deblocking. In Main also the direct prediction with 0x809cad00 and 0x809cde60-0x809ce35f, and `h264mp_inter_predict` with `copy_block_rows_mp.c`.
- Testing a function behind a `.gap` one whose draft has the wrong length: pass `--gap <function>=<real size>`, else it sits at a wrong position.
- Resetting a motion entry in the order `mv[0]`, `mv[1]`, `unknown_6`, `unknown_5`, `unknown_7`, `ref_idx` gives the image's stores. A second `if` for a choice that depends
  on both indexes of a block loop, not an `else` of the first, closed `h264bp_process_intra_mb`; so did `unsigned char`, not `unsigned short`, for its flags.
- `(&slice->default_list_size)[1]` differs from a second scalar field. libavc's picture copy `ih264d_insert_pic_in_ref_pic_listx` is a function of its own in the image,
  but the list functions assign the struct directly.
- `cmpltu` with a negated conditional move is `a < b ? a : b`, `if (a > b) a = b` gives `cmpgtu`. An unsigned zero-trip test on `unsigned short` bounds means an
  `unsigned` loop counter. A statement on both paths of the loop's last `if` stands before it: the image has a copy in the delay slots.
- `-o2` normalises operand order of `+` and `*`, index against pointer, named subexpressions and `>` against `>=`: vary statement order, types and `?:` instead.
- Positional scores mean nothing while the lengths differ: align the instructions with registers masked instead.
- An aggregate initializer without its last member loads that byte from `.const`. A conditional load written before an unconditional one keeps the compiler
  from merging the two.
- Tables of pointers: a plain `t[n] = X;` list in ascending order. Each `case` has its own locals, also its own loop counter. Stack objects are declared in
  address order. A caller-saved register that stays live across a call means that the callee is in the same file. An `int` flag can become 0 and -1, an
  `unsigned char` stays 0 and 1.
- Line numbers can change 4.32's code at `-o2`: a function that matches alone but not in its file may need `#line N` before it (`dpb.c`, where Baseline and Main
  need different ones) or fewer lines above it. Why is not known.
- The operand order of a comparison is kept. Stores in the delay slots of a zero-trip branch are unconditional in the source.
- `int` or `short` for a callee's parameter decides the caller's spills and stack size. Storing to a parameter instead of a new local can fix a register swap.
- `*out++ = a; *out++ = b;` with the inputs stepped per pair gives `stndw` and a shorter prolog. A negated step in a local, `p[neg_step * k]`, keeps the multiply in
  the loop. `_abs(x)` and `x < 0 ? -x : x` keep two `abs`. `status = 1; goto done;` gives the image's merged return blocks.
- A function that does not start on a 32-byte boundary needs its real position while searching: `-mo` alone puts it at 0 mod 32 and changes the `|| nop 1` pads. Append it to the
  file before it. Locals of a repeated decode sequence in a block inside the loop, as a macro would have them, restore the image's stack size and most of the order.
- `_norm()` returns `unsigned`: keeping its result in an `unsigned int` moves the pointer arithmetic after it to the other side. A pointer to a struct of two small fields gives cleaner
  addressing than a two-dimensional array.
- A `short` local passed as `(unsigned)x` to an `int` parameter closed `aac_state_move`. An inline helper that writes through a pointer to a field keeps the store and the reload that
  the compiler otherwise merges. Loading the source fields into locals before storing them keeps the return address load out of a `case`. Zeros for pointers and for integers get separate registers.
- `(Type *)(handle + 1)` keeps the origin of a pointer for `-mt`, `(Type *)((int)handle + 4)` loses it.
- AAC's original files: 0x8093f740-0x8094109f is one (`aac_window.c`, the Huffman decoder, `aac_read_scale_factor`); `aac_interface.c` spans 0x80987b80-0x809884bf and the `aac_alg_*` functions
  of `.text`; `aac_core_attach.c` and `aac_bit_buffer.c` are one; `aac_state_size` is the end of `aac_state.c`.
- `x * 16 + y * 16 * stride` with `unsigned stride`, `x` first, keeps the 32-bit multiply; `int stride` or `y` first is factored. One local per stride, not one reused.
- The sign of a struct field's type decides over an `extu`, and with it how many registers a callee uses and whether its caller in the same file matches: `short mv_indices` closed
  both `.text_mbaff` functions. A parameter as `unsigned short` keeps the compiler from sharing its register with an `int` argument.
- `== 5u` in the outer test and `== 5` in the inner one are not merged. Neighbouring array elements are stored with `stndw`, separate fields one by one.
- Spill slots are numbered in the order of their first store. Calls with seven or more arguments use `a10`, `b10`, `a12` and `b12`, so nothing that lives across them
  is there. A `void *` parameter read into typed locals keeps the pointer in two registers. A nested member, `mb->position.x`, is not hoisted over an `if` with a
  store in it, a direct one is.
- Score a `.gap` function with a pipelined loop in its file, its `.gap=` line taken out for the run: alignment pads hide the real score. `while (count-- > 0)` on
  the parameter with `*out++` differs from an indexed `for`. Locals of an inner block get other registers than those of the function.
- Flags behind a pointer to their own struct are loaded twice before the first store. One counter shared by an inner and a later loop, `int i, ch;`, fixes the
  order of saved registers. An expression written in both arms is computed twice, a local set before the `if` once. `(table - 11)[i]` folds the constant.
- A `short` local instead of an `int` cast at each use can turn a register tie. A scalar shared by two loops and an accumulator declared inside the second change the
  registers of both. `int step = windows << 7;` before the loop keeps the shift where the compiler would reuse another 256 for a multiply. `_extu(word, l, r)` with
  variable counts packs its field like the image, a hand-written `_extur` does not.
- A loop whose pointer and counter registers are swapped wants its own counter, declared first. Interface functions use one local cast to the extended type, not a
  cast at each use. A field read through a second form of the expression is loaded again. `x * 512 + x * 256U` keeps two shifts, all signed becomes one multiply.
  `if (x == 1) a = 1; else a = 0;` gives two conditional stores, `?:` a compare.
- One address may have several names in `layout/NvDspCodecs.symbols` (`address name alias...`): the linker's section start symbols share the address of a function.
- Three pointer fields and an array of three pointers give other base-pointer code: the array's address is kept in a saved
  register, single fields are addressed from the struct. It also changes the frame size (`h264mp_get_frame`).
- `x = a >= 5; if (b) x = -1;` compiles without a branch, a nested `?:` with one.
- A pointer declared in the block around a loop instead of inside it matched `h264mp_slice_p` and most of `h264mp_slice_b`.
- With `-mt` a store through a cast into an `unknown` byte array stops loads from moving above it; a typed field does not. Type
  the fields before judging the schedule.
- Neighbouring array elements are stored in pairs (`stndw`) from a shared base, separate fields one by one. `arr[i][k]` gives
  `*++p`, `p++` gives `*p++`.
- `restrict` on the decoder parameter changes spill slots and registers even in functions without pipelined loops (`h264mp_decode_recon_tfr_nmb`).
- An `unsigned` passed to an `int` parameter inside a loop is converted before the loop and kept in a stack slot of its own: a slot
  too many points to a prototype with the wrong sign.
- Declare every parameter the caller passes, also unused ones: a missing one frees its register at entry and changes the whole
  function. Check the number of arguments of callees at their call sites too.
- `*p = a; p += 4; *p = b;` through a `restrict` pointer gives `stw *++reg(4)`; two indexed stores do not (the MBAFF chroma counts).
- Declaration order and assignment order act separately: declare first, assign in statements, and search both. That took both edge row
  functions from 39 words to 0; with initialisers in the declarations nothing moved.
- The multiplies show what the compiler knows of a variable: `mpylhu` and `mpyu` for a stride known to be 16 bits, `mpylh` twice and `mpyu`
  for one that is not. One `unsigned stride` that holds `width + 2`, then the luma and then the chroma stride gives the image's mix in the
  concealment functions, and the second computation of the Cr offset.
- An expression the image computes twice may be a macro with a cast (`(width >> 4) + 2` in 0x809232b8).
- For a near miss, a search over generated sources that differ in structure (where an address is computed, which values are shared) found
  in seconds what thousands of order changes had not (0x808fe900). Compile it at its real position, with the next function behind it.
- A function without any loop keeps `p++` as separate adds; one loop anywhere in it folds them into offsets from the base.
- Copying a struct of 4-byte alignment calls `__strasg`, one of bytes only `_memcpy`.
- With `-mt` a store to an `unsigned char` array element makes the compiler load other fields again, a store to a single `unsigned char`
  field does not (`mb_dim[2]` in `h264mp_init_output_window`).
- `[!b0]` before `[b0]` in the overlay functions is a question of aliasing: a pointer parameter called with `&copy` and
  `OverlayRecord * restrict records` give the image's order. A struct passed by value is copied in the callee, which the image does not do.
- A register swap can mean that the original used an existing local again: in `h264mp_control` the variable of `mid_frame` later holds the
  NAL type, a new variable did not match.
- Compare up to the last instruction of a function: a final `mvk 0,a4` means `return 0`. `h264mp_process_intra_mb` as `void` had a register swap
  far away from it. After such a correction try again what was ruled out before it.
- Pass an expression (`chroma_blocks >> 4`) instead of updating the variable first; see how matched functions call the same helper.
- To find the cause of a swap, score only the bad region and try every single edit, also ones that change the meaning.
- The order of `case` blocks has no effect; `||` and `|` give different operand order; clamps are nested `?:`.
- `restrict` on `col_info` (and on `parse_mb_data`, `cur_mb_info` where they are written through) decided all four P and B macroblock parsers of Main.
- A callee in the same C file, also in another section, tells the compiler which registers survive: 0x8097f278 leaves out the copy of `decoder` to `a4`
  only with 0x809d2860 in its file, and too large to be inlined.
- `const int` for `unsigned` as an index swaps base and index in byte table loads (`*+base[idx]` for `*+idx[base]`).
- In the CAVLC parsers `position = bits->position` is loaded again only before the first `READ_LOCAL_SE()` of a block.
- Main's `h264mp_*_run` names are the run addresses of the overlay sections (`overlay_sections_mp.c`), not what the first function in them does:
  `intra` is `ih264d_decode_spatial_direct`, `inter` `ih264d_decode_temporal_direct`, `chroma` and `luma` `ih264d_mv_pred_ref_tfr_nby2_bmb` and `_pmb`.
- The functions that loop over a batch of macroblocks need `restrict` on all pointers stepped in the loop (`dec`, `mb_part_info`, `part`, `cur_mb_info`, `cur_deblk_mb`).
- DM642 forms that libavc-2015 does not have: `mc_wd = (part_wd << 2) + 5`, `(part_wd << 1) + 1` for chroma, `tmp_mv_x -= (mv_x < 0)`.
- An array element and a named field are not the same to the compiler: 0x808ec9a0 needed `state` as a struct with fields, `h264mp_alg_control` an array.
  Take the types from matched neighbours first.
- Loads grouped before the stores mean `restrict` on the source pointer; locals for the loads give the length but not the code.
- To use a random search, list which choices produce one wanted instruction and fix those: 0x808ec9a0 went from 39 words to 0 that way.
- The place of a declaration (function, block or `case`) decides registers as its order does. A narrow callee prototype changes the caller.
- A value computed before a call and used after it takes a saved register and can spill another variable: `group = groups - 2` before the `memset`
  gave `h264bp_parse_slice_groups` its length. An address kept through a function is a local pointer to the field, and its type picks the side.
- Neighbouring halfword stores merge into `pack2` unless the value goes through a temporary.
- Typed searches also find code with a wrong meaning: read the winner before building on it.
- A missing parameter in a callee's prototype changes the frame of the caller: `h264mp_deblock_edge_v` has a ninth one in `a12`. Compare which
  argument registers a callee reads at its entry, not only the call targets.
- A missing statement can look like a register swap: `next_display_order++` in the buffer manager's control function.
- `ptr - (stride << 2)` folds into `subaw`; a local `stride4 = stride << 2` used in both arms gives `shl` and `sub`.
- Constants moved out of a loop are kept apart by type: `0u`, `0`, `NULL` and `0.0F` each take a register, as do `0xffffffffu` and `-1`. That closed 0x8091d1d8.
- Independent stores in a row usually come out in reverse source order. Accesses share a base register only inside one basic block of the source.
- Hand-written, not to be drafted: `h264mp_filter_run` (`ih264d_fill_bs1_16x16mb_pslice`), 0x809ca740 (`_bslice`), `h264mp_direct_run` (`ih264d_mvpred_mbaff`),
  `h264mp_iq_run` (`ih264d_mvpred_nonmbaff`), `h264mp_cabac_residual` and `h264mp_cabac_luma_dc` with the loop at 0x8097d16c. The signs: `mvc csr` at entry and
  exit, `b14` used as a plain register, `mpy 0,r,r` for zero, no compiler stack frame.
- With only register ties left, permute independent early statements and declarations together: that closed `h264mp_cabac_run` and `h264mp_luma_run`,
  where declaration orders alone had failed. While the length differs, count the instructions that differ without registers and order, not the positions.
- Take `restrict` from the prototype a matched caller uses: on `dec` it took 0x809caf80 from 70 other instructions to 11. A local `restrict` copy of a plain parameter did nothing there, but took `sbcenc_analyze_4_subbands` from 16 words to 9.
- libavc's `i1_` fields are signed, its `const` declarations with initialisers belong at the head of the function: they place the spill slots.
- The strongest search so far: a template written by hand with alternatives for each phrase, combined by crossover (`dsp-opus-aac-sbc`). It closed
  `sbcenc_matrix_8_subbands` after 6,700 forms without gain. Assign every local in it, or winners read uninitialised values.
- A field the image loads twice with no store between is a `volatile` read: the state read through `(volatile AacObject *)object` into a local right before the call closed
  `aac_control`, a `volatile` instance pointer `aac_alg_free`. A store placed before a load through another pointer means that pointer has no `restrict`.
- Rank drafts by the instructions that differ without registers first; when few are left, permute the statement order. Retry ruled-out spellings when the base has improved:
  in `sbcenc_pack_frame` a mask's operand order in one loop changes registers in another.
- `if ((x = y) == 0) x = z` differs from two statements, and `return CONST` from a result variable. The order of field initialisation decides the store groups.
- Search several structural choices together: 0x808fa258 went from 109 differing words to 0 that way, where single changes had failed.
  Continue from the best source, not from random ones, and score a long function one window at a time.
- Compare the call targets with the image before a search: the masked score hides a wrong callee.
- An `int` field compared through an `unsigned` cast keeps the stored value apart from the local (`[b1] cmpltu` for a plain `and`).
- `half * 8 + half * 16` gives `extu` and `addah`, `half * 3 << 3` does not; `((w + 4) & 0x1ff) / 4` gives `extu 23,25`.
- Reading `*p++` into a local `unsigned char` first avoids reloads in filter loops with several taps.
- Identical code at the end of two branches is merged: write it in both. The picture field block in each branch took `h264mp_get_frame` from 220 to 61 words.
- A conversion in its own statement (`x = READ; x = (signed char)x;`) settled two distant register regions in 0x8098f5c0. So can a field read through another
  pointer type (`pool = *(void **)&decoder->buffers`); search statement and declaration orders again after such a find.
- `!(x < 5)` gives `cmpgt 5,x` and `xor`, `x >= 5` gives `cmplt 4,x`. A function pointer loaded into a local before a store keeps that load first.
- Move independent statements at random across the whole function, score only the bad region, then repair the rest: it closed `h264mp_decode_slice`, where a store order far away
  decided the registers. When one of a Main and Baseline pair matches, try the other at once.
- A swap of two callee-saved registers can come from a redundant copy: read the field once after the `if`, not in both arms (`h264mp_end_of_picture`).
- `int x[2]` and two `int` fields give other registers in the whole function. Compare the set of instructions with their stack slots: the right length can hide the wrong structure.
- Registers that one arm of a branch leaves unused show a wrong argument list: `aac_state_decode` has four parameters, not five (`aac_process`).
- Try the natural field order first, the same in both branches, before a search over orders: it closed `aac_alg_init`. `x != 1 && x != 0` and the reverse give other compare registers.
- A search over statement orders has to check that a variable is set before its use.
- Fix wrong or missing instructions first, then order, then registers: 0x80902de8 stayed near 200 differing words while its wrong instructions went from 243 to 0.
  Make each source decision a switch, search the combinations and look which switch brings an instruction of the image (`tokscan.py` in `dsp-opus-deblock`).
- `p += n` as a statement gives other registers and spill slots than the sum inside an argument. A value shifted back into its own register is one reused variable.
- Functions that follow each other with an open end pad belong in one file: `edge_v`, `edge_h` and `deblock_mb` in both decoders.
- A `void *` parameter cast into a typed local, as libavc does, stays in its own register for the first load, a typed parameter does not (`h264mp_init_decoder`).
- An `int` function that returns its last call's result restores its registers in another order than a `void` one (`h264mp_alloc_static_buffers`).
- `slot = 1 - slot` on a byte folds the cast into later shifts, a second variable keeps it. Two adjacent bytes read through a pointer to a small struct share one base.
- A search over types and orders helps after a structural fix, hardly before one. Cut statements out to see what triggers an instruction.
- A loop that runs once is removed but still changes stack slots, registers and whether two byte stores merge (`aac_state_decode`).
- `short` or `int` parameters of a callee change the caller's schedule; the callee's stack loads (`ldh` or `ldw`) show which is right.
- A register kept live across a call means the callee is defined earlier in the same file: `aac_work_buffers` belongs in `aac_state.c` ahead of `aac_state_start`.
- Check a better score against the image's loads before building on it: a volatile read or another expression can score better and be wrong.
- Try every merge of two local variables by script (`menum.py` in the drafts of `dsp-opus-levers`), under a minute per function: one byte for the SPS id and the bipred mode closed `h264mp_parse_pps`.
  A merge of two variables that live at the same time can score better and be wrong: `h264mp_copy_rows_strides` at 7 words, `h264mp_extend_side` at 179.
- An array member keeps a load inside a loop where a plain field is moved out.
- All variable merges were compiled for the H.264 near misses (parse_sps, do_mmco_buffer, 0x8097f278, 0x8097bee0, `h264bp_init`, get_implicit_weights, `h264mp_create_buffer_pool`, both extend_side,
  0x8099b368, 0x809068e0, both read_bits, alg_control, control, 0x8098d8a0, cabac_init_contexts, copy_rows_strides, deblock_fetch_row, slice_b), and `restrict` on all but `h264bp_read_bits`; neither closes them. slice_b and `h264mp_extend_side` had little other work.
- Count wrong instructions without registers and sides first: `h264mp_init_output_window` had 21, not 87.
- A field loaded before a call and used after it is a local in the source. Loads from a struct into locals come out in reverse source order, and the spill slots follow, so the order can be read off the image.
- Where a byte is read among the other struct fields decides whether its load is repeated in every branch before the join.
- Two drafts that differ only in order: cross them segment by segment, about a minute shows whether they combine. The order of prototypes had no effect in 0x808f87d0.
- `T *p = (T *)(int)argument;` stays a real copy, where a plain copy or a `void *` parameter often changes nothing, and decides which variable keeps a register: three of them took `aac_decode_block` from 12 words to 0
  (`sub.py` in the drafts of `dsp-opus-aac-6` tries every subset). `aac_noise_read` needed a `const void *` parameter, a typed local and a declaration in the inner block together, none helped alone.
- Reading a field again for one call argument instead of its local can swap two long-lived registers. A second load right after a store through another pointer means the source reads the field again.
- Check callee prototypes against the matched definitions: `h264bp_mb_run` has four parameters. A local whose address is passed needs exactly the parameter's type, a wrong one changes registers far away.
- One zero register stored to fields of different sizes, last field first, is `a = b = c = 0`: it gave 0x808ebf00 its exact length.
- Conditions joined with `|` are separate flag statements and their order counts, as does the order of `&&` terms evaluated without branches.
- Try the setup block and the loop tail together: in `h264bp_decode_p_mbs` single changes were worse, the right pair went from 18 words to 1.
- A copy through `(int)` of a `restrict` parameter behaves partly as `restrict`, partly as a plain pointer: it closed `h264mp_parse_pmb_cabac`. Run the copy subsets on older drafts too, not only the best one.
- With a wrong length or structure, rank drafts by wrong instructions, not by words. Scores hide relocations: compare call targets and constants with the image by hand, and check better forms for compiler warnings (unset variables).
- A register swap across a whole function can depend on how often one pointer is used. A field's address kept in a struct pointer set at the start gives two loads of the table.
- A search over statement orders needs a dependency check, or it moves a store past the struct copy that reads it (`mv.py` in the drafts of `dsp-opus-copies`).
- Score whole functions only: leaving out branches changes the registers. One wrong instruction in a branch disturbs the registers of all others, so finish the instructions region by region first.
- With several register ties wrong, keep the best form for each combination of correct regions and breed from all of them (`elite.py` in the drafts of `dsp-opus-aac-7`); climbing on the word count gets stuck.
- The same calculation twice in the image can be both arms of an `if`/`else`. `add old,2` after an increment means the source kept the earlier value in a variable of its own.
- Declaration order counts in functions with many locals: in `h264mp_form_mb_part_info` 150 random orders gave 149 codes. Start from libavc's own source with its declaration order and climb on that order alone
  (`dc.py` in the drafts of `dsp-opus-merge-2`): 538 wrong words went to a match in two short runs, from a draft that scored worse than the best one. Small functions give only 2-9 codes.
- Try `restrict` on local pointers: `PredictionInfo *restrict pred` cut the wrong values there from 324 to 43. So does the place where a local is assigned: `cur_slice` after `pred`, not in its declaration.
- Fix the start of a function first, one register there changes all that follows. Spelling rarely matters: 1,024 forms of expressions gave 4 codes.
- An address computed with `mvk offset; add base` can be a field that is an array read as `[0]`: `buffers[1]`, `row_deblock_infos[2]`, `last_above_motion`. A sweep over the shapes of all used fields takes 2-20 seconds.
- `right = rest ? 4 - rest : 4; left = rest ? rest : 4;` gives a spilled `rest` and predicated copies, an `if`/`else` does not. Trust such an exact pattern over the score, which first got worse.
- `unsigned char` block sizes show as hoisted conversions and set the frame size. A counter loaded without conversion and cut to 16 bits at its use is an `int` with casts. A base pointer loaded again was changed by the source (`target += position`).
- Try 100 random declaration orders first: if all give the same code it does nothing there (parse_sps, do_mmco_buffer, 0x8097e9e0; cabac_init_contexts gives 6 codes).
- A value kept on the stack is loaded again at every use: repeated loads from the stack are the register allocation, not a source form.
- A field read or stored through an integer address, `*(signed char *)((int)p + 201)`, changes which constants stay in registers over a call: most of the gain in both `get_frame`. Constants are numbered over the whole
  function, so a store order in one branch changes registers in another. Reading through a local pointer with one spelling folds the offset into the base, mixed spellings keep the pointer.
- A byte stored once and read back from the stack: store it through a `volatile` access and read it plainly. It brought 400 words of 0x80935820 into line.
- Small levers: a `const` local pointer to a member, the place of an initialisation, `a - b - 1` against `a - (1 + b)`, parameter types of callees.
- An unexpected base element (the samples addressed from element 2) can mean that a stepped index had a second use, such as a store that a later one makes dead. Look for that before trying read orders.
- Indent drafts: `body()` in the search tools ends a function at the first `}` in column 0.
- Take the statement order from the reads and stores in the image, one statement per line: it closed `h264bp_read_pcm_mb` in 15 forms after 10,000 others. Line-based climbs cannot reorder statements that share a line.
- `addaw` and then a store at offset 0, next to indexed accesses, is a pointer variable that is stepped or reused. `(unsigned)x` in one use of an `unsigned short` index and `int` in another keeps the address from being shared.
- Before noting that a header change has no effect, check that the changed header is the one compiled.
- Read the interlisted assembly (`-n -os -on2`) before varying spellings: forms the optimizer folds into one tree give the same code. Cut a large function down while the tie still shows, it compiles five times faster.
- When a base address points into the middle of an array, try mentioning that element first. An `unsigned` inline helper can regroup a sum, so compare the instructions too.
- A byte kept on the stack is stored and read with different types. If a slot and its index share a register, the source overwrites the variable: both were the slot block of 0x80935820.
- A callee in the same file affects its caller only through the registers it overwrites: any draft with that exact set will do while searching the caller.
- An array or separate fields in a struct on the stack decides where stores land, 100 instructions in 0x808f1a00. Spill slots are permuted within a block, compare what writes each (`slot2.py` in the drafts of `dsp-opus-deblock-3`).
- Search callee parameter types together with the types of the locals; apart they showed almost nothing in `h264mp_inter_predict`. Repeat searches ruled out before a structural fix.
- One inline helper per branch of a large decoder: flattened into one function `aac_huffman_decode` went from 148 wrong words to 863. Give the result of `_norm` its own variable.
- The scope of a value variable (function, loop, inner block) can fix other branches. If registers of a later part are allocated too early, write it inside the loop and reuse the variables there (the escape code, 300 to 181).
- An inline bit reader that takes the buffer gives other registers than one that takes pointer and position.
- Halfwords at offsets divisible by 4 beyond the short range get a separate add even as scalars, so that alone does not mean an array. Neighbouring arrays share a base, scalars do not.
- An extra stack slot in a loop can be a callee parameter of the wrong sign or one variable for two values. A slot shifted by 4 inflates the count of wrong instructions.
- Stores of equal constants come out in reverse order. The register side of a group of loads shows the source order better than the order of the loads. An `int` in `(short)x * (short)y` keeps the raw value, a `short` adds an `ext`.
- Where a flag is stored decides the shape of a function's end: try its place before the order around it.
- `aac_huffman_decode` matched with one quad and one pair helper that take a sign flag, as in libxaac, and `entry` declared after the variables of the lookup: prefer libxaac's split into helpers to one per branch.
- The same index computed twice: copy the table entry into an `int` and an `unsigned` variable and compute it from each (`aac_read_scale_factor`).
- Check the number of arguments against the registers the callee reads, hand-written ones too: a parameter it never reads keeps a value alive over the caller and turns its registers. Without the eighth argument of `h264bp_mc_average_intermediate` `h264bp_inter_predict` matched, after 1,250 forms with it.
- `unsigned short` for a local that holds an `unsigned char` field lets its loads move into the branch delay slots: one line took `h264bp_inter_predict` from 345 wrong words to 66. `p += x` adds `x, p`, `p + x` adds `p, x`.
- Two loads of the same stack slot in a row mean they got different registers; with the same register the second waits for the first use.
- No hyphen in the `-ft` and `-fr` scratch paths of CGT 4.32, it takes it for an option.
- `width - blocks_x * 2 + 2` before the first call, `blocks_y` before `blocks_x`, makes the optimizer keep separate copies, so later branches load the unchanged value from the stack (`h264bp_conceal_frame`, 19 wrong instructions to 0).
- One `if`/`else` that sets two variables keeps fewer values alive than two `?:`, though both become predicated: 0x808fec90 got its exact length and frame that way. Try both.
- Count wrong instructions without register sides and stack slots as well: it separates a wrong statement from a flipped side.
- A load is not moved up over a call: a `ldh` before the call into a saved register is a local read there. `stw` and then `ldw` of the same field is `b = decoder->a = x` read back, `b = decoder->a`.
- `(&s->field)[1]` reaches the next field as an array would, without a change of the shared header.
- A small callee defined earlier in the same file changes the saved registers and the length of its caller even at `-o2`: try it `extern` too (`aac_state_open`).
- A function not aligned to 32 bytes pads its packets differently: test it at its real address. One rotation of three registers can hide a schedule that is right (`h264bp_alloc`).
- A signed `0` and an unsigned `0u` are separate hoisted constants. Zero stores that share one callee-saved register in the image point to fields of one signedness: `coding_types`, `unknown_e4` and `unknown_39c` as `unsigned` put the zero of 0x808ebf00 into its delay slot at 0x4f4 (326 to 196 words).
- Without `restrict` a store through one pointer keeps later loads of another struct below it: moving `slice->unknown_1c = 0` away from the `memset` of the slice map gave `h264bp_start_of_picture` its exact length.
- A local for `width >> 1` that is narrowed later costs the fused `EXTU 23,24` (it becomes `EXTU 24,24`): write the shift in place (0x80922c88).
- One constant loaded twice in a predicated `if`/`else` can come from an `ADDAD` that overwrites its own operand: swap the two assignments of the other arm before changing the constant.
- A byte field read into an `unsigned` local before the `if` keeps its later `== 5` apart from the same test on the field itself (promoted to `int`): the optimizer no longer shares one compare. With the closing statement and `return` repeated in both branches it matched `h264bp_control`.
- Correct all callee prototypes of a function together: two wrong argument counts can cancel out, and fixing one alone looks like a regression (`h264mp_inter_predict`: `h264mp_mc_luma_centre_h` reads eight arguments, `h264mp_mc_average_intermediate` seven; one fixed 478 words, both 24).
- A caller can pass an argument its callee never reads (`h264mp_arena_alloc_request`, `h264bp_read_pcm_mb`): take the count from the call site as well.
- `decoder_dma_wait` returns `int`; a function that ends in a tail call to it returns that value (`h264mp_cabac_init_contexts`).
- A store to an array field (`unknown_61[0] = 0`) keeps all loads and stores around it in place under `-mt`; a scalar field does not. Placeholder arrays in our structs that are really separate fields cost whole regions: split `unknown_61[2]` and `h264bp_start_of_picture` went from 309 to 264 words. Real arrays (`luma_step`, `intra_modes`, `row_deblock_infos`) get much worse as scalars.
- Two stores of `0u` are enough for a saved register of its own. A field cleared from the register that also clears pointers is a pointer (`unknown_100` and `unknown_104` of `AacState`).
- A jump from an early arm to a store and `return` at the end is an `if`/`else` with that tail after it, not an early `return` (`aac_state_start`, 141 words).
- `add -1` with `ldbu *(0)` instead of `ldbu *-(1)`: the pointer `p = base + off - 1` is computed before an unrestricted store and read after it (`h264bp_store_mbs`).
- A spilled variable that is stored back and loaded again is overwritten in the source (`slot = 1 - slot`), not copied to a second local.
- `((unsigned)n >> 2) << 2` gives one `and -4` shared with `n - aligned`; the signed `n & ~3` gives two (0x808f6620).
- A field read at a negative offset from another field's address comes from a pointer to that second field nearby in the source, not from pointer arithmetic (`unknown_5b0` from `&unknown_5b5`, 0x808f6620).
- A field that the image loads earlier than ours does is often read again in a later branch: that second read raises its priority, and the load moves to the front (`decoder->slice_group_map` in `h264bp_update_slice_group_map`, after 650 forms of the head had no effect).
- Locals that only copy a dimension field (`width`, `height`) cost registers; read the field each time, the optimizer shares the load.
- An `if (!(a < b)) a = b;` and `a = a < b ? a : b;` give the same instructions but another number of blocks, and that shifts register ties in unrelated parts of the function. For a last swapped pair, change the form of a minimum or a clamp elsewhere. Scopes per `case` separate the ties of the cases.
- `t = n * 12; w = t << 2;` keeps the multiply and the shift apart where `n * 48` folds.
- All placeholder arrays that the state setup functions write were tried as scalars: `unknown_61[2]` was the only wrong one. Two-dimensional arrays and libavc's separate one-dimensional ones give the same code.
- A stored `1` follows signedness like a stored `0`: fields that share its register have the same one. One field of the other signedness also decides whether a spilled pointer is loaded ahead of a cold error branch (`unknown_56` of `AacConfig`).
- Instructions of the block after an `if` move into the delay slots of its branch only when their loads come early in that block (`h264mp_init_state`, the context pointers before the side borders).
- A base register in the middle of a struct (`*+b19(0)` and `(4)` for the fields at 60 and 64) means the pointer field already has the struct's type. A cast, `((T *)s->p)->a`, keeps the loaded pointer as the base; `(*(T **)&s->p)->a` tests the typed form without a header change. It matched `h264mp_get_implicit_weights` after 2,500 other forms.
- Compare the optimizer's statements (`;**` in the listing) before the words: equal statements always gave equal code. `goto` against `if`/`else`, swapped arms, extra blocks, unused locals, names and the spelling of sums leave them as they are.
- A form that flips a tie by adding or removing an instruction (one load less through a chained store) points the wrong way. Ties can be coupled: in `h264mp_create_buffer_pool` each form moves two of three places.
- Try an access pattern on a function of 15 lines first: it compiles in under a second and showed the base rule after 21 forms.
- An entry block that no order of its statements fixes can miss a local: `buffer = bits->data`, read before the stores, with all locals declared bare and assigned in statements, closed the first 14 words of 0x808f6620.
- A flag with one assignment and two uses becomes a temporary whatever the source says; with two assignments it stays a variable.
- A field read back in a test, `(unsigned)partial->zeros > 1`, gives a predicated compare; the same test on a local gives an `and`.
- `a & b` and `a && b` of two tests without side effects give an `and` with its operands in reverse source order: read the order of the tests from the image.
- A low score can hide a wrong structure: the 40-word draft of `h264mp_slice_b` stores always where the image stores on a condition, the 4-word test of `aac_find_header` has the `and` operands reversed. Check the instructions before the words.
- A byte read through a cast at an even offset becomes a named constant (`Q$n`) that is loaded early; at an odd offset it does not. The listing marks source lines from 1000 up with `;*` instead of `;**`.
- The store order in the image says nothing about the statement order when the pointer is `restrict`.
- A constant loaded again under a predicate where two paths join (`[a0] mvk K`) is a `?:` with the constant arm first and the next statement after it (`h264bp_show_bits`).
- A store in the last delay slot of a conditional branch runs on both paths: it stands before the `if` in the source (`aac_skip_bits`, after 43,000 forms with the store inside).
- Stores that go out one per cycle through one unit show their statement order: try the orders of that block (`buffer_get_display_field`).
- Arms that load everything before they store need loads that cannot alias: `restrict` on the record pointer, or temporaries in the scope of each arm. The two give different register ties.
- Look for a matched sibling before anything else: its `restrict`, struct types and field order carried over to `h264mp_overlay_start_slice` (146 to 39 words) from 0x808ec9a0.
- The plain word count misleads once the length differs: align the two listings first.
- Two swapped scratch registers can be the order of two instructions in one packet: look which the image lists first and search for that order (`and` before `shru` in both `read_bits`).
- Signed and unsigned multiplies of the same operands order the operand code differently, because `(unsigned)` is pushed into the operands of an `&`. The place in the last `|` decides which register the product's operand gets.
- A draft with the right instructions that is a few words short or long often saves one register too many: find the two values that share a register in the image (`b11` in `aac_read_stereo_mask`).
- Compare how two calls of one function load a constant argument and the call target; another order means the argument is evaluated differently there (`aac_alg_moved`).
- `if (A) { if (B) X; } else { Y }` is folded into `A & B` when B is bitwise and X the only statement of its arm; not when the other arm has an `if` of its own or B uses `&&`. That decided the neighbour block of 0x808f1a00, where libavc's text has the image's structure.
- A local set by an `if` and used as a shift count gives the same predicated `mvk 0`/`mvk 4` as a `?:`. `p -= cond` gives a select and a stack slot, not a predicated `addk`.
- A load that comes too early can follow from register sharing instead of statement order. A spilled variable loaded twice in straight code, once per side, is a register choice, not a second variable.
- Score the instructions without registers beside the words: a draft with one `mvk` missing reads as 207 words off, and the 84-word draft of `h264bp_delete_gap_frm_sliding` that looked better has 32 wrong instructions.
- A tie in one profile can be a missing instruction in the other, when the swapped register lets a zero be used again. Try a structural idea on both twins: what helps one and breaks the other is wrong.
- Whether the optimizer keeps a stored value or loads the field again follows the statement order at the entry; the second loads in the image show that order (0x80927014).
- The order of the spill slots tells locals from hoisted expressions: a loop invariant in one of the last slots was written inside the loop and hoisted by the optimizer, not kept in a local before it. Writing `luma_stride - block_width - left - right` in place put all spill slots of 0x80922c88 (285 to 80 words) and 0x808fec90 right.
- Locals of a loop declared at the top of the function instead of in the loop changed length and schedule of 0x80922c88 (204 to 82 words). The order among them still has little effect.
- Two loads of one constant around an `if`/`else` also come from a plain `if (c) p->f = a; else p->f = b;` when its stores fall into consecutive cycles.
- A store between two loads of one field keeps the optimizer from hoisting the load: `left_mb_params[..]` stored before `decoder->mv_cur` is read put that load into all branches (0x809cd870).
- `*(p + 1)` keeps `ldb *+p(0)` and `add 1,p` apart where `p++` gives `ldb *p++(1)`.
- A byte flag assigned twice around another expression keeps its `extu 24,24`; `((expr) != 0) ^ 1` gives the double `xor 1` of 0x808f1a00. Three flags as a struct instead of an array keep the address of the third from being hoisted.
- Count the instructions that differ without registers, calls and `nop` while a port from libavc takes shape: 0x809cd870 went from 23 to 10 and 0x809d59e0 from 20 to 4 with libavc's text, which the word count showed late.
- A swapped pair inside a loop can hang on the loop's offset: for `arr[i]` under a condition the optimizer makes its own counter, which gets its register before the values of the block; an offset of our own (`off += 4`, `*(int *)((char *)arr + off)`) gets it after them. That matched `h264mp_delete_gap_frm_sliding` and took its Baseline twin from 207 to 4 words.
- A field read into a local before two blocks that both use it merges two temporaries: `plen = partial->length` took 0x80927014 from 214 to 84 words.
- An assignment moved ahead of an early `return` changes registers in a later loop without changing an instruction.
- `restrict` on the decoder parameter stops stores to side tables from holding back its fields (`h264mp_overlay_finish_slice`, 6 wrong instructions to 0).
- Spill slots used again later in a function follow the declaration order: `int count, limit;` before `int *types;` put the later slots of `aac_state_start` right.
- The type of a parameter the callee never reads still counts for the caller: a typed pointer, `void *` and `int` put the argument into different registers (0x808f87d0: 153 words with the right types, 224 with `int`, 65 more with `void *records`).
- Four bytes written through a struct pointer pack differently from a byte array (0x808f87d0, 72 words).
- Not explained: `0 - luma_stride` and then `- left`, both inside the loop, at 0x250 of 0x80922c88 and 0x264 of 0x808fec90. All 204 forms tried on a small function hoist `-luma_stride`.
- A parameter that stays in the wrong saved register: a copy, `T *p = (T *)(int)param;`, lasts only when the parameter itself is still used once, early. Then `p` is an ordinary local and gets its register in declaration order (0x80927014: 84 to 50 words, every instruction right).
- With two `restrict` pointers, try it on one of them only: on the decoder but not on the records it put three saved registers of `h264mp_overlay_finish_slice` right.
- One swapped saved register can move its store across fifty instructions: compare registers and order on the aligned listing before rejecting a draft with more words (`h264mp_deblock_fetch_row`).
- Judge a function in its whole source file, behind the functions the image has before it: the compiler knows which registers a callee in the same file leaves alone. `h264bp_init` was 25 words off in the schedule after a call until the unused second parameter of `h264bp_init_tables` became `void *` instead of `int` and the file was compiled as a whole.
- A string in `.const` between code needs a length that is a multiple of four in the layout: pad it with `\0` in the literal.
- `(&s->first)[i]` addresses neighbouring fields as an array without touching the shared header. `target[3]` in `OutputWindow` itself breaks `h264mp_deblock_fetch_reference`.
- `!(a | b | !((c == d) & (e == f)))` keeps one basic block where `&&` splits it, and with it a shared base register.
- Compile a function at its real address modulo 32: fetch packets and their padding depend on it (`h264mp_deblock_fetch_row` at 0x14 has 69 words off, at 0 it has 158).
- A register pair that conflicts only with each other (`src_y` and `chroma_edge_stride` in `h264mp_deblock_fetch_row`) follows neither parameter copies nor declaration order, only a change of how long one of them lives.
- A value that lives across a call with many arguments cannot sit in `a4`, `a6`, `a8`, `a10` or `a12`: the odd registers go round, and who gets `a3` decides whether a constant can move into a delay slot under a predicate (0x809cd870).
- A store of an argument to the stack that is never loaded again (`stw b10,*+SP(20)` in 0x8098ef40) means all saved registers of that side are in use, not a local in the source.
- `((val) >= (low) ? ((val) <= (high) ? (val) : (high)) : (low))` for `CLIP3` drops the predicated `ext 16,16` that the form with `<` and `>` gives.
- Group functions into files as libavc does, also over section and address borders: `h264mp_get_mb_info_cavlc_mbaff` was 4 words off in its epilogue through 10,600 forms until its callee `h264mp_get_mbaff_neighbours`, 210 KB away, stood in the same file (`#pragma CODE_SECTION`, both from `ih264d_mb_utils.c`). No register kept over the call had pointed to it.
- With `-ms2` a parameter is read before the stack is set up only if it is not copied to a saved register at once: `state->config->..` in the tail of `aac_state_open` gives that entry, though the image also keeps `config` in `b10`.
- The compiler shares `x < 0` between `?:` and a boolean term, but not between the condition of an `if` and a later boolean: `if (v < 0) r = -(-v >> 3); else r = v >> 3;` gives the second `cmplt` of 0x8098ef40.
- Moving declarations of inner blocks to the top of the function changes which saved registers and spill slots the outer values get; shuffling within each block cannot reach that (`h264mp_store_mbs`).
- Swapping two neighbouring byte stores can move unrelated entry values to the other register side (0x809d59e0).
- `p += offset; p -= left; p -= stride;` as separate statements keeps `0 - stride` and the subtraction inside the loop; in one expression the compiler moves them in front of it. It took 0x80922c88 from 80 to 25 words.
- `(void *)((offset - left) + (unsigned)p)` instead of `p + offset - left` keeps the operand order of the source, which the compiler otherwise settles itself for pointers; it turned the last register ties of 0x80922c88.
- `target += h * stride; f(target);` evaluates the product earlier than `f(target + h * stride)` and swaps its operands.
- `memory_arena.c` (up to 0x8090099f) is a file of its own, not part of `buffer_setup_mp.c`; `aac_work_buffers` stands directly before `aac_state_start` in its file.
- The compiler knows which registers a callee keeps only when the callee stands earlier in the file. That also proves what was not there: `h264mp_get_implicit_weights` in front of `h264mp_slice_b` shortens it by 11 words, and the deblocking DMA file in front of 0x808f1a00 or 0x80935820 makes them far worse, so neither was in their file.
- An `mvk 0,a4` in the delay slots of the final `b b3` is `return 0;`, not padding: 0x8097e640 is 232 words long and returns `int`.
- The form of a sum only matters where the image has another operand order than ours: read that first. In twelve near misses it already agreed, and no form of the sums changed them.
- A chained assignment stays one tree in the optimizer and changes registers in the whole function; 0x8098d8a0 needs one for the `y` pair and none for the `x` pair.
- Call addresses kept in registers follow the statements between two calls, not prototypes: without the update of `dst_y` between the second and third call of 0x809068e0 its pair is as in the image.
- A frequent tie: two values die and two are born in one cycle, and the image gives each result the register of the other value (`sbcenc_pack_frame` at 0xb48, `h264bp_decode_i_mbs` at 0x3b0, `sbcenc_analyze_4_subbands` at 0x24).
- The separate pointer updates of 0x80922c88 do nothing in Main: without `-mi10` the optimizer folds them back together.
- A narrow type on a local that only carries a value to a call (`unsigned char ref_stride_uv` in `h264mp_inter_predict`) can fix a distant double load and a block of registers without adding an instruction; on a parameter it adds an `extu`.
- A local struct with `luma, cb, cr` and one with `planes[3]` give another order within a packet (`h264mp_create_buffer_pool`: 2 and 6 words).
- Score a draft inside the file of the tree with the bodies of the unmatched functions in place; with prototypes only, it stands at another address modulo 32 (`h264bp_alg_control`: 36 instead of 3).
- All spellings of a pointer sum (`p + i`, `&p[i]`, separate updates, reversed operands) are one statement in the listing of `-os`; look there once instead of searching them. Only sums of integers reach the code generator as written, and they turn `*+const[ptr]` into `*+ptr[const]`.
- Count aligned instructions as well as words: `h264mp_deblock_fetch_row` has 65 words off but only 16 instructions.
- Equal statements in the optimizer listing can still give other registers: two forms of `aac_alg_moved` differ only in the number of one temporary.
- A call address that takes the register of a value which has just died cannot be moved up. Look for such reuse in the image before searching for a form that stops the hoisting (`aac_state_open`: `aac_state_clear` in `a3`, which held `state + 171`).
- Delete one statement at a time and watch one register: that shows within a minute which distant statements a tie depends on (`aac_alg_moved`: the zero follows the call of `aac_core_set_tables`, `b5`/`b6` the store of `overlap`).
- Check which values are kept in registers and slots before trusting a word count: the 592-word draft of `h264mp_init_state` keeps the wrong addresses, one with 685 has the image's set.
- Two constants chosen by one condition, next to each other as `mvk` / `[!c] mvk`, are an `if`/`else` that sets two locals, not two `?:` (`h264mp_init_state`).
- Where the image repeats a test the compiler would merge, one use reads a local and the other the field itself (`h264mp_init_output_window`).
- An unsigned constant in a size sum (`+ 8u`) swaps the operands of the pointer sum after it (`h264bp_init_state`).
- Small inlined helpers and macros without a loop give the same code as the text written out, in CGT 4.32 and 5.1.0, even where the listing names other temporaries. A helper that holds a loop can move a register tie at the same length (`sbcenc_analyze_4_subbands`); large ones change the code far too much. So a near miss hides no small helper.
- Two drafts that are right in different places: compare their optimizer listings (`-os`) and find the statement behind each temporary (`U$..`, `K$..`) that only one of them has, then join. `h264mp_inter_predict` was stuck at 16 words in two drafts; `switch (pred->frac)` from one, libavc's `plane_size` before the padding test, and one chain of assignments for the stride closed it.
- Inlined helpers with a branch or `?:` inside do change temporaries, spill slots and register sides, unlike straight ones: a helper for the signed division by 8 gives 0x8098ef40 its length and `pred` in `b11`.
- A load the image does after a store through another pointer shows that neither pointer is `restrict` (0x808fec90: `references->cb` after the stores to `block`).
- A value on the stack is always loaded and stored through the same side (`T1` or `T2`). One that sits on the wrong side moves hundreds of words: in 0x808f1a00 `if (bottom_mb) mb_x++;` puts `bottom_mb` on the A side and makes 0x9c-0x22c and 0x544-0x66c right at once.
- Freed stack slots are used again last in, first out: whether `dst_cr` is spilled in `h264mp_store_mbs` swaps two slots hundreds of words later.
- `if (a >= b)` with the arms swapped is not the same as `if (a < b)`: it gave 0x808fffe0 its length and last instruction.
- The same listing can still give other saved registers and spill slots, from the scope the variables are declared in alone: three drafts of `h264mp_store_mbs` share all 177 lines of it.
- Ending the last use of one base pointer before the next one starts turns several registers at the entry at once (`h264bp_store_mbs`: `pic_cb = pic->cb` before `cs = dec->chroma_stride`).
- Instructions in one packet read their registers before any of them writes: `or b6,a20,b6 || shl b5,b6,b5` shifts by the old `b6`. Missing that put a wrong shift count into a draft of `h264mp_init_output_window`.
- A load that moves into a branch delay slot in ours but not in the image can come from one register being taken there, not from the order of the statements (`a4` in the last branch of `h264mp_init_output_window`).
- A helper that ends in `return callee(..)` turns a tail call into a normal one (`R$1 = callee(..); return R$1;` in the listing) and moves registers (`h264mp_cabac_init_contexts`).
- `CLIP3` with `val <= high - 1` becomes `cmplt` when the value is on the A side and `cmpgt` on the B side: different compares in the image need not mean different source (0x8098ef40).
- A local that hides one of the same name in an outer block changes predicate registers in the whole function (`count0`/`count1` in `h264mp_slice_b`).

### Parked

- `monitor_task` (0x807a5f30, `monitor/NvModule_Monitor.c`): 27 of 618 words, load order and registers in its two
  `transfer_scheduler_channel_create` calls (cases 27 and 28). The scheduler's real prototypes, other types of the request, the locals and
  `host_queue_write`, and casts did not help. With `host_queue_read` taking an `unsigned` address case 27 gets the order case 28 has, so a
  conversion before case 27 is probably missing. Not tried: the queue argument, `SEM_pend`, `codec_slot_*`.

Words that differ of the function's length, best draft:

| Functions | Differs |
|---|---|
| `dtcp_task`, `monitor_task`, `wmaprodec_process` | 2 of 1491 (`b4` for `b5` in case 4004), about 9 (registers in case 27 and in the second `transfer_scheduler_channel_create` call), about 6 (first product of `output_bytes`). 400, 4000 and 5000 sets of empty `if`s tried |
| `most_unpack_frames` | compare with `-o3 --symdebug:none`: only that inlines `most_stereo_byte` and `most_surround_byte`; `a4` and `a5` swapped in the two 512-sample loops. The file stays `-o2`, which its other functions need: `-o3` orders and pads them differently |
| `ac3dec_setup`, `ac3dec_process` | not close: the stack layout of `ac3dec_setup` agrees, 6000 statement orders tried; `ac3dec_process` is a first draft of 830 instructions for 818 |
| `src_polyphase_open` | 3 of 194: the constants 39 and 1 load in swapped order. 690 statement orders tried |
| `src_filter_3ch`, `src_filter_5ch`, `src_filter_6ch` | 7 of 260 (an extra copy of `sum[1]`), 14 of 274 (setup before the loop), 6 of 313 (two register pairs swapped) |
| `src_linear_process`, `src_process` | not close; the image loads `taps` in `src_process` only after the test for the linear path. 75 and 45 more forms tried |
| `mixer_mix_to_stereo` | registers and order of the level loads and alias checks |
| `wmv_dma_init`, `wmv_dma_start_2d`, `wmv_copy_frame` | 10 of 207 (`a6` and `a7` swapped in the copy loop), 18 of 144 (`b7` and `b9`), 19 of 321 (pointer updates at the end of a row) |
| `wmv_control`, `wmv_process` | 109 of 177, 126 of 171: the image tests pointers with `cmpeq 0,ptr`, our code moves them to a predicate register. 410 forms and 75 option sets tried; `BN_uadd` in the DTCP library has the instruction and matches |
| `wmv_alg_alloc`, `fn_80736e60` | 30 of 232 (`a10` and `a11` swapped); 198 of 293: the image keeps the handle in two registers, a second pointer of another type does not give it |
| `dts_read_header`, `dts_output` | 70 of 658 (`mpysu` where the image has `mpyu`; `_mpyu(x & 31, 32)` gives it but moves the constant), 107 of 535 (`out` moves from `b4` to `a9`) |
| `dts_dequantize`, `dts_read_samples`, `dts_read_subframe` | 265 of 585, 142 of 352, 202 of 959: spills and registers. `-o3` scores the same |
| `dts_synthesis`, `dts_synthesis_init` | structure close, channel bases and spills not |
| `sbcenc_pack_frame` | draft in `dsp-opus-aac-2`: 8 of 848, registers only, all in the last loop: `a4` and `a5` swapped for the two terms of the sample sum, `a7`, `a31` and `a6` in the first byte's mask; 2,500 forms. `unsigned n` pulls the `else` that stores 0 into the delay slots (casts on a signed one do not); the compare and the last shift count stay signed; 4,000 forms more in `dsp-opus-aac-3`: reusing the sum's variables gives its registers and swaps `frame->subbands` and the mask; `dsp-opus-sbc`: all 198 merges, 540 combined forms, every single pointer copy and `restrict`; 150 declaration orders give 83 codes. The draft in `dsp-opus-aac-2` is not indented and the tools cut it short, use the copy there; `dsp-opus-sbc-2`: no gain. `_extu(au, 32 - n, 32 - n)` as the first mask fixes `a7` and `a31` there, two reused variables fix the sum; in both `frame->subbands` then lands in `a6`, not `a5`, one tie that nothing turns alone. 1,000 declaration orders, all 125 spellings of the masks, all pointer copy pairs, 161 splits, 1,570 forms of the last loop cut out; `dsp-fable-small`: a base with all masks as `_extu` where only the register of `frame->subbands` (`a5`) is left; 9,000 combinations of 16 changes, no gain; `dsp-neon-offsets`: `restrict` on `written` and `data` puts the joint stereo loads right in the `_extu` draft (34); the 8-word draft stays; `dsp-neon-inline`: bit writer, mask, quantiser and header as helpers or macros: neutral or 47 and more |
| `sbcenc_analyze_4_subbands`, `sbcenc_analyze_8_subbands` | `dsp-opus-sbc`: 9 of 104, three swaps of registers or slots; 21 of 125, the sample pointer in `b17` for `b8` and sample 4 loaded before 3 at 0x34-0xa0. Each sample is `state->position[ch] = --position; state->X[ch][position] = pcm[n];`, written out, with a last store of `position`; 9,000 forms of loops, temporaries, helpers, parameters; `dsp-opus-sbc-2`: no gain in 3,200 forms. The base is simply the sample the source mentions first, sample 2, but forms built that way are worse (22 and 58). Neither BlueZ's `sbc.c` nor Android's encoder is the source; `dsp-fable-small-2`: 650 forms of the first, no gain; the plain `for` (24) has its first swap right; `dsp-fable-near`: 15 forms of the sample address of the first, no gain; `dsp-neon-inline`: the loop of the first as `filter4(y, x, position)`: 15 of 104, 0x24-0x2c right but `b5`/`b7` swapped at 0x30-0x70; no gain on the second |
| M6 cipher (0x807c15c0, 0x807c1b4c) | about 98 instructions, mostly scheduling, with `-o1 --symdebug:none`, inlined helpers and ten written-out rounds. `-o2`, `-o3`, unroll pragmas and 35 option sets do not fit; decrypt barely tried |
| `check_revocation_list`, `check_revoked_ids`, `check_revoked_ranges` | 79 of 97, 25 of 89, 16 of 145 the same. They share a byte reader: the image loads `*left` before it stores `*shift` and does not reload the shift. Inline helpers, `restrict` on each pointer, cached counters, signedness and update orders tried |
| `m6_round`, `ecdsa_sign_with_nonce`, `ecdsa_sign_with_key` | 22 of 23 (operand order of one add), 130 of 134 and 162 of 166 the same (two registers swapped) |
| `ec_key_from_words`, `fn_8074bb88`, `fn_8074cc4c` | 128 of 160, 69 of 77, 43 of 49 the same: registers |
| `fn_8074c080`, `fn_8074d000` | saved registers: retry once `fn_8074758c`, `fn_80745aa0` and `fn_8074cd10` match |
| `next_content_block`, `init_slots`, `init_ctx_pool`, `fn_8074c9ac`, `fn_8074e8c0`, `fn_8074cd10`, `fn_8074ea68`, `BN_div_word` | not close |
| `fn_8074b4ac`, `fn_8074c940`, `fn_8074d2e0`, `fn_8074ddec` | empty; the last two not started |
| `mpeg4_parse_visual_object`, `mpeg4_parse_visual_sequence` | 15 and 2 words, two saved registers swapped; declaration order, control flow, `restrict` and options tried |
| MPEG-4 0x80767044, 0x8076433c | only padding: need 0x807667a0, 0x80766c98 and 0x80766ed8 in the file |
| MPEG-4 0x807692b4, 0x809bcfe0, 0x809bc2dc, 0x80980ea0, 0x80984800, 0x80766c98, 0x807699e0, 0x8076c4e0, 0x8096a300, 0x8096de60, 0x8076c0a0, 0x8076c6c0, 0x8076c8e0 | registers, load order or unrolling; 10 of 79 words at best |
| `cal_queue_set_buffers`, `cal_process_input`, `cal_idma2_init` | 1 of 22 (operand order of an add), 3 of 25 (one compare), 7 of 36 |
| `cal_extended_error`, `cal_free`, `cal_alloc`, `cal_set_ports`, `frame_pool_find_free` | 24 of 34, 69 of 144 (alignment loop and a register swap, `cal_alloc` the same), about 65, 16 of 43 |
| `cal_find_scratch`, `cal_next_command`, `cal_run_commands`, `cal_dequeue_buffers`, `cal_init` | not close; 50 and 60 forms tried for the first two. `cal_process` and `cal_control` are empty |
| DivX 0x8078f020, 0x809a7ef4, 0x809a8080, 0x809a8174, 0x8078f46c, 0x809c7868, 0x809c8260, 0x807911e0 | table base registers in the VLC loops, schedule, store order; the loop of the last one is not pipelined in the image |
| `wma_next_offset`, `wma_read_frame_size`, `wma_alg_init`, WMA 0x80752220 | `a10` and `a11` swapped; 5 words of load order; 23 of 176 at the end; 6 words in a struct copy |
| `wma_set_window_step`, `wma_place_samples`, `wma_control`, `wma_process`, `wma_decoder_reset`, `wma_get_samples`, `wma_decoder_add_packet`, `wma_add_subframe`, `wma_bits_start_packet`, `wma_bits_add_packet` | load order, registers, reloads after stores |
| WMA 0x8075fb80, 0x8075c660, 0x8075ffc0, 0x80752280, 0x80752de8, 0x80758920, 0x8075f6c0, 0x80752cd4, 0x80754c84, 0x807538a4, 0x8076163c, 0x80760f60, 0x80760dc0, 0x807567f4 | register numbers, block order, loop depth or unrolling |
| MP3 decoder 0x809c18fc, 0x809c1958, 0x80975220, 0x8097301c | one draft each. The image stores a field and loads it straight back (also 0x80971020, 0x809717e8): `volatile` or `-o1` not tried out. `-mt` breaks `mp3dec_copy_header` |
| `mp3enc_count_bits_2`, `mp3enc_count_bits_escape`, `mp3enc_choose_table` | `a16` and `a17` swapped (550 forms), 106 of 108 without registers (2,600 forms), 139 of 145: retry after the other two |
| `mp3enc_request_work_memory`, `mp3enc_request_table_memory` | store order, 22 of 38 and 6 of 26 the same; no orders tried |
| `ac3_parse_bsi`, `ac3_interleave`, `ac3_align_channels`, `ac3_rematrix` | one spilled temporary in `a5` for `a3` (300 forms); registers only; the first loop is unrolled by 4 in the image; table base. The last three are worth a retry with stepped pointers |
| `ac3_tables_get`, `ac3dec_codec_control`, `ac3_parse_header`, `ac3dec_decode_frame`, `ac3_start_block`, `ac3_read_bsi`, `ac3_delta_bit_alloc`, `ac3_find_sync` | schedule and registers, 20 to 900 forms each |
| `mpeg2_alg_alloc`, `mpeg2_start_picture`, `mpeg2_decode_frame`, `mpeg2_init_buffers` | 59 of 66 (16 bytes less stack), 283 of 322, 135 of 151, 142 of 170 the same |
| `mpeg2_video_picture_end`, `mpeg2_init_state`, `mpeg2_start_sequence`, `mpeg2_sequence_extension`, `mpeg2_picture_header`, `mpeg2_get_frame`, `mpeg2_start_input`, `mpeg2_picture_coding_extension`, `mpeg2_set_dual_prime_vectors`, `mpeg2_init_tables`, `mpeg2_buffer_records`, `mpeg2_update_quantiser_matrices` | store order, `a10`/`a11` swaps, reloads; the loop of the last one is unrolled four times in the image |
| MPEG-2 0x80774060, 0x80774160, 0x80774320 | not in the tree; the second came closest with `-o0 -ml3` |
| `h264bp_decode_intra_mb` | draft in `dsp-opus-base-mb`: 32 of 311, mirrored registers in the skip arm and the head; 38 callee types, 720 declaration orders, 342 declaration places, forms of head and arm; `dsp-opus-picture-2`: 532 forms of the zero count branch, the context block and the last stores, 307 types; `dsp-neon-params`: a local for `luma_scale` fixes six registers of the 16x16 block, still 32; left: `&saved_left_luma_counts[0]` and `position.x` in `a12`/`a14`; `dsp-neon-rest-3`: callee prototypes, scopes and blocks, no gain at 32 |
| `h264bp_decode_i_mbs` | `dsp-opus-base-mb-2`: 17 of 276: three registers in the luma count block, two for `last` and `width - mb_x`; 10,000 forms of tail order, conditions and flags; `dsp-opus-picture-2`: 600 declaration orders (they matter here), 580 types; `dsp-fable-typed`: typed pointer fields, no gain; `dsp-neon-params`: 380 forms, no gain at 15; `mb_count++` before `full` fixes 0x318-0x334 but gives 47; `dsp-fable-near`: 336 forms of the `memcpy` addresses and tail flags, no gain |
| `h264bp_start_of_picture` | `dsp-neon-start`: 235 of 460 words at the exact length, 0x2bc-0x390 right, with `unknown_61` split into two fields and `unknown_2dc`-`2e4` plain `int`; another draft (242) has the entry nearly right. `a11` holds three values in turn: 0, `pool`, then the unsigned zero of `coding_types` and `coefficient_position`. Left: the saved registers up to 0x200, and 0x454-0x5cc, where the image loads 291 twice around `if (one_reference)`; about 800 variants in two rounds; `dsp-neon-barriers`: 233 with `mb_types` before `current_motion`; about 130 forms around `one_reference`; `dsp-neon-facts`: 19 places of the `if (one_reference)`, no gain; `dsp-neon-files-2`: no callee in its file, callee prototypes neutral, `restrict` worse; `dsp-fable-lives`: the image has `frame_num` in `a12` and `poc` in `b13`, ours in `b10` and `a14`, the rest follows; types and copies, no gain |
| 0x8098ef40 (`inter_pred.c`) | `dsp-opus-base-mb-2`: 356 of 360; our frame is 120 bytes, the image's 136; `dsp-neon-main-5`: takes `short mv_x, short mv_y, unsigned char x`; 352 of 358 long, frame 128, one `cmpgt` missing, one `shr` and one `extu` too many; the twin of `h264mp_form_mb_part_info`; `dsp-neon-libavc`: frame of 136 with all 29 slots right, 357 of 360 long, 29 other instructions; left: one `cmplt` of `mv_y` twice without sharing; `dsp-neon-libavc-3`: exact length and frame, 15 other instructions; a second draft has all entry spills right with none; left: joining them, and `mv_y < 0` compared twice; `dsp-neon-libavc-4`: the second compare of `mv_y` solved with an `if`; drafts at 357 of 360 with no other instruction wrong; left: `pred` in `b11`, so that `mv_y` and `part_ht` go to the stack; 680 forms; `dsp-neon-join`: exact length and frame with `pred` in `b11` from a helper for the signed division, with `mv_y` in slot 8 or 22 other instructions; left: slots 12 and 20 together with them; `dsp-neon-join-3`: no wrong instruction, `pred` in `b11` and slots 4-20 all right (`ef40_signpow2y_b8.c`, `SIGN_POW2_DIV` as in `h264mp_form_mb_part_info`), two words short with a frame of 128: the clamp of chroma does not go to slot 88 |
| `h264bp_update_slice_group_map` | `dsp-neon-main-5`: 4 of 224, `a3`/`a4` swapped for `units` in case 4; another draft has case 4 right and 5 words in case 5 (`a4`/`a6`), and both flip together; 750 forms of clamps, scopes, declaration orders, `restrict`; `dsp-fable-ties-2`: all 216 combinations of the clamps, no gain; `dsp-neon-offsets`: explicit offsets, no gain; `dsp-fable-near`: operand orders of the products and 777 branch spellings, no gain |
| `h264mp_do_mmco_buffer` | 3 of 512 words: 34 and the loaded `lt_idx` in swapped registers (`b6`, `b7`) in the long-term loop; Baseline's copy matches with the same source; 25 forms tried; 1,300 more around case 4; `dsp-opus-main-mb-2`: moving one assignment in cases 1 and 3 fixes the loop but breaks 12 words of case 1, 1,300 forms more; `dsp-neon-args`: about 40 forms of case 4, callee types and the queue call more; `dsp-fable-ties-2`: the pair follows how long `num_ref_frames` lives, a later use flips it but adds a copy; flags, callee in the same file; `dsp-neon-offsets`: explicit offsets, no gain; `dsp-neon-files`: types of its eight callees in the file, no gain; the pair is in a loop without calls; `dsp-neon-groups`: with the marking and picture order files, no gain; `dsp-fable-sums-2`: 34 and `lt_idx` in `b6`/`b7` swapped, the text already equals libavc's; sums no gain |
| `h264bp_delete_gap_frm_sliding` | `dsp-opus-copies`: 84 of 241, same cause as Main's; a draft with one instruction missing has the head right; `dsp-fable-typed`: new base with one wrong instruction, 240 of 241 long: the same pair as in Main's, where ours uses the zero left from 0x0fffffff again; a second counter fixes it here and costs 137 words in Main's; `dsp-neon-regs`: 4 of 241 with every instruction right, with the explicit offset that matched Main's; left: `b9`/`b18` for `start < gap` and `gap > max` at 0x168-0x184; 1,300 forms; `dsp-neon-offsets`: Main's body has the right registers here but is one word long; offsets, orders, `restrict`, no gain; `dsp-neon-files`: no callee in its file, no gain; `dsp-fable-sums`: 1,500 spellings of the wrap condition, no gain |
| 0x80927014 (`start_code.c`, access unit loop) | draft in `dsp-opus-setup`: 127 of 282 at the exact length, decoder and input in `b11`/`b12` and two locals in `a14`/`a11` swapped, the partial word block; 21,000 forms. It needs `int length` and `int zeros` in `PartialNal` (the image stays identical with them) and `(unsigned)partial->zeros > 1`; `dsp-opus-base-mb-2`: 133 words but 8 wrong instructions for 12, `a11`/`a14` swapped; a 122-word draft reads a word as `short`, wrong; `dsp-opus-picture`: 30 field shapes; `dsp-fable-typed`: a draft with every instruction right at the exact length, 214 words: decoder, input, partial and result in `b13`, `b11`, `a11`, `a14` for `b11`, `b13`, `a14`, `a11`; Baseline's own structure, not Main's; 1,400 declaration and entry orders; `dsp-neon-regs`: 84 of 282, two instructions off; the same four values swapped; the struct patch leaves the image identical; `dsp-neon-offsets`: 50 of 282 with every instruction right, all B side saved registers right; left: `partial` and `result` in `a11`/`a14`, `b7`-`b9` at 0x118-0x168, `b4`/`b5` at 0x2fc-0x38c; `dsp-neon-params`: 49; `partial` and `result` stay swapped through 139 declaration orders and copies of each parameter; `dsp-neon-rest-3`: another draft with 50 has 0x6c right; left: `a11`/`a14` and three stretches of scratch registers |
| 0x80928594 (batch window) | `dsp-opus-deblock-3`: 207 words for 204, 98 instructions off, 8,000 forms; facts from the image in its README; `dsp-opus-deblock-4`: right length, 6 wrong instructions (`xh1`), or the exact register set with 16; `dsp-neon-deblock-5`: 300 forms to join the two; `dsp-neon-rest`: no gain; the remainder call takes `b16` where the image has `b8`; `dsp-neon-slots-2`: 199 with 84 kept over the remainder call; no gain in words; `dsp-neon-deblock-6`: a draft with all five entry registers right but five words long; left: `stores` alive over the block of `mb_bytes` |
| `h264bp_conceal_frame` | `dsp-neon-conceal`: 56 of 534 at the exact length, every instruction right, with `unsigned height` for 0x809232b8 and `unsigned short columns` for 0x80922a20 (both stay identical): 0x328-0x388 and `a3`/`a7` at 0x754-0x7ec. Another draft (59) has the first right and most of the second, but swaps the spill slots of `map` and `last_advance`; 60 declaration orders, 156 moves of the entry; `dsp-neon-conceal-2`: about 350 more variants, no gain, all callee prototypes checked against the calls; `dsp-neon-facts`: restrict, swaps and loop forms, no gain; `dsp-neon-files`: its six matched callees are right and needed in the file; no gain; `dsp-fable-sums`: 36 with every instruction right (the integer form of the first lookup); left: 0x75c-0x7ec, `b4`/`b6` and `a3`/`a7`; 936 forms of the lookups; `dsp-neon-join`: eight helpers, no gain at 36; `map` at another place leaves 13 words at 0x754-0x7ec but swaps slots 136 and 140; `dsp-neon-join-3`: no gain at 36 |
| 0x808fec90 (concealment, Main; twin of the matched 0x80922c88) | `dsp-neon-conceal`: 5 wrong instructions, 299 of 329 words, 327 long: the entry spills in another order; 7 wrong, 228 of 302 at the exact length and frame: `rows` spilled to slot 20 for 36, one `mvk -20` too many in the luma clamp; 72 combinations of types and orders, clamp helpers; `dsp-neon-conceal-2`: 285 of 329 with every arithmetic instruction right but three words short, and 221 of 302; about 400 variants, the spill order at the entry stays; `dsp-neon-facts`: the first 80 of 329 at the exact length, frame and spill slots right; left: `a11`/`a14` for the counter and `dma`, and `-luma_stride - left` at 0x250, which the image computes in the loop; `restrict` on `references` makes 0-0x24c right but moves `cb` ahead of the stores. The second has the slots right with the same change, 259 words, one short; `dsp-neon-slots`: the first stays at 80; `restrict` on `references` moves the read of `target`, not `cb`; the second 244 at the exact length with the slots right, from an `unsigned short count`; `dsp-neon-files-2`: 221 of 302 at the exact length with 7 wrong, or 275 with the twin's form, one word long; left: `a12`/`a13` in the clamp, three spill slots; `dsp-fable-sums`: 195 at the exact length (draft of `dsp-neon-sums`); left: `a12`/`a13`, three spill slots, the load of `cb` after the block stores; the text of the twin is 303 off; 8,000 sum forms give 20 codes; `dsp-neon-join`: two drafts of 266 and 259 words with fewer wrong instructions: exact length, `line` and `left` right, 0x444-0x4b4 exact; or the entry exact and `cb` loaded late; not joined yet; `dsp-neon-join-3`: 186 with no wrong instruction at the exact length, all saved registers and the 22 entry spills right; left: `a3`/`a4` at 0xa4-0x104, `dma` at 0x1a4, the slots of `cb`, `stride >> 2` and `position` |
| `h264mp_copy_rows_strides` | 17 of 63 (`a3`/`a7` swapped, 3,800 forms); `dsp-fable-small`: 14,400 forms give 66 codes, none better; `dsp-neon-offsets`: explicit offsets, no gain; `dsp-fable-sums-2`: `h264mp_copy_rows_strides`: 16 forms of copies and parameters give the same code; `dsp-neon-join`: `h264mp_copy_rows_strides`: helpers and loop forms, no gain |
| `h264bp_init_state` | `dsp-neon-state`: 230 of 778 with all values right, `(&decoder->row_deblock_infos)[1]` instead of a changed header; exact at 0-0x2ec and 0xa00-0xb00; `mb_type_buffer` before `row_mb_types` halves 0x300-0x500 but is worse in all; 400 joint orders, macro forms, `restrict`; `dsp-neon-state-2`: the image does set `mb_type_buffer` first; with it the loop count 21 is hoisted into `b28` and turns `b10`-`b12` (259), 50 declaration orders, types, loops, helpers on that base; `dsp-neon-barriers`: array and scalar forms, types, loops, no gain; `dsp-neon-slots`: the image keeps 139 among its 13 hoisted constants and loads 21 in place, ours the reverse; record orders, no gain; `dsp-neon-files-2`: first in its file, prototypes of its callees, no gain; `dsp-fable-lives`: every saved register lives as in the image; `+ 8u` in the size for `unknown_2ac`/`2b0` gives the right operand order (235) |
| `h264mp_create_buffer_pool` | `dsp-opus-near`: 2 of 260, the image loads `printf` before its string; prototypes, line numbers, string forms, no-return ruled out. Another draft has that order right and 6 other words; `dsp-fable-ties`: the `printf` pair, the schedule at 0x1e0-0x26c and `b11`/`b12` depend on each other; all 5,040 orders of the picture loop; `dsp-neon-files`: whole file, also with the arena functions in front, no gain; `dsp-fable-sums`: 56 forms and their pairs; one shared `offset + 8` for chroma fixes the `printf` pair but costs 33 words |
| `h264bp_alloc`, `h264mp_init_state` | `dsp-neon-state`: 56 of 400, all schedules right but 0x4d4-0x4f4 (`records[26].size` against `records[30].size`), then one rotation of `a7`, `a8`, `a9`; record 23 is scratch memory, record 18 a signed 4; all orders of records 26-30, 468 swaps, 1,371 moves; the last word is an empty `h264bp_activate`. The second: a frame of 408 bytes for 376: the image keeps the addresses of `request.buffers[1..6]` across requests, 62 forms; `dsp-opus-setup-3` on the second: 601 of 775 at the exact length, 39 wrong values; the three allocations use arena 0, 2 and 1; open: the request macro of the first two batches, which decides the kept addresses, and the order of 13 statements before `mvd_x`; `dsp-neon-state`: request 17 is shifted apart from 18-20 in the image, the tail loads `unknown_84` twice; libavc's order of the tail; `dsp-neon-state-2` on the first: a local for the size of record 4 turns the rotation (`records + 508` in `a9`) but is worse in all (166), 360 orders of the sizes; on the second: `unknown_84 += 26` through `((H264Decoder *)(int)decoder)` gives its second load, request 17 `unsigned` and 18-20 signed the split of 128 and 16; `dsp-neon-barriers`: no gain on the first; the second 592 of 775, or 601 with fewer wrong values, 0x9dc-0xa34 right; `unknown_84` as a `CabacMbInfo *` gives its second load but is worse in all (733); `dsp-neon-slots`: the frame of `h264mp_init_state` is 408 in the image as in ours, not 376, and the nine address slots are right; left: one store to slot 12 too many, one word short; 25 macro combinations; `dsp-neon-files-2`: the second stands first in its file; with the arena functions in front 740; `dsp-fable-lives`: the second: batch 2 with the request macro of batch 1 and its limits set by `if`/`else` gives the image's kept addresses and slots 328-360 (`mp_state_c.c`, 685 of 775, two words short), a better base than 592; left: early loads of `active_sps` and `pic_height`, `a11`/`a12`; `dsp-neon-rest-3`: the second at the exact length: 612 of 775, or 706 with fewer wrong instructions (`mp_state_612.c`, `mp_state_ws108.c`): `unsigned char i` in both loops over 64, `1 << field_shift` after the memset, `if (mbs_per_batch != 10)`; left: the prologue, request 17, 64 under a predicate, `unknown_84` at the end; all field orders of the first, no gain |
| `h264bp_alg_control` | `dsp-opus-copies`: 3 of 173, `a4`/`a5` swapped at 0x238-0x240, 650 forms of case 2, 2,500 declaration orders, 2,900 types; `dsp-neon-args`: about 60 forms more; `dsp-fable-ties-2`: about 155 forms, no gain; `dsp-neon-files`: no callee in its file, no gain; `dsp-fable-sums`: 235 forms, no gain |
| `h264bp_get_frame` | `dsp-opus-init`: 4 of 286: the image keeps the constant 284 over the queue call, ours 201; all 120 statement orders with the access spellings, entry conditions, pointer locals, swapped branches; `dsp-neon-args`: the field at 284 is `unsigned char`, which leaves 2 wrong instructions; about 320 forms more; `dsp-fable-ties`: the image clears byte 201 from the register that clears byte 200 (`b11`); the draft reads fields through integer addresses, write it anew from the image; `dsp-fable-ties-2`: a typed rewrite has 21; all 720 orders after the queue call; `dsp-neon-files`: indirect calls only, no gain from the whole file; `dsp-fable-sums`: the image keeps 284 in `b12` over the call and loads 201 twice, ours keeps 201; 2,000 forms |
| 0x80935820 (picture deblocking) | `dsp-opus-deblock-3`: 27 of 994 at the exact length, another draft 29 with every instruction right: registers and order at 0x1b4-0x234. The source overwrites `slot` itself, `slot = 0` follows the copy pointers, which are three fields. It needs 0x80928594 in the same file with the registers the image overwrites; 6,600 forms of the slot block; `dsp-opus-deblock-4`: 27 with every instruction right; the image loads the spilled width twice in a row at 0x1b0, no order of the block gives that; `dsp-neon-deblock-5`: the second load of the width gets `a3` again where the image takes `a6`, so it cannot move up to 0x1b4; 250 forms; `dsp-neon-rest`: all callee prototypes together and the types of `copy_same`, no gain; `dsp-neon-slots-2`: callee types, array forms, moves, no gain; `dsp-neon-groups`: 0x80935820: whole file, no gain at 27 of 994; `dsp-fable-sums-2`: 457 orders and all sum forms, no gain |
| 0x808f1a00 (Main's picture deblocking) | `dsp-opus-deblock-3`: 723 of 988 instructions right, 980 long, with Baseline's slot block and 0x80902de8 in the same file: `bottom_mb` and `mb_x` on the other register side, which swaps two pairs of spill slots, and the top neighbour condition at 0x594 (21 spellings, 15 control flow forms); `dsp-neon-deblock-5`: 754 right, 981 long; `end_of_row` uses `batch_x & (mbaff != 0)`, not `&&`; `mbaff` is loaded twice at 0x148; `dsp-neon-rest`: 752 words differ at 986, or 766 at 987 of 988: logical `&&` for `next_is_last`, `done` and the first batch of a row; left: the top neighbour at 0x594, one `extu`, two predicated calls, the double load of `mbaff`; `dsp-fable-store-2`: a draft with the image's structure at 0x544-0x66c (`fn_808f1a00_k2.c`), ten words short, so better than its count; left there: `bottom_mb` in `a6` and the predicate in `a1`; elsewhere: stack slots 240 and 244, `mbaff` at 0x148, the flags at 0x6c8-0x818, two predicated calls; `dsp-neon-libavc`: 28 other instructions, 985 of 988 long, 807 words; the DMA handle is `dma[26]`, not `dma[24]`; batch-end flags and `end_of_row` right; left: `wait_ch_idx` in `a14`, `top_mb` on the stack, slots 240/244 and 256/264, `bottom_mb` in `a6`, the double `mbaff`; `dsp-neon-libavc-3`: no gain; `dsp-neon-groups`: 0x808f1a00: with 0x80902de8 and `h264mp_step_output_rows`, no gain at 807 of 988; `dsp-neon-deblock-6`: 687 of 988 words, 985 long (`f1a00_bot_init_687w.c`): libavc's `PadMgr` of three fields with `&` makes 0xa10-0xb20 right, `wait_ch_idx` is in `a14`; left: one cause, `bottom_mb` and `mb_x` on the A side and `is_last_row` on the B side; `if (bottom_mb) mb_x++;` does it but is not the image's code; `dsp-neon-deblock-7`: no gain at 687; of 36 slots only `bottom_mb`, `mb_x` and `is_last_row` are wrong; without `mb_x += bottom_mb` the first is right (548 words), `mb_x` stays on the B side with every use on A; the image keeps `mb_x` in `a3` at 0x6d4-0x700; 150 forms |
| `h264mp_ipcm_mb`, 0x808f2980 (`h264mp_extend_side`) | `dsp-opus-deblock`: 33 of 342 words, all right from 0x1d0 on, load order at 0x38-0xd0 open and 0x138-0x188 follows from it; 31 instructions wrong of 272 words, which side the strides are kept on; `dsp-opus-merge-2`: the first loads cb, y, cr in the image, 2,000 joint orders; in the second `chroma_edge_stride` is kept on the B side; `dsp-opus-picture-2`: a 44-word draft of the first has all values right, `luma_width` wants `b7` and `num_mb_pair` `b8`; `dsp-neon-slots-2`: `batch_luma[1]` gives the load order but 44 words; 200 moves and orders, no gain; `dsp-neon-groups`: bit reader and CABAC files around the first, no gain; `dsp-fable-sums-2`: sums of the first, no gain; `dsp-neon-inline`: nine helpers on the first, no gain; `dsp-neon-join-3`: no gain on the first |
| `h264bp_extend_side` | 2 of 208 words, entry copies of the chroma loop swapped; 960 statement orders, 1,536 declaration orders, pragmas, indexed loops and other stride types tried, also eight more places of the output copies; 1,800 more forms; 1,560 more in `dsp-opus-deblock`; `dsp-fable-ties-2`: loop, increment and stride forms, no gain; `dsp-neon-offsets`: explicit offsets, no gain; `dsp-fable-near`: 600 statement orders and the sums, no gain |
| `h264bp_store_mbs` (0x8092fac0), `h264bp_init_output_window` | `dsp-opus-window`: 182 of 349, 10 wrong instructions: the image reads two corner pixels with `sub 1` and `ldbu *(0)`, 110 forms; `dsp-opus-window-2`: 199 of 253 with every instruction right (an initialised pointer to a two-byte struct for `counts`), order and registers open, 112 forms of Main's tail; `dsp-opus-merge-2`: 162 with 12 wrong values, and 179 with 8; `dsp-opus-conceal` on the second: `copy[0..2]` and the output lines in natural order, `whole` between `dma[]` and `lines[]`, but then a second base, 788; 25,000 forms, no gain; `dsp-neon-rest`: the first is down to 98 of 349 at the exact length with no wrong value, 0x2b0-0x570 right; left: the entry and the order of `rec_cb`/`rec_cr` at 0x1c0-0x2ac; `dsp-fable-store`: 93 for `h264bp_store_mbs`; time order of the entry loads and the seven spill slots in its README, 9,000 orders of statements and declarations: the structure of the entry is still wrong; `dsp-fable-store-2`: the 199-word draft of the second needs an older header; with today's it has 238 and is three words long; `dsp-neon-regs`: the second 194 of 253 at the exact length with today's header and `target[3]` in `OutputWindow`; the first has all spill slots and saved registers right, no gain; `dsp-neon-slots-2`: the second 189 of 253 with the headers of the tree; `dsp-neon-params`: 340 forms of the first, no gain; `dsp-neon-files-2`: the second calls only the division helpers, no gain; `dsp-fable-near`: 464 forms of the DMA targets of the first, no gain; `dsp-fable-lives`: the second: only the order of loads and stores differs, no new fact; `dsp-neon-deblock-6`: the first with no wrong instruction at 106 words (`bp_store_bag0.c`); left: the entry, where the stride takes `b5` before the picture; `dsp-neon-deblock-7`: the first: `pic_cb = pic->cb` before the chroma stride leaves no wrong instruction and the picture first (`bp_93w_pcb_bef_cs.c`, 108); left: the image spills all six entry values through `a3`, one after the other |
| `h264mp_deblock_fetch_row` | `dsp-opus-deblock`: 69 of 179 (67 in a variant), `a14` and `a15` swapped; 684 single edits, 1,008 combinations, 26,000 evolved versions; `dsp-neon-offsets`: 65, or 69 with a typed decoder parameter, where one pair, `src_y` and `chroma_edge_stride` in `a14`/`a15`, causes nearly all of it; `dsp-neon-params`: 184 forms, no gain; `dsp-fable-sums-2`: `h264mp_deblock_fetch_row`: 16 instructions off after alignment, `a14`/`a15` swapped; 4,168 orders, no gain; `dsp-neon-join`: `h264mp_deblock_fetch_row`: helpers, no gain; chroma set up after the luma DMA turns `a14`/`a15` but breaks the head |
| 0x8097f278 (`ih264d_get_mb_info_cabac_mbaff`) | `dsp-opus-main-mb-2`: 28 of 417; libavc's form of `top_mb` is the better base (48 words); `dsp-opus-decl`: 47 on that base, entry (32 words), middle (12) and last stores (3) apart, 2,000 forms; `dsp-fable-typed`: typed pointer fields, no gain; `dsp-neon-files-2`: 27 of 417 behind `h264mp_get_mbaff_neighbours`; `1 - (cur_mb_address & 1)` gives the right `and`/`sub` but is a word short; left: the `mb_x > 0` block, `b7`/`b9`, the tail; `dsp-neon-groups`: libavc's whole `ih264d_mb_utils.c` with one decoder struct (`mb_utils_unified.c` in its drafts): 28, no gain from 0x8097e9e0, whose third parameter is `unsigned short`; `dsp-fable-sums-2`: two coupled ties: `2 - left - top` in the first skip sum fixes 7 words and a move of the `top_left_avail_mask` store the 4 of the tail, each turning `a4`/`a5` and `b7`/`b8`; 3,300 entry orders keep the `and` on the A side, the image has it on B; `dsp-neon-inline`: eleven helpers, no gain; `dsp-neon-join-3`: libavc's `top_mb_ptr = left_mb_ptr = &default` with `1 - (cur_mb_address & 1)` puts the `and` on the B side, three words long |
| 0x8097e9e0 (`ih264d_get_cabac_context_mbaff`) | `dsp-opus-main-mb-2`: 65 of 550, registers and one block at 0x248-0x2b8; operand orders, 4,000 statement orders, 617 signatures and qualifiers, local types ruled out; `dsp-opus-merge-2`: 85 with 6 wrong values, `b7`/`b8` at 0x70 decided by later code, 456 forms of the head; `dsp-opus-decl`: one copy of `decoder` too many, declaration order has no effect, 360 store orders, 196 of the head; `dsp-neon-main-5`: array fields, copies and types, no gain; `dsp-neon-libavc`: the image uses three copies of `decoder` at 0x248, ours four; no gain; `dsp-neon-groups`: 0x8097e9e0: 68 of 550 in the whole file, 65 alone; four register pairs and 0x248-0x2b8; `dsp-fable-sums-2`: sums no gain; `dsp-neon-inline`: eight helpers, no gain |
| 0x809d59e0 (`ih264d_compute_bs_non_mbaff`) | draft in `dsp-opus-main-mb`: exact length, 24 other instructions, the form of the reference pointers; 700 forms of them, 15,000 of the rest; `dsp-opus-main-mb-2`: 187 of 215, 1,900 block moves without gain; `dsp-neon-main-5`: 18 other instructions, 211 long, from `ref_top1` as an offset pointer without `restrict`; `dsp-neon-libavc`: 4 other instructions at the exact length, 152 words, 0x2f0-0x35c right; left: `mb_x` in `a1`, `top_mvpred_addr` in `b8`, the load of `luma_counts` before `single_call`; `dsp-neon-libavc-3`: 2 other instructions at the exact length with the load of `luma_counts` in place (157 words), or `mb_x` and `mbxn_mb` in `a1`/`a0` (158); left: `deblk_top_mb` on the A side, `top_mvpred_addr` in `b8`; `dsp-neon-libavc-4`: another draft has `mb_y`, `decoder` and `pingpong` in place (163 words, 2 other instructions); the grid of load orders and 50 declaration orders, no gain; `dsp-neon-inline`: 156 of 215 with two other instructions, `cur_mb_fld` before `cur_mb_intra`; left: a copy of `cur_mb_type` in `b5`, and `mb_y` in `b0` against the `extu 24,24`; `dsp-neon-join-3`: 154 with one wrong instruction; left: `mb_x`/`mbxn_mb` in `a0`/`a1`, `deblk_left_mb` in `b22` for `a17` |
| 0x809cd870 (`ih264d_compute_bs_mbaff`) | `dsp-opus-main-mb-2`: 380 words for 379, about 308 differ; `dsp-opus-decl`: new port from libavc at the exact length, about 360 differ, the entry block first; stack layout in its README; 1,200 forms; `dsp-neon-main-5`: no gain; `dsp-neon-libavc`: 10 other instructions at the exact length, 286 words, frame, slots and 0x500-0x5f0 right; left: `bot_mb` in `b16` over the reference block, three predicates; `dsp-neon-libavc-3`: one other instruction at the exact length, 278 words, `bot_mb` and `top_mvpred_addr` in place: the image sets 771 under `a2`, for which `left_mv_pred` must take `a3` and `cur_mb_fld` not; `dsp-neon-libavc-4`: 600 forms of prototypes, signature, flags and blocks, no gain: `left_mv_pred` takes `a5` even with `a3` nearly free; `dsp-neon-join-3`: 276 with no wrong instruction; `left_mv_pred` still in `a5` |
| 0x8097e640 (`ih264d_get_mb_info_cabac_nonmbaff`) | draft in `dsp-neon-main-rest`: 110 of 231; ours loads `cur_mb_params` two cycles earlier, at 0x48; 336 orders of the pointers, types of `u4_mbskip`; `dsp-opus-merge-2`: 106, one `mvk 0` too many; `dsp-opus-decl`: 1,660 orders, 12 structure forms; `dsp-neon-main-5`: returns `void`, which removes the `mvk 0`: 106 with every value right; left: `mb_x` in `a17` for `a9` at 0x44 and the early load; `dsp-fable-store-2`: 10,000 declaration and statement orders, none below 106; `dsp-neon-params`: 270 forms, no gain; the last five words are padding; `dsp-neon-groups`: 0x8097e640: 101 of 232 with `return 0;`; left: `mb_x` in `a17` for `a9`, the load of `cur_mb` at 0x48; `dsp-fable-sums-2`: all operand orders agree with the image, registers only; `dsp-neon-inline`: six helpers, no gain |
| 0x80902de8, 0x808fffe0 | `dsp-opus-deblock`: 136 of 206, all instructions and the length right, order and registers open (declaration order, order in the `if` bodies, types of the key variables ruled out); the second 74 of 124 in `dsp-opus-window`, no wrong instructions: `cur_mb` is stored last but its base loaded before the buffers, 14,000 orders; `dsp-opus-merge-2`: 131, all values right, and no gain; `dsp-neon-rest`: field signedness and 160 block orders on the first, no gain; the second 69 of 124, one short, with a chained zero store; 0x9c-0x110 left, 3,100 orders; `dsp-neon-deblock-6`: the second with no wrong instruction at 123 (72 words) or at the exact length (99); 0-0x98 right in a third; no gain on the first; `dsp-neon-deblock-7`: 550 orders of the tail of the second, no gain; `cur_y` must be in `b4` at 0xa4 |
| `h264mp_cabac_init_contexts` | draft in `dsp-opus-setup`: 27 of 135, registers and one epilogue pair; 7,800 forms, prototypes, `restrict`, names, line numbers; `dsp-opus-main-mb-2`: 3,700 forms more; `dsp-neon-args`: 25 of 135 with the `int` return, epilogue right; registers of `qp`, `init_idc` and the three context pointers left; `dsp-fable-typed`: helper for the table load, six spellings of its address, no gain; `dsp-neon-groups`: h264mp_cabac_init_contexts: with the CABAC files, no gain at 25 of 135; `dsp-fable-sums-2`: sums no gain; `dsp-neon-inline`: helpers, no gain; one for the DMA copy puts `qp` in `a9` and fixes 0xe0 but is a word short (84); `dsp-neon-join-3`: the DMA helper only breaks the tail call, no gain |
| `h264mp_slice_b` | draft in `dsp-neon-main-3`, 83 of 703 at the right length, all in 0x98-0x230; `restrict` on the decoder and the picture pointer in the enclosing block matched the rest; `restrict` on one or two pointers, without `-mt` and 800 more forms no better; `dsp-opus-main-mb-2`: 900 forms more; `dsp-opus-merge-2`: with `restrict` on the slice pointer exact up to 0x1ec, then `picture_done` and the type-changed value swap `b0`/`b1` and cost one `mvkh` at 0x200, 52 forms of the condition; `dsp-opus-decl`: with `restrict` on decoder and slice only 0x15c-0x240 is wrong, 32 words, two too long; 79 forms of flags and control flow; `dsp-neon-args`: 40 of 703 at the right length with `restrict` on the slice pointer, only `b0`/`b1` for `picture_done` at 0x15c-0x230 left; about 170 forms; `dsp-fable-ties-2`: a plain `if (picture_done & slice_type_seen) picture_done = 0;` has the image's instructions but is 705 long; `b0`/`b1` left, 39 forms; `dsp-neon-files`: five neighbour files tried, no gain; `dsp-neon-groups`: with the B macroblock and motion prediction files, no gain; `dsp-fable-sums-2`: sums no gain; `dsp-neon-inline`: twelve helpers, no gain; `dsp-neon-join-3`: with plain `if` every instruction right over all 703 words but `b0`/`b1` swapped for `picture_done` at 0x15c-0x230, which adds two words (`sb_real_if.c`) |
| `h264mp_overlay_finish_slice`, `h264mp_overlay_start_slice` | `dsp-fable-small`, both in the tree: 33 of 146, `slice_type` and `load_entropy` in `a14`/`a12` swapped, load order in the direct block; 39 of 144 in the form of 0x808ec9a0, `load_slice` and `load_entropy` in `b10`/`b11` swapped, load order of the head and the third block; 30,240 orders of the head, 2,700 forms of the first. Temporaries per arm flip the pair of the second but give 79; `dsp-neon-regs`: the second 29 with every instruction right, `a10`/`a12` for `entropy` and `slice_type` left; the first 37 with every instruction right, `a13`/`a14` for `slice_type` and `load_mbaff` left; `dsp-neon-offsets`: the second 22 besides the pad, `entropy` and `decoder` in `a10`/`a11` left; the first 35, `a12`/`a14` for `load_entropy` and `slice_type` left; `dsp-neon-params`: drafts with all saved registers right have 37 for the second; no gain on the first; `dsp-fable-sums-2`: sums no gain; `dsp-neon-join`: helpers, no gain; `dsp-neon-join-3`: the first 30 with no wrong instruction and all saved registers right (`ofs_best_30w.c`), or 31 with 0-0x84 nearly right, by which of `decoder` and `slice` is `restrict`; no gain on the second |
| Main output window, 0x809062a0-0x80906d90 | top part 10 of 81 words (`margin_y` and `top` in `b8` and `b9` swapped; 840 forms, 68 `#line` values), draft outside the tree; the bottom part is 0x80906c68 (296 bytes, 59 of 75 aligned), so the gap at 0x809068e0 covers two functions; the middle part 25 of 89, registers of the B side only (32 store orders) |
| `h264mp_read_bits`, `h264bp_read_bits` | 4 of 66 each (`a3` and `a5` swapped in the last expression); 8,000 forms and 250 option sets; `dsp-opus-levers`: 5,700 more, among them all declaration orders; `dsp-fable-small-2`: the form of `h264bp_show_bits` does not help; a signed `next *= crossing & (remainder != 0)` gives the image's four instructions but another multiply (62); 36,000 forms; `dsp-fable-near`: 30 forms of the last expression, no gain |
| `h264mp_parse_sps` | draft in `dsp-opus-buffers`: 8 of 632, `a5` and `a7` swapped for `luma_stride = pic_width + 48`, order at 0x760-0x788; 50,000 forms; `dsp-opus-main-mb-2`: Baseline's statement order and forms of the cropping block did not help; `dsp-neon-args`: callee prototypes checked, no gain; `dsp-fable-ties-2`: constant types, store addresses, a local for the width, no gain; `dsp-neon-files`: whole file, also with the VUI and bit reader files, no gain; `dsp-neon-groups`: all of libavc's `ih264d_parse_headers.c` around it, no gain; `dsp-fable-sums-2`: two separate ties: `luma_stride` against `pic_width + 48` in `a7`/`a5`, and 0x76c-0x788; sums no gain; `dsp-neon-inline`: eighteen helpers and macros, no gain; `dsp-neon-join-3`: no gain |
| 0x808ebf00 (`ih264d_start_of_pic`) | `dsp-neon-conceal-2`: 196 of 674 words, one short, exact up to 0x3e4; another draft has the exact length with 2 wrong instructions (235 words). Left: `a3`/`a4` at 0x3e8, the field block at 0x494-0x558, a `nop` before the `memset` at 0x7a8, the transfer block at 0x838-0xa5c; all orders of the frame, field and transfer stores, about 450 variants; `dsp-neon-start`: signedness and array or scalar of 60 fields, no gain; `dsp-neon-facts`: all 120 orders of the transfer block, no gain; `dsp-neon-files-2`: 216 of 674 at the exact length; no callee in its file, no gain; `dsp-fable-lives`: 191 of 674, one word short, with `luma` loaded first and stored last; every saved register and slot right; the image moves the conditional load of `current.luma` into the delay slot of the bottom field branch; 480 orders |
| 0x809068e0 (DMA setup of the output window, 904 bytes), 0x80906c68 (`set_bottom_part`) | drafts in `dsp-opus-setup`: 6 of 226 (`b10`/`b11` swapped for two call targets, 10,000 forms), 4 of 74 (`a18`/`a19`, 5,000 forms, 208 type combinations); both in one file tried; `dsp-opus-main-mb-2`: 5,600 forms more; `dsp-fable-ties`: 936 statement orders and about 120 forms of the second give few different codes, none flips the pair; `dsp-fable-near`: 192 forms of the pointer sums of the first, 89 forms of the second, no gain |
| `h264mp_init_output_window` | `dsp-opus-window-2`: 382 of 426 at the exact length, 8 wrong instructions: the zero of `unknown_71` in its own register, one `extu`, tail order; `mb_height` is a local read before the batch tests; 5,000 forms; `dsp-opus-merge-2`: 345; `dsp-opus-conceal`: 13,800 forms, no gain; `dsp-neon-regs`: 346 with fewer wrong instructions; `lines[0]` before `luma_bytes[0]`; `dsp-neon-slots-2`: scalar targets and `extra_shift = 0` on the 382-word draft leave fewer wrong instructions, no gain in words; `dsp-neon-files-2`: calls only the division helpers, no gain; `dsp-fable-lives`: `unknown_71` tests the local `state`, the shift `ready->unknown_49` itself: gives the two `and`s (`mp_ow_2and.c`); left: one `mvk 113`, `dma[27]` loaded in both arms, the compare with 22; `dsp-neon-rest-3`: 372 of 426, or 382 with fewer wrong instructions: `mb_dim[0]` is `16 << mbaff`, `mb_dim[1]` is `(mbaff | is_frame) != 0`; left: 113 kept over 0x60-0x100, `a4` at 0x538-0x550 |
| 0x808f6620, 0x808f87d0 | `dsp-opus-window-2`: 91 of 333: the image stores `data + aligned` to `target` always and overwrites it in the else case, 117 forms of the block, 2,900 orders; 200 of 324, one `mvk 4` missing: which of eight call addresses are spilled and which constant sits in `a13`, each request is `size, target, count++, p++`, all 720 orders of the arena fields; `dsp-opus-merge-2`: 89 for the first, no gain on the second; `dsp-neon-rest`: 73 for the first, or 5 wrong instructions but one word shifted: the image does not load ahead of the branch at 0x10c; 198 for the second, where 0x808f821c gets two arguments; `dsp-fable-store`: the first 13 of 333 with every instruction right, `partial_nal` as one struct in Main's decoder (patch in the drafts, not tried on the image); left: the zero for `find_start` one cycle late at 0x144, the load order of `written`, `next[-1]` and `data` at 0x230; option sets, 2,000 combined forms; `dsp-fable-store-2`: the struct patch leaves the image identical; the first stays at 13; `dsp-neon-slots`: the second 153 of 324 at the exact length, all slots right; left: which four of eight call addresses stay in registers (the first four in the image), and 117 in `a13` where ours has 356; `dsp-neon-slots-2`: the second: one chained `s0 = s1 = s2 = s3 = 255` in `decoder_setup_mp.c` gives the image's split of the call addresses but is two words short (319); `dsp-neon-params`: the first stays at 13; what fits Baseline's (`consumed` first, `plen`) does not help here; `dsp-neon-files-2`: the second 153 alone, 171 behind its neighbours; `s1 = s3 = s2 = s0 = 255` chained gives the split of kept and spilled call addresses (299); `dsp-fable-near`: 768 forms of the first, no gain at 13; `dsp-fable-lives`: the second: the chained 255 does not join with the 153 draft (171, or 320 and a word long); which constant is in `a13` follows distant statements |
| `h264mp_get_frame` | `dsp-opus-init`: 5 of 300: one parallel `or`/`mvk -1` at 0x20c and the order of `external` and `unknown_14`, each right in some draft; constant types, 11 forms of the field block, inline helper, swapped branches; `dsp-neon-args`: 14 of 300 with every instruction right once `external` is stored before `unknown_14`; about 230 forms; `dsp-fable-ties-2`: as bytes of `frame` the constants load in the image's order but 73 and 80 are exchanged (17); 192 store orders; `dsp-neon-files`: indirect calls only, no gain from the whole file; `dsp-fable-sums`: 5, or 18 with every instruction right; 1,200 store orders |
| `h264mp_store_mbs` (0x80961540, `ih264d_transfer_mb_group_data` with DMA) | `dsp-opus-decl`: 430 of 645 at the exact length since `mv_words` is an `int` cut to 16 bits only for `count`; a second draft has the image's values on the stack but more wrong ones; 16 heads, 3,200 forms; `dsp-neon-main-5`: 466 words but 36 wrong values for about 186, after two errors in the motion copy; left: the image keeps `end_of_row` in `a15` and spills `luma_stride`, ours the reverse; `dsp-neon-libavc`: a draft with `luma_stride` spilled as in the image, one word too long, 512; `end_of_row` in `a11` for `a15`; `dsp-neon-libavc-3`: exact length, all seven slots right, 5 other instructions, 483 words; another draft has `decoder` in `a13` (468); left: `end_of_row` in `a15`, `dst_cr` in `b13`, `mv_inc` on the stack; `dsp-neon-libavc-4`: 447 words at the exact length with `mv_inc` on the stack; 1,200 declaration orders over all blocks; left: `end_of_row` in `a15` and `dst_y`/`chroma_stride` in each other's slot; `dsp-neon-deblock-6`: a draft with all seven slots, the B side and the set of A registers right (483 words); left: the order of `a10`-`a15`, and the unconditional store of `mv_words`; `dsp-neon-deblock-7`: three drafts with the same listing differ by scope only; left: `mv_inc` in slot 16 and `b13` free, the order of `a10`-`a15` |
| 0x8098d8a0, 0x8098fda0 | drafts in `dsp-opus-base-mb`: 6 of 136 (stores of `position.y` and `position.x` and `a7`/`a8` swapped; 17,000 orders, places and types), 85 of 147 (copy of `mb_addr` in `a8`, order of the last stores; 34,000 forms); `dsp-opus-main-mb-2`: the first is at 2 of 136, only the stores of `position.x` and `position.y` swapped, 13,000 forms; `dsp-fable-ties-2`: 2 of 136 for the first; 261 pair orders and struct copies; `dsp-fable-near`: 99 orders of the last nine stores of the first give the same 2 words |
| `aac_alg_moved` | `dsp-opus-aac-3`: 13 of 139: the zero for `used` in `b5`, not `a5`, the first state store, one order; 30,000 forms give only some 150 different codes; `dsp-fable-small-2`: before `aac_core_set_tables` the image loads the index 128 ahead of the call target; 35 forms; `dsp-fable-state`: 12 of 139 with the volatile read on the right side of the `channel_memory` statement, which moves the call address at 0x12c; `#line`, names, dead statements, parameter counts and 6,000 spellings, no gain |
| `aac_find_header` (0x809bad58) | `dsp-opus-aac-5`: 5 of 522, the loop test at 0x4c8-0x4d8; an `int` prototype fixes it but breaks the entry; 1,500 declaration orders, 900 local forms, casts, libxaac's loop shapes; `dsp-opus-aac-6`: 616 wordings of the test, 732 combinations with the store order, all 256 parameter forms; `dsp-opus-aac-7`: two causes, a register tie (can be fixed) and the operand order of the `and`, which 9,000 forms never changed; `dsp-fable-ties-2`: the comparison comes first and `!found` second (6 words, operands right); 180 forms of the test; `dsp-neon-files`: 5 in the whole file, 36 alone: its callees belong there |
| `aac_state_decode` (0x80985d40) | `dsp-opus-huffman-2`: 79 of 480 at the exact length: all four updates of `bytes_consumed` in one form, mono-to-stereo and both downmix loops as helpers; needs `unknown_28` and `input_bytes` unsigned, not tried on the image. Left: the shared zero at 0x1c-0x2c and register ties from 0x204; 6,400 forms; `dsp-neon-state`: what the helpers do is give the three loops their own counters; an `output` of `short *` breaks `aac_interface.c` without a cast, as `void *` it is worse (298); single declarations moved last, callee types; `dsp-neon-rest`: field signedness, prototypes, helper forms, no gain; `aac_work_buffers` must be in the same file (184 without); `dsp-neon-files`: types of the callees in the file, no gain; `dsp-neon-rest-3`: 70 forms, no gain at 79; all saved registers and slots are right, ten stretches of scratch registers left |
| `aac_state_start`, `aac_state_open` | `dsp-opus-aac-3`: 725 words differ, and 74 of 105. In both the image moves no work ahead of the first branch. `asm(" ");` at the start of the `if` block and a second copy of `config` give `aac_state_open` that entry (diagnosis only, not tried on `aac_state_start`); then the zero registers and the store order are left. Flags, `_nassert` and `volatile` do not have the effect. `dsp-opus-aac-5`: 276 forms of one-pass loops, control flow and `void *` parameters on `aac_state_open`; a real `while (!config->initialized)` gives its first block but leaves a loop; `dsp-opus-aac-7`: 2,500 pointer copies and `void *` parameters and 30 statements without code do not fix that entry; `dsp-neon-state`: in libxaac's order (fields read before `aac_state_clear`, tables set after the zeros) with that callee `extern` the second has the exact length, 92 of 105 with fewer wrong values; six helper shapes, `while`, `switch` and flags do not fix the entry; `dsp-neon-start`: 564 of 757 at the exact length, and 73 of 105 (unsigned status fields, two pointers, `is_adif` as `unsigned short`). Both read `config` before the stack is set up and keep it in `b4` after the copy; no flag set (50) or C form (25) does that, and the delay slot at the branch rules out `asm(" ")`; `dsp-neon-barriers`: `aac_state_start` 558 at the exact length, 400 of 605 instructions from 0x260 on right; earlier drafts had the two error returns at 0xb2c swapped; left from there: `b8`/`b5` at 0x688 and the spill slot of `types`; `dsp-neon-slots`: `aac_state_start` 553; the image keeps `&config->element_types[0]` in `b13` up to 0x734; `dsp-neon-files`: `aac_state_open` alone 73; behind `aac_state_clear` the compiler hoists the address of `aac_core_size`, which the image does not; `dsp-neon-files-2`: the first 552 of 757 behind `aac_work_buffers`; `dsp-fable-state`: on the second: the shared zero is in `a11` in the image, `b10` in ours, which moves `config` to `b11`; the image adds 128 in a register, as a local for the aligned address does, but that makes 107 words; 1,200 forms |
| `aac_read_short_spectrum` | 31 of 230 differ, only callee-saved registers; scopes, libxaac's index form, counter types, `#line` and 1,500 combinations of `void *` tried; `dsp-opus-aac-7`: copies of all three parameters fix most of the body but break the entry; `dsp-neon-facts`: 171 declaration swaps, 60 counter merges, no gain: `a11`, `a13` and `a14` rotated; `dsp-fable-state`: 240 forms of a local copy of `tables`, no gain; the image has it in `a11`, the band in `a13`, `max_sfb` in `a14` |
| `aac_apply_intensity`, `aac_read_stereo_mask` | `dsp-opus-aac-2`: 32 of 118, registers of the long-lived values, 8,000 forms; `dsp-opus-aac-6`: the second 86 of 114, register sides only, 15,000 forms; the older 15-word draft is wrong in structure; `dsp-fable-small-2`: on the second: the image saves no `b12`, `b11` holds `&stereo->used` and then the inner counter, the inner test is a signed `0 < i`; the 22-word draft has `i != 0`; best of 6,000 forms 30. Register map of the first in its README; `dsp-neon-facts`: the first 31 of 118 with every instruction from 0x48 to 0x1d4 in place; `codebooks` before `scale_factors` makes the entry right but moves a load out of the delay slot at 0xc0 (53); `dsp-neon-rest-3`: the first: 45 with nearly the whole entry right, `codebooks` before `scale_factors` as in libxaac; left: the load of `tables->decode` before `used[band]`; the second: 76 with `b12` free and the signed test, three words long |
| AAC 0x80945c80 | looks like a hand-written FFT |
| WMV9 0x807133c0, 0x8070c5c8, 0x8070c644, 0x80735328 | the constants and the tail call of the missing compiler |
| WMV9 0x80721220, 0x80721638 | only `\|\| nop 1` pads: need 0x80721300 and 0x807217c4 in the file |
| WMV9 0x80708e44, 0x80724e80, 0x80725744, 0x8070d194, 0x8070d434, 0x809132a0, 0x809147e0, 0x80701c0c, 0x80719c70, 0x807197d8, 0x8072db68, 0x80719e08, 0x8072f4cc, 0x8072dd68, 0x8071a050, 0x8070b708, 0x8070c18c, 0x8070c384, 0x8070c3f0, 0x80719af4 | registers, order or size; retry with the right compiler |
| WMA Pro 0x809e38a4, 0x800168f0 | only a `\|\| nop 1` pad, which depends on the neighbours in the file |
| WMA Pro 0x80018568, 0x80015600, 0x8001a76c, 0x800189c0, 0x800165b4, 0x8001bda0 | 4 to 9 words: registers, operand order, in the last one store order |
| WMA Pro 0x809e3c48, 0x8001b584, 0x800182a0, 0x8001834c, 0x80012c20, 0x800184c0, 0x809e37a0 | 15 to 25 words: registers |
| WMA Pro 0x80015bb4, 0x809e1a60 | the compiler regroups the 32x32 multiply |
| WMA Pro 0x800107ec, 0x80015184, 0x80018bdc | need `fn_807d5be0`, `wmapro_control` (0x80014fa0, 169 words off) and 0x80018400 (55) in the same file first |

0x808f0998-0x808f1100 in Main is hand-written: it sets the control register, pads packets and has no frame.
H.264 Baseline's kernels at 0x8092e5e0-0x8092fac0, 0x80930ae0-0x80931e20 and 0x80932f80-0x80934e00 (about 18,000 bytes) stay assembly: they put the loop branch and
the return branch in one packet, make constants in multiplier slots and store below the stack pointer without a frame, which the compiler never did. Not tried: `.sa`.

The CAVLC table readers at 0x8098dac0-0x8098ec60, the motion vector prediction at 0x8098ec60-0x8098ef40 (Baseline) and 0x8099a000-0x8099b1a0 (Main) are hand-written too.

The stock firmware's slice groups of type 5 (0x8092a520) take the direction flag the other way round than the H.264 standard.

`h264bp_process` passes `decoder->slice` to 0x80927014, which uses it as a decoder: the image does so too, the reason is not known.

Compile libavc's first version (`8d3d303`) unmodified with Main's options before drafting a function: `ih264d_fill_bs_for_extra_top_edge` and `_left_edge` (0x809cd400) and
`ih264d_assign_pic_num` (0x808fa590) match as they are, given the image's struct offsets. The image differs from libavc's structs: `pic_buffer_t` has 84 bytes, not 88; in
`dec_struct_t` the SPS is at 8, the slice at 16, the current picture at 752, the DPB manager at 896. Share of the instruction sequence that agrees for the others:

| Address | libavc function | Agrees |
|---|---|---|
| 0x808ff470 | `ih264_inter_pred_luma_copy` | 89% |
| 0x8097e9e0 | `get_cabac_context_mbaff` | 74% |
| 0x809d2e00 | `decode_temporal_direct` | 64% (frame layout, motion record offsets and the colocated lookup differ) |
| 0x8097bc04 | `parse_bmb_cabac` | 34% |
| 0x8099bc90 | `parse_islice_data_cavlc` | 34% |

Interpolation, transform, intra prediction, the edge filters, the CAVLC reader and the CABAC residual loop agree 40% or less. libxaac's first version stays below 44% for what is
left of AAC. `aac_fft` (0x80945c80) is a relative of TI's
`DSP_fft16x32`: the second loop agrees in 42 of 43 instructions with DSPLIB 3.4 (`DSP_fft16x32_sa.sa`, BSD-3-Clause), but the image's first loop does one butterfly per pass
with `pack2` and `packh2`, TI's two. DSPLIB 1.04b of 2003 is no closer: its assembly has 1,088 bytes for 896, its linear assembly and C match with none of 385 and 72 option sets. The compiler scheduled the image's (`rotl x,0` and `mvd` as moves, collapsed prologs): the source is linear assembly or C with intrinsics.

The AAC-LC decoder descends from 3GPP TS 26.411 (fixed-point aacPlus, Coding Technologies, v6.0.0 of 2005): 20 of its 127 tables are in the image, the bit buffer has the same
fields, `IcsReset` compiles to `aac_ics_init` byte for byte. It may be read, not republished: nothing of its text goes into the repo. Share of the instruction sequence that
agrees for open functions: `aac_read_stereo_mask` 93% (`CJointStereo_Read`), `aac_skip_bits` 77% (`WindBitBufferBidirectional`), `aac_noise_read` 74% (`CPns_Read`),
`aac_apply_intensity` 36%. The Huffman decoder, `aac_fft`, the state and interface functions have no counterpart there. None of its SBR
and PS tables is in the image, which has AAC-LC only.

Nothing useful for open functions: Helix, FAAD2 2.0, PacketVideo, x264-dsp, JM 7.3 to 10.2 (but the slice group map's inverted type 5 direction is JM's bug up to 9.2),
BlueZ's 2009 SBC filters. Google's libsbc is unrelated: circular buffers of 5 taps, 16-bit windows. Not compared: libhevc, TI's SPRA654 and SPRA884A.

The 3G High firmware K0133 (US) and K0377 (China) has the same DSP image as K0257. The 3G+ one (K0942) is another build
(2,845,012 bytes, 1 July 2013 against 9 December 2008, loader string 6.0182 against 6.0097.0033) without the H.264 Main decoder: no CABAC tables, none of Main's macroblock code,
and its `io-media-nvidia` has no `H264MPDEC` either. Its Baseline decoder is revision 1.41.2.19 against 1.41.2.15: 116 of 134 functions in `h264/` are the same, among them
most open ones, so it says nothing new about those. MPEG-4, AC-3, WMV9 and WMA Pro are the same; the mixer, the wrappers, SBC, DTS and the host interface are not.

`src/NvDspCodecs/h264/` and `h264mp/` files that follow Ittiam's libavc closely carry its Apache-2.0 notice, those in `aac/` that follow libxaac that one's: the AAC decoder has
its square root (with the same constants), noise generator and division, so libxaac is the first place to look for an AAC function.

`fn_8077c3e8`, 0x8077c9d8 and 0x80747680 stay assembly from the firmware file for good: they hold DTCP keys or copy them from tables.

## Which TI compiler

**nVidia's code: CGT 5.1.0.** TI gives it out after a login and an export form; `nix/toolchains.nix` (`ti-cgt-c6000`) has the address and
the hash, and the setup is in `SOURCE.md`. 5.1.11 makes the same code for the functions tried, but 118 of the 349 functions
of 5.1.0's `rts6400.lib` are in the image byte for byte, against 39 of 348 for 5.1.11 and 10 for 6.0.x.

- 6.0.7, 6.0.16, 6.0.31, 6.1.10, 6.1.23 and 7.4.24 do not match, in 78 C forms and with every option tried.
- 5.3.0 fits worse: 29 of the 352 functions of its `rts6400.lib` are in the image, and `heartbeat.c`, `codec.c` and
  `mp3dec_wrapper.c` match in 5, 12 and 1 functions against 17, 16 and 4 with 5.1.0.
- DSP/BIOS is 5.20: 43 of 136 functions of 5.20.05.34 are in the image, 14 of 5.31.09 and 12 of 5.33.05. Its stamp says CGT 5.3.0.

**The other codecs: CGT 4.32**, about 1.28 MB: the WMV9 core, WMA, WMA Pro, H.264, CAL, MPEG-4, MPEG-2, DivX, AC-3, MP3 and AAC. 23 of 33 functions
tried match, among them functions of WMA, WMA Pro, WMV9, MPEG-4, MPEG-2, H.264, CAL and AC-3, and later DivX; in the MP3 decoder only four small ones. Callers need `-ml3` (far calls);
`-o2` and `-o3` give the same code for these, and `split` in WMA needs `-mt`. Parts of the codecs are hand-written assembly. Test for a compiler:
`int f(void) { return 3; }` loads the constant in the `.D` unit (`mvk .D1 3,a4`), which 5.1.0 to 7.4.24 do not do.

- `4.32` among the flags in `layout/NvDspCodecs.functions` or `dspmatch.py --flags` selects it, e.g. `4.32 -o3 -ml3`. nVidia's files get worse with it.
- It is a Windows program and runs under `wibo`, which gives the same objects as Wine. It does not take a temporary folder with a hyphen in its path.
- Without `-ml3` a `switch` with a table gives relocation types from 0x4000 on, which `tools/ticoff.py` does not read. With it they are the usual ones.

**The WMV9 core: a 4.x version near 4.32 that we do not have.** 30 of its functions match with 4.32 and 2 of those with 5.1.0, 5.1.11 and 5.3.0. But a constant
that is one run of bits, such as `0x1fffe`, is `mvk`/`mvkh` in WMV9 (22 of 22 times) and `zero`/`set` in the other codecs (73 of 74). 4.32 makes
`set` with all 18 option sets tried, 5.1.0 to 5.3.0 make `mvk`/`mvkh`, 6.0.7 and 6.0.16 `set` again. The core also has no tail call at 0x80735328
where 4.32 makes one. Test for the right version: `void f(int *p) { p[1] = 0x1fffe; }` gives `mvk`/`mvkh` and `int f(void) { return 3; }` gives `mvk .D1`.

**The MP3 encoder comes from LAME** (LGPL): its helper tables are byte for byte in the image, and 0x809a9000-0x809a9818 is `takehiro.c` with 16-bit lines and the
tables as arguments (largest value 8191 instead of 8206). Files that follow it
carry LAME's notice, with the LGPL text in `src/NvDspCodecs/mp3enc/LICENSE`; add the notice to every new one.

**CSL** should be 4.32 too: 74 functions of `csldm642.lib` (CSL 2.31.00.16, on the CCS 3.3.83.20 disc) are in the image, its release note gives CGT 4.32 or
5.1.0 with `-mo -al -k -qq -o3 -ml3`, and 5.1.0 does not make them. Not tried with 4.32 yet.

TI's compiler, sources and libraries are under TI's licence and stay out of the repo.
