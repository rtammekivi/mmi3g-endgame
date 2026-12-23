/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN11CFrozenNodeD1Ev=0x08e76a7c _ZN12CTraversorIdD1Ev=0x08e66464 _ZN13CTraversorSetD0Ev=0x08e77c58 _ZN14CTraversorListD1Ev=0x08e77c24 _ZN14CTraversorBaseD2Ev=0x08e77bf0 _ZTV13CTraversorSet=0x0986f0a0 */
void operator delete(void *p);

#include "CTraversorSet.h"

class CConstituentNode;
extern CConstituentNode *resumedNode __asm__("d_09a5b24c");

class CFrozenNode {
public:
    ~CFrozenNode();
};

class CFrozenMarks {
public:
    int count() const { return m_count; }
    void removeLast() __asm__("FUN_08e76ab8");
    CFrozenNode *&getLast() __asm__("FUN_08e76b08");

private:
    int m_count;
};

extern CFrozenMarks frozenMarks __asm__("d_09d117ac");
extern CFrozenMarks frozenNodes __asm__("d_09d117bc");

void clearFrozenState() __asm__("FUN_08e76c98");

void clearFrozenState()
{
    while (frozenMarks.count())
        frozenMarks.removeLast();
    while (frozenNodes.count()) {
        delete frozenNodes.getLast();
        frozenNodes.removeLast();
    }
    resumedNode = 0;
}

CTraversorSet::~CTraversorSet()
{
    for (int i = 0; i < m_ids.count(); i++)
        delete m_ids[i];
}
