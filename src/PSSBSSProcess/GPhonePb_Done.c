/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhonePb {
    char pad00[0x14];
    char job[0x34 - 0x14];
};

unsigned char GPhoneJob_Done(void *j) __asm__("FUN_081673c4");

int GPhonePb_Done(struct GPhonePb *p) __asm__("FUN_081a39e0");

int GPhonePb_Done(struct GPhonePb *p)
{
    return GPhoneJob_Done(p->job);
}
