/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _Znaj=0x0806a498 _ZdaPv=0x0806a4d4 _Z10hbListCopyIsEvPT_PKS0_i=0x08047dac _Z10hbListCopyIiEvPT_PKS0_i=0x08061ab0 _ZN7CHBListIsE7reserveEi=0x08048c00 _ZN7CHBListIsE6resizeEiRKs=0x0806529c _ZN7CHBListIsEixEi=0x08065308 _ZN7CHBListIsE6insertEiiPKs=0x08052c68 _ZN7CHBListIiE6insertEiiPKi=0x08061f44 */
#include "CHBList.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned int n);

void hbAssertFailed(int line, const char *file) __asm__("FUN_0806bc78");
extern const char sourceFileShortList[] __asm__("s_08070534");
extern const char sourceFileIntList[] __asm__("s_080719cc");

template <> void hbListCopy<short>(short *dst, const short *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(131, sourceFileShortList);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * sizeof(short));
}

template <> void hbListCopy<int>(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(173, sourceFileIntList);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * sizeof(int));
}

template void CHBList<short>::reserve(int n);
template void CHBList<short>::resize(int n, const short &fill);
template short &CHBList<short>::operator[](int i);
template void CHBList<short>::insert(int index, int n, const short *values);
template void CHBList<int>::insert(int index, int n, const int *values);
