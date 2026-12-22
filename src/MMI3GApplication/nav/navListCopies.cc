/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-optimize-sibling-calls -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZTV14CNavTrailPoint=0x09868ae0 _ZN14CNavTrailPointC1Ev=0x08e310a8 _ZTV14CNavListColumn=0x09869e74 _ZN14CNavListColumnC1Ev=0x08e3b674 _ZN7CHBListI14CNavTrailPointEC1ERKS1_=0x081df798 _ZN7CHBListI14CNavListColumnEC1ERKS1_=0x081d89b8 _Z10hbListCopyI14CNavTrailPointEvPT_PKS1_i=0x081df71c _Z10hbListCopyI14CNavListColumnEvPT_PKS1_i=0x081d8954 */
#pragma interface

typedef __SIZE_TYPE__ size_t;
void *operator new[](size_t size) throw();

#include "CHBList.h"

class CNavTrailPoint {
public:
    CNavTrailPoint();
    virtual ~CNavTrailPoint();

private:
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    unsigned short m_24;
    int m_28;
};

class CNavListColumn {
public:
    CNavListColumn();
    virtual ~CNavListColumn();

private:
    int m_4;
    int m_8;
    int m_12;
};

template CHBList<CNavTrailPoint>::CHBList(const CHBList<CNavTrailPoint> &other);
template CHBList<CNavListColumn>::CHBList(const CHBList<CNavListColumn> &other);
