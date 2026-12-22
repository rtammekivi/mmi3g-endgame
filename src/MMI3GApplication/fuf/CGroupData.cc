/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c _ZN9SNodeDataC1ERK11CFeatureReft=0x08e6d2c8 _ZN9SNodeDataD1Ev=0x08e6d294 */
#include "CPatternType.h"

extern const char sourceFileGroupData[] __asm__("s_0986e400");
extern const unsigned short invalidNodeMark __asm__("d_0986e7e0");

struct SNodeData {
    SNodeData(const CFeatureRef &value, unsigned short mark);
    ~SNodeData();

    unsigned short m_mark;
    CFeatureRef m_value;
};

class CNodeValues {
public:
    CFeatureRef getValue() __asm__("FUN_08e6d474");
    void removeLast() __asm__("FUN_08e6d37c");
    SNodeData &getLast() __asm__("FUN_08e6d45c");
    bool isEmpty() const { return m_count == 0; }
    unsigned isLastUsed()
    {
        SNodeData &last = getLast();
        return CFufEnvironment::instance()->isMarkUsed(last.m_mark);
    }
    void clear() __asm__("FUN_08e6d6fc");
    void append(const SNodeData &data) __asm__("FUN_08e6d8d8");
    void setValue(const CFeatureRef &value) __asm__("FUN_08e6d8f4");

protected:
    int m_count;
    int m_4[4];
    CConstituentNode *m_node;
    int m_24;
    int m_28;
};

class CConstituentGroup {
public:
    CConstituentNode *getRoot() __asm__("FUN_08e5ec3e");
    void add(CConstituentNode *node) __asm__("FUN_08e70e98");
};

CConstituentNode *getOwner(CConstituentNode *node) __asm__("FUN_08e5ec64");
CConstituentGroup *getGroup(CConstituentNode *node) __asm__("FUN_08e5ec3e");

class CGroupData : public CNodeValues {
public:
    void assign(const CFeatureRef &value) __asm__("FUN_08e6da08");
    CFeatureRef freeze() __asm__("FUN_08e6da88");
};

CFeatureRef CNodeValues::getValue()
{
    while (!isEmpty() && !isLastUsed())
        removeLast();
    if (isEmpty())
        return CFeatureRef(0);
    return getLast().m_value;
}

void CGroupData::assign(const CFeatureRef &value)
{
    CFeatureRef old = getValue();
    if (value->slot13() && (!old.m_node || !old->slot13()))
        getGroup(getOwner(m_node))->add(m_node);
    setValue(value);
}

CFeatureRef CGroupData::freeze()
{
    if (m_24)
        hbAssertFailed(98, sourceFileGroupData);
    m_28 = 0;
    CFeatureRef value = getValue();
    if (value.m_node) {
        clear();
        append(SNodeData(value, invalidNodeMark));
    }
    return value;
}
