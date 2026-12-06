/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN19CPIPodSkipFolderRefC1Ev=0x087b5a34 _ZN19CPIPodSkipFolderRefD1Ev=0x087b5a54 _ZN19CPIPodSkipFolderRefaSERKS_=0x087b5b08 _Z10hbListCopyI19CPIPodSkipFolderRefEvPT_PKS1_i=0x087b6190 _ZN7CHBListI19CPIPodSkipFolderRefE7reserveEi=0x087b620c _ZN7CHBListI19CPIPodSkipFolderRefE6resizeEiRKS0_=0x087b62dc _ZN7CHBListI19CPIPodSkipFolderRefE6insertEiiPKS0_=0x087b658c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHBList.h"
#include "CPMediaSubCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFileSkipFolder[] __asm__("s_0960d804");

struct CPIPodSkipFolderRef {
    CPIPodSkipFolderRef();
    ~CPIPodSkipFolderRef();
    CPIPodSkipFolderRef &operator=(const CPIPodSkipFolderRef &ref);

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    CHBString m_name;
    CPlaylistEntry m_entry;
    int m_48;
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileSkipFolder);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CPIPodSkipFolderRef>(CPIPodSkipFolderRef *dst, const CPIPodSkipFolderRef *src, int n);
template void CHBList<CPIPodSkipFolderRef>::reserve(int n);
template void CHBList<CPIPodSkipFolderRef>::resize(int n, const CPIPodSkipFolderRef &fill);
template void CHBList<CPIPodSkipFolderRef>::insert(int index, int n, const CPIPodSkipFolderRef *values);
