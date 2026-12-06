/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z10hbListCopyI15CPIPodFolderRefEvPT_PKS1_i=0x08788d50 _ZN7CHBListI15CPIPodFolderRefE7reserveEi=0x0878af9c _ZN7CHBListI15CPIPodFolderRefE6resizeEiRKS0_=0x0878b010 _ZN7CHBListI15CPIPodFolderRefE6insertEiiPKS0_=0x08788dc0 _ZN7CHBListIyE6removeEii=0x087889a4 _ZN7CHBListI14CPIPodListItemED2Ev=0x087880d8 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14CPIPodListItemC1Ev=0x08787e3c _ZN14CPIPodListItemD1Ev=0x08787e5c _ZN14CPIPodListItemaSERKS_=0x08788d1c _Z10hbListCopyI14CPIPodListItemEvPT_PKS1_i=0x08788f80 _ZN7CHBListI14CPIPodListItemE7reserveEi=0x08788ffc _ZN7CHBListI14CPIPodListItemE6resizeEiRKS0_=0x087890c8 _Znaj=0x0807e760 _ZdaPv=0x0807e79c __movstrSI12_i4=0x0804d180 */
#include "CHBList.h"
#include "CPMediaSubCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFileListHandling[] __asm__("s_095f37e4");

struct CPIPodFolderRef {
    int m_0;
    int m_4;
    int m_8;
};

struct CPIPodListItem {
    CPIPodListItem();
    ~CPIPodListItem();
    CPIPodListItem &operator=(const CPIPodListItem &item);

    CHBString m_name;
    CPlaylistEntry m_entry;
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileListHandling);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CPIPodFolderRef>(CPIPodFolderRef *dst, const CPIPodFolderRef *src, int n);
template void CHBList<CPIPodFolderRef>::reserve(int n);
template void CHBList<CPIPodFolderRef>::resize(int n, const CPIPodFolderRef &fill);
template void CHBList<CPIPodFolderRef>::insert(int index, int n, const CPIPodFolderRef *values);
template void hbListCopy<CPIPodListItem>(CPIPodListItem *dst, const CPIPodListItem *src, int n);
template void CHBList<CPIPodListItem>::reserve(int n);
template void CHBList<CPIPodListItem>::resize(int n, const CPIPodListItem &fill);
template CHBList<CPIPodListItem>::~CHBList();
template <> void CHBList<unsigned long long>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    for (int j = first, i = last + 1; i < m_count; i++, j++)
        m_data[j] = m_data[i];
    m_count += first - last - 1;
}
