/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN17CNavSignPostEntryC1Ev=0x08e34614 _ZN8CNavLaneC1Ev=0x08e3c57c _Z10hbListCopyI17CNavSignPostEntryEvPT_PKS1_i=0x08e2b41c _ZN7CHBListI17CNavSignPostEntryE7reserveEi=0x08e2b498 _Z10hbListCopyI8CNavLaneEvPT_PKS1_i=0x081d0600 _ZN7CHBListI8CNavLaneE7reserveEi=0x08e2b6e0 */
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char routeGuidanceFile[] __asm__("s_09866b20");

class CNavSignPostEntry {
public:
    CNavSignPostEntry();
    virtual ~CNavSignPostEntry();
    CNavSignPostEntry &operator=(const CNavSignPostEntry &other) __asm__("FUN_08e2b380");

private:
    int m_4;
    const char *m_text;
};

class CNavLane {
public:
    CNavLane();
    virtual ~CNavLane();

private:
    int m_4[7];
};

template <> void hbListCopy(CNavSignPostEntry *to, const CNavSignPostEntry *from, int count)
{
    if ((to == 0 || from == 0 || count < 0) != 0) {
        hbAssertFailed(51, routeGuidanceFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template void CHBList<CNavSignPostEntry>::reserve(int n);
template void CHBList<CNavLane>::reserve(int n);
