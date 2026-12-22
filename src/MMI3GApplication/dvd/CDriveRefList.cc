/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN9CDriveRefC1Ev=0x08f70374 _ZN9CDriveRefC1ERKS_=0x08f7038c _Z10hbListCopyI9CDriveRefEvPT_PKS1_i=0x0844c120 _ZN7CHBListI9CDriveRefEC1ERKS1_=0x0844c198 */
#include "CHBList.h"

struct CDriveRef {
    CDriveRef();
    CDriveRef(const CDriveRef &drive);
    ~CDriveRef();
    int equals(const CDriveRef &drive) const __asm__("FUN_08f703c4");

    void *m_drive;
};

int equalDrives(const CDriveRef *a, const CDriveRef *b, int n) __asm__("FUN_0844bbac");

template CHBList<CDriveRef>::CHBList(const CHBList &other);

int equalDrives(const CDriveRef *a, const CDriveRef *b, int n)
{
    int equal = a == b;
    if (!equal) {
        int valid = (a != 0) & (b != 0);
        if (valid) {
            if (n >= 0) {
                equal = 1;
                if (n-- > 0) {
                    do {
                        equal &= -(a[n].equals(b[n]) != 0);
                    } while (n-- > 0 && equal);
                }
            }
        }
    }
    return equal;
}
