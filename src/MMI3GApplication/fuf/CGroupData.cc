/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN11CFeatureRefC1ERKS_=0x08e5e69c _ZN9SNodeDataC1ERK11CFeatureReft=0x08e6d2c8 _ZN9SNodeDataD1Ev=0x08e6d294 _ZN9SNodeDataC1ERK11CFeatureRef=0x08e6d2ec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CNodeDataListC2Ev=0x08e6d35c _ZN11CNodeValuesC1EP16CConstituentNodeRK11CFeatureRef=0x08e6db0c */
#include "CPatternType.h"

extern const char sourceFileGroupData[] __asm__("s_0986e400");
extern const unsigned short invalidNodeMark __asm__("d_0986e7e0");

class CHBTraceInfo;
extern const CHBTraceInfo nodeValueTrace __asm__("d_09d11530");
extern const CHBTraceInfo nodeCreationTrace __asm__("d_09d1153c");

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();

private:
    int m_0;
};

struct SNodeData {
    SNodeData(const CFeatureRef &value);
    SNodeData(const CFeatureRef &value, unsigned short mark);
    ~SNodeData();

    unsigned short getMark() const { return m_mark; }

    unsigned short m_mark;
    CFeatureRef m_value;
};

inline unsigned isMarkUsed(unsigned short mark)
{
    return CFufEnvironment::instance()->isMarkUsed(mark);
}

class CNodeDataList {
public:
    CNodeDataList();
    void reserve(int amount) __asm__("FUN_08e6d5ac");

protected:
    int m_count;
    int m_4[4];
};

class CNodeValues : public CNodeDataList {
public:
    CNodeValues(CConstituentNode *node, const CFeatureRef &value);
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
    CGroupData(CConstituentNode *node, const CFeatureRef &value);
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

void CNodeValues::setValue(const CFeatureRef &value)
{
    CHBTrace trace(&nodeValueTrace);
    if (isEmpty())
        append(SNodeData(value));
    if (!isMarkUsed(getLast().getMark()))
        hbAssertFailed(160, sourceFileGroupData);
    if (getLast().getMark() == CFufEnvironment::instance()->getMark()) {
        getLast().m_value = value.m_node;
    } else {
        SNodeData &last = getLast();
        if (last.m_value->slot5() || !last.m_value->isSame(value.m_node))
            append(SNodeData(value));
    }
}

CNodeValues::CNodeValues(CConstituentNode *node, const CFeatureRef &value) : m_node(node), m_24(0), m_28(0)
{
    CHBTrace trace(&nodeCreationTrace);
    reserve(CFufEnvironment::instance()->m_0[2]);
    append(SNodeData(value));
    if (value->slot13()) {
        if (!m_node)
            hbAssertFailed(75, sourceFileGroupData);
        getGroup(getOwner(m_node))->add(m_node);
    }
}
