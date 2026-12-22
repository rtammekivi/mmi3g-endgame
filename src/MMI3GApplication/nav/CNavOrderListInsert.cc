/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN14SNavOrderEntryC1Ev=0x08e46bf4 _ZN14SNavOrderEntryD1Ev=0x08e46c2c _Z10hbListCopyI14SNavOrderEntryEvPT_PKS1_i=0x081e2638 _ZN7CHBListI14SNavOrderEntryE6insertEiiPKS0_=0x081e26b4 */
#include "CHBList.h"

struct SNavOrderEntry {
    SNavOrderEntry();
    ~SNavOrderEntry();

    int m_auftragsnummer;
    int m_client[3];
};

template void CHBList<SNavOrderEntry>::insert(int index, int n, const SNavOrderEntry *values);
