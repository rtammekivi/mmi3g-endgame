/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI10SMediaInfoEC1ERKS1_=0x08928398 _Z10hbListCopyI10SMediaInfoEvPT_PKS1_i=0x0879dab8 _ZN10SMediaInfoC1Ev=0x089280f8 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CHBString.h"
#include "CHBList.h"

struct SMediaInfo {
    SMediaInfo();
    ~SMediaInfo();

    long long m_mediaId;
    int m_slots[2];
    int m_mediaType;
    CHBString m_name;
    CHBString m_text;
    int m_type;
};

template CHBList<SMediaInfo>::CHBList(const CHBList &other);
