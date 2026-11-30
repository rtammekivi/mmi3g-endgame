/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 strcmp=0x08045a50 */
__asm__(".set _ZTIi, d_082a9f28");

extern "C" int strcmp(const char *a, const char *b);

struct NvRd {
    int d[4];
};

void fs_rd_bytes2(NvRd *s, char *buf, int n) throw(int) __asm__("FUN_08181200");
unsigned char fs_rd_u8(NvRd *s) throw(int) __asm__("FUN_08181600");
void fs_bits_skip(NvRd *b, unsigned n) throw(int) __asm__("FUN_08181c40");

extern const char nv_id3_tag[] __asm__("s_082af21c");

struct NvMpaSrc {
    char pad[136];
    NvRd rd;
};

unsigned nv_mpa_id3_len(NvMpaSrc *s) __asm__("FUN_080f0320");

int nv_mpa_id3_size(NvMpaSrc *s, unsigned long long *size) __asm__("FUN_080f01c0");
int nv_mpa_id3_size(NvMpaSrc *s, unsigned long long *size)
{
    *size = 0;
    try {
        char tag[4];
        fs_rd_bytes2(&s->rd, tag, 3);
        if (strcmp(tag, nv_id3_tag))
            return 1;
        unsigned char v = fs_rd_u8(&s->rd);
        if (v < 2 || v > 4)
            return 1;
        fs_bits_skip(&s->rd, 16);
        *size = nv_mpa_id3_len(s) + 10;
        return 0;
    } catch (int e) {
        return e;
    }
}
