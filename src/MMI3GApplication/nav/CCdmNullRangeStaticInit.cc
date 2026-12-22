/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CCdmRange;

void constructNullRange(CCdmRange *range) __asm__("FUN_08236c02");
void destroyNullRange(CCdmRange *range) __asm__("FUN_08236bf4");

extern long long sharedCount __asm__("d_09bdeb30");
extern CCdmRange nullRange1 __asm__("d_09bdeb38");

void staticInitCdmNullRange(int initialize, int priority) __asm__("FUN_08236c18");

void staticInitCdmNullRange(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++sharedCount == 1) {
            constructNullRange(&nullRange1);
        }
    if (int now = priority == 0xffff && initialize == 0)
        if (--sharedCount == 0) {
            destroyNullRange(&nullRange1);
        }
}
