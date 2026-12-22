/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN9CDriveRefC1Ev=0x08f70374 _ZN9CDriveRefC1ERKS_=0x08f7038c _Z10hbListCopyI9CDriveRefEvPT_PKS1_i=0x0844c120 _ZN7CHBListI9CDriveRefEC1ERKS1_=0x0844c198 */
#include "CHBList.h"

struct CDriveRef {
    CDriveRef();
    CDriveRef(const CDriveRef &drive);
    ~CDriveRef();

    void *m_drive;
};

template CHBList<CDriveRef>::CHBList(const CHBList &other);
