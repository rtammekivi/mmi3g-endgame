/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CGGlobeLabelIndexD1Ev=0x080624a4 _ZN16CGGlobeLabelNameD1Ev=0x0925a654 _ZdaPv=0x0807e79c _ZN17CGGlobeLabelItemsD1Ev=0x092e4958 */
class CGGlobeLabelIndex {
public:
    ~CGGlobeLabelIndex();

private:
    int m_0[4];
};

class CGGlobeLabelName {
public:
    ~CGGlobeLabelName();

private:
    int m_0[4];
};

struct SGGlobeLabelItem {
    ~SGGlobeLabelItem() {}

    int m_0[3];
    CGGlobeLabelIndex m_index;
    int m_28[2];
};

struct SGGlobeLabelEntry {
    ~SGGlobeLabelEntry() {}

    int m_0[4];
    CGGlobeLabelName m_name;
    int m_32[9];
};

class CGGlobeLabelItems {
public:
    ~CGGlobeLabelItems();

private:
    int m_0[2];
    SGGlobeLabelItem *m_items;
    int m_12[3];
    CGGlobeLabelIndex m_index;
};

void destroyEntries(SGGlobeLabelEntry *entries, int count) __asm__("FUN_092e49b4");

CGGlobeLabelItems::~CGGlobeLabelItems()
{
    delete[] m_items;
    m_items = 0;
}

void destroyEntries(SGGlobeLabelEntry *entries, int count)
{
    if (entries) {
        SGGlobeLabelEntry *entry = entries + count;
        while (entries != entry)
            (--entry)->~SGGlobeLabelEntry();
    }
}
