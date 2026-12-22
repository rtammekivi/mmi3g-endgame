/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN7CHBListI13CNavValueItemEC1ERKS1_=0x08101798 _ZN13CNavValueItemC1Ev=0x0833a9e0 _ZN13CNavValueItemC1ERKS_=0x0833aa28 _Z10hbListCopyI13CNavValueItemEvPT_PKS1_i=0x0810171c _ZN7CHBListI14CTmcSourceItemEC1ERKS1_=0x080dd2d4 _ZN14CTmcSourceItemC1Ev=0x080f7fb2 _Z10hbListCopyI14CTmcSourceItemEvPT_PKS1_i=0x080d3c14 */
#include "CHBList.h"

class CNavValueItem {
public:
    CNavValueItem();
    CNavValueItem(const CNavValueItem &other);

private:
    int m_0[13];
};

template CHBList<CNavValueItem>::CHBList(const CHBList &other);

class CTmcSourceItem {
public:
    CTmcSourceItem();

private:
    int m_0[5];
};

template CHBList<CTmcSourceItem>::CHBList(const CHBList &other);
