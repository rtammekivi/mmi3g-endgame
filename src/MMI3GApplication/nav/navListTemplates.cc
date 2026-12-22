/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CNavLdListItemC1Ev=0x08162f10 _ZN14CNavLdListItemaSERKS_=0x08162998 _Z10hbListCopyI14CNavLdListItemEvPT_PKS1_i=0x081633bc _ZN7CHBListI14CNavLdListItemE7reserveEi=0x08163430 _ZN7CHBListI14CNavLdListItemE6removeEii=0x08163668 _ZN17CNavLanguageEntryC1Ev=0x0816ab80 _Z10hbListCopyI17CNavLanguageEntryEvPT_PKS1_i=0x0816bbc4 _ZN7CHBListI17CNavLanguageEntryE7reserveEi=0x0816bc40 */
#include "CHBList.h"

struct CNavLdListItem {
    CNavLdListItem();
    virtual ~CNavLdListItem();
    CNavLdListItem &operator=(const CNavLdListItem &other);

    char m_data[168];
};
template void CHBList<CNavLdListItem>::reserve(int n);
template void CHBList<CNavLdListItem>::remove(int first, int last);

struct CNavLanguageEntry {
    CNavLanguageEntry();
    ~CNavLanguageEntry() {}

    int m_data[8];
};
template void CHBList<CNavLanguageEntry>::reserve(int n);
