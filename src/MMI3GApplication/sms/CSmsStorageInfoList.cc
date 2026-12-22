/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI15CSmsStorageInfoE6insertEiiPKS0_=0x08964d40 _Z10hbListCopyI15CSmsStorageInfoEvPT_PKS1_i=0x08834384 _ZN15CSmsStorageInfoC1Ev=0x0907b086 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHBList.h"

struct CSmsStorageInfo {
    CSmsStorageInfo();

    int m_storage;
    unsigned short m_used;
    unsigned short m_size;
};

template void CHBList<CSmsStorageInfo>::insert(int index, int n, const CSmsStorageInfo *values);
