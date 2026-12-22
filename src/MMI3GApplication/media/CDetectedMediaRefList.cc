/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c __movstrSI12_i4=0x0804d180 _Z10hbListCopyI17CDetectedMediaRefEvPT_PKS1_i=0x084236c8 _ZN7CHBListI17CDetectedMediaRefEC1ERKS1_=0x08469d50 */
#include "CHBList.h"

struct CDetectedMediaRef {
    int m_device;
    int m_medium;
    int m_state;

    int equals(const CDetectedMediaRef &media) const __asm__("FUN_08f7de00");
};

template CHBList<CDetectedMediaRef>::CHBList(const CHBList &other);

int equalMedia(const CDetectedMediaRef *a, const CDetectedMediaRef *b, int n) __asm__("FUN_08469e18");
int equalMedia(const CHBList<CDetectedMediaRef> &a, const CHBList<CDetectedMediaRef> &b) __asm__("FUN_08469e90");

int equalMedia(const CDetectedMediaRef *a, const CDetectedMediaRef *b, int n)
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

int equalMedia(const CHBList<CDetectedMediaRef> &a, const CHBList<CDetectedMediaRef> &b)
{
    if (a.m_count != b.m_count)
        return 0;
    if (a.m_count == 0)
        return 1;
    return equalMedia(a.m_data, b.m_data, a.m_count);
}
