/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN19CGGlobeTextureEntryC1Ev=0x092e8ff0 _ZN19CGGlobeTextureEntryD1Ev=0x092e1f10 _Z10hbListCopyI19CGGlobeTextureEntryEvPT_PKS1_i=0x092e93a0 _ZN7CHBListI19CGGlobeTextureEntryE6insertEiiPKS0_=0x092e941c */
#include "CHBList.h"

template <class T> void hbListCopy(T *to, const T *from, int count);

class CGGlobeTextureEntry {
public:
    CGGlobeTextureEntry();
    ~CGGlobeTextureEntry();
    CGGlobeTextureEntry &operator=(const CGGlobeTextureEntry &other) __asm__("FUN_092e9364");

private:
    int m_0[12];
};

template void CHBList<CGGlobeTextureEntry>::insert(int index, int count, const CGGlobeTextureEntry *values);
