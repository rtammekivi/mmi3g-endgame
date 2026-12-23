/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN12CFeaturePathC1ERK12CFeatureListt=0x08e780ac _ZN12CFeaturePathC1ERK12CFeatureList=0x08e7807c _ZN12CFeaturePathD1Ev=0x08e6e154 */
extern const unsigned short invalidNodeMark __asm__("d_0986e7e0");

class CFeatureNode;

class CFeatureList {
public:
    int append(CFeatureNode *node) __asm__("FUN_08e6c818");
    void append(int first, int last) __asm__("FUN_08e77fd0");

private:
    int m_0[4];
};

class CFeaturePath {
public:
    CFeaturePath(const CFeatureList &features, unsigned short mark);
    CFeaturePath(const CFeatureList &features);
    ~CFeaturePath();

private:
    int m_0[3];
};

struct SFeatureMark {
    unsigned short m_mark;
    int m_node;
};

class CNodeMarks {
public:
    unsigned isUsed(unsigned short mark) const __asm__("FUN_08e7234c");
};

struct SFeatureEnvironment {
    static SFeatureEnvironment *instance() __asm__("FUN_08e72610");

    int m_0[3];
    int m_hashSize;
    int m_16[3];
    CNodeMarks m_marks;
};

class CFeatureIndex {
public:
    void addDefault() __asm__("FUN_08e786dc");
    void reset(int amount) __asm__("FUN_08e78748");
    void add(const CFeaturePath &path) __asm__("FUN_08e784fc");
    void clear() __asm__("FUN_08e780d0");
    void resize(int size) __asm__("FUN_08e781b4");
    CFeatureNode *createNode() __asm__("FUN_08e78518");
    void removeLast() __asm__("FUN_08e780f0");
    SFeatureMark &getLast() __asm__("FUN_08e78378");
    void checkSize() __asm__("FUN_08e78304");

private:
    bool isEmpty() const { return m_count == 0; }
    unsigned isLastUsed()
    {
        SFeatureMark &last = getLast();
        return SFeatureEnvironment::instance()->m_marks.isUsed(last.m_mark);
    }

    int m_count;
    int m_4[5];
    CFeatureList m_features;
};

void CFeatureIndex::addDefault()
{
    m_features.append(createNode());
    checkSize();
    add(CFeaturePath(m_features, invalidNodeMark));
}

void CFeatureIndex::reset(int amount)
{
    clear();
    m_features.append(amount, amount);
    resize(SFeatureEnvironment::instance()->m_hashSize);
    add(CFeaturePath(m_features));
}

CFeatureNode *CFeatureIndex::createNode()
{
    while (!isEmpty() && !isLastUsed())
        removeLast();
    if (isEmpty())
        add(CFeaturePath(m_features));
    return (CFeatureNode *)&getLast().m_node;
}
