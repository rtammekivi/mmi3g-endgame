/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN16CFeatureSequenceC1Ev=0x08e5c2f8 _ZN16CFeatureSequenceD1Ev=0x08e5cb9c _ZN15CFeaturePointerC1ERK16CFeatureSequence=0x08e5c164 _ZN15CFeaturePointerD1Ev=0x08e5c180 */
#include "CPatternType.h"

extern const char sourceFileCsetType[] __asm__("s_0986e258");

class CFeatureCollection {
private:
    int m_0[5];
};

class CFeatureSequence {
public:
    CFeatureSequence();
    ~CFeatureSequence();

    int m_0;
    int m_references;
    int m_8[2];
    CFeatureCollection m_features;
};

class CFeaturePointer {
public:
    CFeaturePointer(const CFeatureSequence &sequence);
    ~CFeaturePointer();

private:
    const CFeatureSequence *m_sequence;
};

class CConstituentSetType {
public:
    int isAccepted(const CConstituentNode *node) const __asm__("FUN_08e6b91c");
    void collect(CFeatureCollection &features, const CFeatureCollection &source) const __asm__("FUN_08e6b864");

private:
    int m_0[5];
    CFeatureCollection m_features;
};

int isSetKnown(const CConstituentNode *node, const CHBString *set, const CFeaturePointer &features) __asm__("FUN_08e64aec");

int CConstituentSetType::isAccepted(const CConstituentNode *node) const
{
    if (!node)
        hbAssertFailed(428, sourceFileCsetType);
    CFeatureSequence sequence;
    sequence.m_references++;
    collect(sequence.m_features, m_features);
    return isSetKnown(node, constituentSetName, CFeaturePointer(sequence));
}
