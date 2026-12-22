/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN15CBTServiceClassC1Ev=0x08f6d184 _Z10hbListCopyI15CBTServiceClassEvPT_PKS1_i=0x08f6d948 _ZN7CHBListI15CBTServiceClassEC1ERKS1_=0x08f6d9c4 _ZN7CHBListI15CBTServiceClassE7reserveEi=0x08f6dacc _ZN7CHBListI15CBTServiceClassE6resizeEiRKS0_=0x08f6db8c _ZN7CHBListI15CBTServiceClassEixEi=0x08f6de98 */
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFile[] __asm__("s_09931190");

struct CBTServiceClass {
    CBTServiceClass();
    ~CBTServiceClass() {}
    int m_status;
    int m_id;
    bool m_available;
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CBTServiceClass>(CBTServiceClass *dst, const CBTServiceClass *src, int n);
template CHBList<CBTServiceClass>::CHBList(const CHBList<CBTServiceClass> &other);
template void CHBList<CBTServiceClass>::resize(int n, const CBTServiceClass &fill);
