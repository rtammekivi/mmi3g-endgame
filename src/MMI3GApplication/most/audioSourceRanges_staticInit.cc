/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct SMostByteRange;

void initRange(SMostByteRange *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(void *range) __asm__("FUN_0809c4cc");

extern SMostByteRange sByteRange1 __asm__("d_09cdef80");
extern SMostByteRange sByteRange2 __asm__("d_09cdef70");
extern SMostByteRange sByteRange3 __asm__("d_09cdef60");
extern SMostByteRange sByteRange4 __asm__("d_09cdef50");

void initializeAudioSourceRanges(int initialize, int priority) __asm__("FUN_084fd3b8");

void initializeAudioSourceRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange1, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange2, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange3, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange4, 0, 2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange1);
}
