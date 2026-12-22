/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z10hbListCopyIPvEvPT_PKS1_i=0x0805ed48 _Z10hbListCopyItEvPT_PKS0_i=0x0806234c _Z10hbListCopyIhEvPT_PKS0_i=0x08065a68 memcpy=0x08049910 */
#include "CHBList.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned n);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char textDataFile[] __asm__("s_093d2b58");
extern const char serviceBrokerRequestFile[] __asm__("s_093d3758");
extern const char logDevAdminFile[] __asm__("s_093d39a4");

template <> void hbListCopy(void **dst, void *const *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(173, textDataFile);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * sizeof(void *));
}

template <> void hbListCopy(unsigned short *dst, const unsigned short *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(131, serviceBrokerRequestFile);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * sizeof(unsigned short));
}

template <> void hbListCopy(unsigned char *dst, const unsigned char *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(103, logDevAdminFile);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n);
}
