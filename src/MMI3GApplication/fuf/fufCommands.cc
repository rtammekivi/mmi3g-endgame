/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CFufPathC1EPK16CConstituentNode=0x08e71cc0 _ZN8CFufPathD1Ev=0x08e64414 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

extern const char sourceFileEnterSubgraph[] __asm__("s_0986db44");
extern const char textEnterPrefix[] __asm__("d_0986db60");
extern const char textEnterSuffix[] __asm__("d_0986db64");
extern const char textNamePrefix[] __asm__("d_0986dbb8");
extern const char textNameSuffix[] __asm__("d_0986dbbc");
extern const char textAddTypePrefix[] __asm__("d_0986dc90");
extern const char textAddTypeSeparator[] __asm__("d_0986dc94");
extern const char textAddTypeSuffix[] __asm__("d_0986dc98");
extern const char textAddPrefix[] __asm__("d_0986dd6c");
extern const char textAddSeparator[] __asm__("d_0986dd70");
extern const char textAddSuffix[] __asm__("d_0986dd74");

extern const CHBString *constituentSetName __asm__("d_09d115ac");

class CFufDescribable {
public:
    virtual ~CFufDescribable();
    virtual CHBString describe() const = 0;
};

class CFufPath : public CFufDescribable {
public:
    CFufPath(const CConstituentNode *node);
    virtual ~CFufPath();
    virtual CHBString describe() const;

private:
    int m_4[7];
};

CHBString &appendObject(CHBString &text, const CFufDescribable &object) __asm__("FUN_08e64390");
CHBString &appendNode(CHBString &text, const CConstituentNode *node) __asm__("FUN_08e625f0");

class CGraphTraversor {
public:
    virtual ~CGraphTraversor();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void enter(const CConstituentNode *path);
};

class CEnterSubgraphCmdPath {
public:
    virtual ~CEnterSubgraphCmdPath();
    virtual int execute(CGraphTraversor *traversor) __asm__("FUN_08e643cc");
    virtual CHBString describe() const __asm__("FUN_08e64448");

private:
    const CConstituentNode *m_path;
};

class CNamedPatternCmd {
public:
    virtual ~CNamedPatternCmd();
    virtual CHBString describe() const __asm__("FUN_08e64608");

private:
    const CHBString *m_name;
};

class CAddSetPatternCmd {
public:
    virtual ~CAddSetPatternCmd();
    virtual CHBString describe() const __asm__("FUN_08e64ba4");

private:
    const CConstituentNode *m_node;
};

class CAddNamedPatternCmd {
public:
    virtual ~CAddNamedPatternCmd();
    virtual CHBString describe() const __asm__("FUN_08e650f4");

private:
    const CHBString *m_name;
    const CConstituentNode *m_node;
};

CHBString &appendObject(CHBString &text, const CFufDescribable &object)
{
    return text.append(object.describe());
}

int CEnterSubgraphCmdPath::execute(CGraphTraversor *traversor)
{
    if (!traversor)
        hbAssertFailed(37, sourceFileEnterSubgraph);
    traversor->enter(m_path);
    return 1;
}

CHBString CEnterSubgraphCmdPath::describe() const
{
    CHBString text(textEnterPrefix);
    return appendObject(text, CFufPath(m_path)).append(textEnterSuffix);
}

CHBString CNamedPatternCmd::describe() const
{
    CHBString text(textNamePrefix);
    return text + *m_name + CHBString(textNameSuffix);
}

CHBString CAddSetPatternCmd::describe() const
{
    CHBString text(textAddTypePrefix);
    return appendNode(text.append(*constituentSetName).append(textAddTypeSeparator), m_node).append(textAddTypeSuffix);
}

CHBString CAddNamedPatternCmd::describe() const
{
    CHBString text(textAddPrefix);
    return appendNode(text.append(*m_name).append(textAddSeparator), m_node).append(textAddSuffix);
}
