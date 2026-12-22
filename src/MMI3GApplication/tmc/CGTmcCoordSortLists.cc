/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN14CGTmcCoordSortC1Ev=0x08d63b78 _ZN13CTmcStorageIdC1Ev=0x080f8fd4 _Z10hbListCopyI14CGTmcCoordSortEvPT_PKS1_i=0x08d629f8 _Z10hbListCopyI13CTmcStorageIdEvPT_PKS1_i=0x08d62e58 _ZN7CHBListI14CGTmcCoordSortE6insertEiiPKS0_=0x08d63614 _ZN7CHBListI13CTmcStorageIdE6insertEiiPKS0_=0x08d63434 _ZN7CHBListI14CGTmcCoordSortE6removeEii=0x08d62d74 _ZN7CHBListI13CTmcStorageIdE6removeEii=0x08d62dec _ZN7CHBListI15STmcRadiusEntryE6removeEii=0x08d64824 */
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_0983c620");

class CGTmcCoordSort {
public:
    CGTmcCoordSort();

private:
    int m_data[5];
};

class CTmcStorageId {
public:
    CTmcStorageId();
    virtual ~CTmcStorageId();

private:
    int m_storageId;
    int m_index;
};

struct STmcRadiusEntry {
    int m_storageId;
    int m_isInside;
};

template <> void hbListCopy(CGTmcCoordSort *dst, const CGTmcCoordSort *src, int n);

template <> void hbListCopy(CTmcStorageId *dst, const CTmcStorageId *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, s_file);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void CHBList<CGTmcCoordSort>::insert(int index, int n, const CGTmcCoordSort *values);
template void CHBList<CTmcStorageId>::insert(int index, int n, const CTmcStorageId *values);
template void CHBList<CGTmcCoordSort>::remove(int first, int last);
template void CHBList<CTmcStorageId>::remove(int first, int last);
template void CHBList<STmcRadiusEntry>::remove(int first, int last);
