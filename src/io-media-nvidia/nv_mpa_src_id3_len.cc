/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct NvRd {
    int d[4];
};

int fs_rd_ordered(NvRd *s, int a) throw(int) __asm__("FUN_081817c0");
void fs_bits_skip(NvRd *b, unsigned n) throw(int) __asm__("FUN_08181c40");

struct NvMpaSrc {
    char pad[0x88];
    NvRd rd;
};

unsigned nv_mpa_id3_len(NvMpaSrc *s) throw(int) __asm__("FUN_080f0320");
unsigned nv_mpa_id3_len(NvMpaSrc *s) throw(int)
{
    unsigned n;
    NvRd *rd = &s->rd;
    fs_bits_skip(rd, 1);
    n = fs_rd_ordered(rd, 7) << 21;
    fs_bits_skip(rd, 1);
    n |= fs_rd_ordered(rd, 7) << 14;
    fs_bits_skip(rd, 1);
    n |= fs_rd_ordered(rd, 7) << 7;
    fs_bits_skip(rd, 1);
    n |= fs_rd_ordered(rd, 7);
    return n;
}
