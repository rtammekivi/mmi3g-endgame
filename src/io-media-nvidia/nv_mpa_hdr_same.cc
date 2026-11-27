/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvMpaHdr {
    int x0;
    unsigned w;
};

bool nv_mpa_hdr_same(NvMpaHdr *a, NvMpaHdr *b) __asm__("FUN_080f1560");
bool nv_mpa_hdr_same(NvMpaHdr *a, NvMpaHdr *b)
{
    if ((b->w & 0x1800) != (a->w & 0x1800))
        return false;
    if ((b->w & 0x6000) != (a->w & 0x6000))
        return false;
    if ((b->w & 0x300000) != (a->w & 0x300000))
        return false;
    if (((b->w & 0x3000000) == 0x3000000) != ((a->w & 0x3000000) == 0x3000000))
        return false;
    return (b->w & 0xc0000000) == (a->w & 0xc0000000);
}
