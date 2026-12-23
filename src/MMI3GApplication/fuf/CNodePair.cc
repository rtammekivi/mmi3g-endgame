/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c */
#include "CPatternType.h"

extern const char sourceFileNodePair[] __asm__("s_0986e3d0");

bool isPathAgainstPattern(const CFeatureRef &first, const CFeatureRef &second) __asm__("FUN_08e6c348");
bool isPathAgainstSet(const CFeatureRef &first, const CFeatureRef &second) __asm__("FUN_08e6c468");
int isPlainNode(const CConstituentNode *node) __asm__("FUN_08e6c3e4");
int isPatternNode(const CConstituentNode *node) __asm__("FUN_08e6c4c4");

bool isPathAgainstPattern(const CFeatureRef &first, const CFeatureRef &second)
{
    bool result = false;
    if ((first->slot6() && second->slot7()) || (first->slot7() && second->slot6()))
        result = true;
    return result;
}

int isPlainNode(const CConstituentNode *node)
{
    if (!node)
        hbAssertFailed(196, sourceFileNodePair);
    CFeatureEntry *entry = getFeatureEntry(node);
    int result = 0;
    CFeatureRef value = entry->m_values.getValue();
    if ((!value->slot13() && !value->slot4()) || value->slot12())
        result = 1;
    return result;
}

bool isPathAgainstSet(const CFeatureRef &first, const CFeatureRef &second)
{
    bool result = false;
    if ((first->slot6() && second->slot14()) || (first->slot14() && second->slot6()))
        result = true;
    return result;
}

int isPatternNode(const CConstituentNode *node)
{
    if (!node)
        hbAssertFailed(237, sourceFileNodePair);
    CFeatureEntry *entry = getFeatureEntry(node);
    int result = 0;
    CFeatureRef value = entry->m_values.getValue();
    if (!value->slot4() || value->slot12())
        result = 1;
    return result;
}
