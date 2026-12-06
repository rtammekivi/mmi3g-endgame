/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPIPodAutoplayItemC1Ev=0x0878c4c0 _ZN18CPIPodAutoplayItemaSERKS_=0x0878c53c _Z10hbListCopyI18CPIPodAutoplayItemEvPT_PKS1_i=0x0878d110 _ZN7CHBListI18CPIPodAutoplayItemE7reserveEi=0x0878d18c _ZN7CHBListI18CPIPodAutoplayItemE6resizeEiRKS0_=0x0878d25c _ZN7CHBListI18CPIPodAutoplayItemE5clearEv=0x0878d2dc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI18CPIPodAutoplayItemED2Ev=0x0878c708 */
#include "CHBList.h"
#include "CPMediaSubCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFileAutoplay[] __asm__("s_095f51cc");

struct CPIPodAutoplayItem {
    CPIPodAutoplayItem();
    CPIPodAutoplayItem &operator=(const CPIPodAutoplayItem &item);

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    CPlaylistEntry m_entry;
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileAutoplay);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CPIPodAutoplayItem>(CPIPodAutoplayItem *dst, const CPIPodAutoplayItem *src, int n);
template void CHBList<CPIPodAutoplayItem>::reserve(int n);
template void CHBList<CPIPodAutoplayItem>::resize(int n, const CPIPodAutoplayItem &fill);
template void CHBList<CPIPodAutoplayItem>::clear();
template CHBList<CPIPodAutoplayItem>::~CHBList();
