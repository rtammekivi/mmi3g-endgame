/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CNavCountryKeyC1Ev=0x08d66f40 _ZN14CNavCountryKeyC1ERKS_=0x08d66f56 _Z10hbListCopyI14CNavCountryKeyEvPT_PKS1_i=0x08166c54 _ZN7CHBListI14CNavCountryKeyEC1ERKS1_=0x08166cd0 */
#include "CHBList.h"

struct CNavCountryKey {
    CNavCountryKey();
    CNavCountryKey(const CNavCountryKey &other);

    int m_data[3];
};
template CHBList<CNavCountryKey>::CHBList(const CHBList &other);
