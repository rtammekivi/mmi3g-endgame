/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN15CPatternNodeRefC1EP12CPatternNode=0x08e66a6c _ZN15CPatternNodeRefD1Ev=0x08e668c4 _Z10hbListCopyI15CPatternNodeRefEvPT_PKS1_i=0x08e68254 _ZN7CHBListI15CPatternNodeRefE6insertEiiPKS0_=0x08e683a0 _ZN7CHBListI15CPatternNodeRefE7reserveEi=0x08e682d4 _ZN15CPatternTypeRefC1EP12CPatternType=0x08e6688c _ZN15CPatternTypeRefD1Ev=0x08e66738 _Z10hbListCopyI15CPatternTypeRefEvPT_PKS1_i=0x08e685cc _ZN7CHBListI15CPatternTypeRefE6insertEiiPKS0_=0x08e6864c _ZN7CHBListI15CPatternTypeRefE7reserveEi=0x08e688d0 _ZN15CFeatureNodeRefC1EP12CFeatureNode=0x08e5b9fc _ZN15CFeatureNodeRefD1Ev=0x08e5ba18 _Z10hbListCopyI15CFeatureNodeRefEvPT_PKS1_i=0x08e5c768 _ZN7CHBListI15CFeatureNodeRefE7reserveEi=0x08e67c3c */
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFilePatternType[] __asm__("s_0986e014");

class CPatternNode;
class CPatternType;
class CFeatureNode;

class CPatternNodeRef {
public:
    CPatternNodeRef(CPatternNode *node = 0);
    ~CPatternNodeRef();
    CPatternNodeRef &operator=(CPatternNode *node) __asm__("FUN_08e68214");
    CPatternNodeRef &operator=(const CPatternNodeRef &other) { return *this = other.m_node; }

private:
    CPatternNode *m_node;
};

class CPatternTypeRef {
public:
    CPatternTypeRef(CPatternType *type = 0);
    ~CPatternTypeRef();
    CPatternTypeRef &operator=(CPatternType *type) __asm__("FUN_08e66de0");
    CPatternTypeRef &operator=(const CPatternTypeRef &other) { return *this = other.m_type; }

private:
    CPatternType *m_type;
};

class CFeatureNodeRef {
public:
    CFeatureNodeRef(CFeatureNode *node = 0);
    ~CFeatureNodeRef();

private:
    CFeatureNode *m_node;
};

template <class T> void hbListCopy(T *to, const T *from, int n)
{
    if ((to == 0 || from == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFilePatternType);
        return;
    }
    while (n-- > 0)
        to[n] = from[n];
}

template void hbListCopy(CPatternNodeRef *to, const CPatternNodeRef *from, int n);
template void hbListCopy(CPatternTypeRef *to, const CPatternTypeRef *from, int n);
template <> void hbListCopy(CFeatureNodeRef *to, const CFeatureNodeRef *from, int n);
template void CHBList<CPatternNodeRef>::insert(int index, int n, const CPatternNodeRef *values);
template void CHBList<CPatternTypeRef>::insert(int index, int n, const CPatternTypeRef *values);
template void CHBList<CPatternNodeRef>::reserve(int n);
template void CHBList<CPatternTypeRef>::reserve(int n);
template void CHBList<CFeatureNodeRef>::reserve(int n);
