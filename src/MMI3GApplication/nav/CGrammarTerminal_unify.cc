/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CFeatureNodeRefC1EP16CGrammarTerminal=0x08e5ac24 _ZN15CFeatureNodeRefD1Ev=0x08e5a73c _ZN16CGrammarTerminal5unifyERK15CFeatureNodeRef=0x08e73d2c */
class CGrammarSymbol;
class CGrammarTerminal;

class CFeatureNodeRef {
public:
    CFeatureNodeRef(CGrammarTerminal *node);
    ~CFeatureNodeRef();
    CGrammarTerminal *operator->() const { return m_node; }

private:
    CGrammarTerminal *m_node;
};

class CGrammarTerminal {
public:
    CFeatureNodeRef unify(const CFeatureNodeRef &other);

    int m_0[3];
    CGrammarSymbol *m_symbol;
};

CFeatureNodeRef CGrammarTerminal::unify(const CFeatureNodeRef &other)
{
    if (m_symbol != other->m_symbol)
        return CFeatureNodeRef(0);
    return CFeatureNodeRef(this);
}
