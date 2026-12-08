/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct NvPsParser {
    char x0[0x60];
    int cur;
    char x64[0xbc];
    unsigned code;
};

int nv_ps_stream_sync(NvPsParser *p) __asm__("FUN_081255c0");
int nv_ps_parse_pes(NvPsParser *p, int priv) __asm__("FUN_08129120");
void nv_ps_stream_skip(NvPsParser *p) __asm__("FUN_081260a0");

int nv_ps_parse_cur(NvPsParser *p) __asm__("FUN_081263e0");
int nv_ps_parse_cur(NvPsParser *p)
{
__asm__ volatile ("");
    for (;;) {
        int r = nv_ps_stream_sync(p);
        if (!NV_SUCCEEDED(r))
            return r;
        unsigned code = p->code;
        if (code == 0x1ba)
            return r;
        if (code == 0x1b9)
            return r;
        switch (code & 0xff) {
        case 0xbd:
        case 0xc0: case 0xc1: case 0xc2: case 0xc3: case 0xc4: case 0xc5: case 0xc6: case 0xc7:
        case 0xd0: case 0xd1: case 0xd2: case 0xd3: case 0xd4: case 0xd5: case 0xd6: case 0xd7:
        case 0xe0:
            r = nv_ps_parse_pes(p, 0);
            break;
        case 0xbc:
        case 0xbe:
        case 0xbf:
        case 0xf0:
        case 0xf1:
        case 0xff:
            r = nv_ps_parse_pes(p, 1);
            break;
        default:
            goto count;
        }
        if (r == (int)0x80000013)
            continue;
        if (NV_SUCCEEDED(r)) {
            nv_ps_stream_skip(p);
            continue;
        }
    count:
        p->cur++;
    }
}
