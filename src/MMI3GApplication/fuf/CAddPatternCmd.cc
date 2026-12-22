/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11SPathCursorC1EPK10CPathTable=0x08e66448 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

extern const char sourceFileAddPattern[] __asm__("s_0986dc08");
extern const char textPatternPrefix[] __asm__("d_0986dbfc");
extern const char textPatternSeparator[] __asm__("d_0986dc00");
extern const char textPatternSuffix[] __asm__("d_0986dc04");
extern const char textPairPrefix[] __asm__("d_0986dcd8");
extern const char textPairSeparator[] __asm__("d_0986dcdc");
extern const char textPairSuffix[] __asm__("d_0986dce0");

extern const CHBString *patternSetName __asm__("d_09d115a4");

class CFufDescribable {
public:
    virtual ~CFufDescribable();
    virtual CHBString describe() const = 0;
};

class CPathCursor;

class CPathTable {
public:
    int count() const { return m_count; }

private:
    int m_count;
};

struct SPathCursor {
    SPathCursor(const CPathTable *table);
    bool atEnd() const { return m_position == m_table->count(); }
    void next()
    {
        m_position++;
        skipEmpty();
    }
    CConstituentNode *get() const __asm__("FUN_08e648b4");
    void skipEmpty() __asm__("FUN_08e66410");

    const CPathTable *m_table;
    int m_position;
};

class CPatternHead {
public:
    virtual ~CPatternHead();
};

class CNodeStructure {
public:
    virtual ~CNodeStructure();
};

class CPatternNode : public CPatternHead, public CNodeStructure {
public:
    const CPathTable *getPaths() const { return &m_paths; }

private:
    int m_8[6];
    CPathTable m_paths;
};

class CPatternNodeRef {
public:
    CPatternNode *get() const { return m_node; }

private:
    CPatternNode *m_node;
};

SPathCursor getFirstPath(const CPatternNode *node) __asm__("FUN_08e64784");
CHBString &appendNode(CHBString &text, const CNodeStructure *node) __asm__("FUN_08e625f0");

inline CHBString &appendNode(CHBString &text, const CPatternNodeRef &node)
{
    return appendNode(text, node.get());
}

class CGraphBuilder {
public:
    int add(CConstituentNode *node) __asm__("FUN_08e6a5cc");
};

class CAddPatternCmd {
public:
    virtual ~CAddPatternCmd();
    virtual CHBString describe() const __asm__("FUN_08e647d4");
    virtual int execute(CGraphBuilder *builder) __asm__("FUN_08e648d4");

private:
    const CPatternNodeRef *m_node;
};

class CAddPairCmd {
public:
    virtual ~CAddPairCmd();
    virtual CHBString describe() const __asm__("FUN_08e64d84");

private:
    const CHBString *m_name;
    const CFufDescribable *m_value;
};

CHBString CAddPatternCmd::describe() const
{
    CHBString text(textPatternPrefix);
    return appendNode(text.append(*patternSetName).append(textPatternSeparator), *m_node).append(textPatternSuffix);
}

int CAddPatternCmd::execute(CGraphBuilder *builder)
{
    if (!m_node->get() || !builder)
        hbAssertFailed(48, sourceFileAddPattern);
    const CPatternNode *node = m_node->get();
    int result = 1;
    for (SPathCursor path = getFirstPath(node); !path.atEnd() && result; path.next())
        result = builder->add(path.get());
    return result;
}

CHBString CAddPairCmd::describe() const
{
    CHBString text(textPairPrefix);
    return text.append(*m_name).append(textPairSeparator).append(m_value->describe()).append(textPairSuffix);
}

SPathCursor getFirstPath(const CPatternNode *node)
{
    return SPathCursor(node->getPaths());
}
