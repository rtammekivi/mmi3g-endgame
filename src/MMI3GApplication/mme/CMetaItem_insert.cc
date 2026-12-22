/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 _ZN9CMetaItemC1Ev=0x08f940b4 _Z10hbListCopyI9CMetaItemEvPT_PKS1_i=0x083f0fd8 _ZN7CHBListI9CMetaItemE6insertEiiPKS0_=0x08f94324 */
#include "CHBString.h"
#include "CHBList.h"

struct CMetaItem {
    CMetaItem();
    CMetaItem &operator=(const CMetaItem &other) __asm__("FUN_08f94230");

    unsigned m_id;
    int m_type;
    CHBString m_val;
    long long m_number;
};

template void CHBList<CMetaItem>::insert(int index, int n, const CMetaItem *values);
