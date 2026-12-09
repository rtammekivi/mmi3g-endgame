/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -fno-strict-aliasing */
/* asmtree-syms: __cxa_begin_catch=0x08045114 __cxa_end_catch=0x08045ab0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct CNvParseFile {
    void seek(int a, unsigned long long pos) __asm__("FUN_08182ac0");
    void skip(int n, int w) __asm__("FUN_08182c00");
    char d[0x40];
};

unsigned char nv_pf_rd_u8(CNvParseFile *f) __asm__("FUN_08181600");
unsigned nv_pf_rd_u32(CNvParseFile *f) __asm__("FUN_08181440");

struct UdfPart {
    int x[5];
    unsigned start;
};

struct UdfInfo {
    char pad[0xfc];
    UdfPart part;
};

struct CNvUdf {
    void *vptr;
    int x4;
    CNvParseFile file;
    int ReadVds(UdfInfo *info);
    int ReadFsd(unsigned sec, unsigned part, UdfInfo *info) __asm__("FUN_08180a80");
};

__asm__(".global FUN_0817fe60\n.set FUN_0817fe60, _ZN6CNvUdf7ReadVdsEP7UdfInfo");

int CNvUdf::ReadVds(UdfInfo *info)
{
    try {
        file.seek(0, 0x80000);
        if (__builtin_expect(nv_pf_rd_u8(&file) != 2, 0))
            return 0x80000046;
        file.skip(20, 0);
        unsigned loc = nv_pf_rd_u32(&file);
        unsigned i = 0;
        unsigned fsd = 0;
        int have_lvd = 0;
        int have_pd = 0;
    next:
        file.seek(0, loc << 11);
        switch (nv_pf_rd_u8(&file)) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 7:
            break;
        case 5:
            file.skip(0xbc, 0);
            { register __typeof__(info) info_h __asm__("r1") = info;
            info_h->part.start = nv_pf_rd_u32(&file);
            }
            { int z_; __asm__ volatile ("" : "=z" (z_)); }
            have_pd = 1;
            break;
        case 6:
            file.skip(0xfc, 0);
            fsd = nv_pf_rd_u32(&file);
            have_lvd = 1;
            break;
        case 8:
            return 0x80000046;
        }
        loc++;
        { int z_; __asm__ volatile ("" : "=z" (z_)); }
        i++;
        if (i > 256)
            return 0x80000046;
        if (!have_lvd)
            goto next;
        if (!have_pd)
            goto next;
        file.seek(0, (fsd + info->part.start) << 11);
        file.skip(0x194, 0);
        return ReadFsd(nv_pf_rd_u32(&file), info->part.start, info);
    } catch (int e) {
        return e;
    }
}
