/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _ZN8CTypeMapC1Ev=0x08e72488 _ZN12CNodeMarkSetC1Ei=0x08e722cc _ZN8CTopTypeC1Ev=0x08e743b0 _ZN11CBottomTypeC1Ev=0x08e746a0 _ZN8CAnyTypeC1Ev=0x08e7575c _ZN9CNoneTypeC1Ev=0x08e74fac _ZN10CNamedTypeC1EPK9CHBString=0x08e74bc0 _ZN15CFufEnvironmentC1Ev=0x08e724dc _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN8CTypeMapD1Ev=0x08e723a0 _ZN12CNodeMarkSetD1Ev=0x08e72208 _ZN15CFufEnvironmentD1Ev=0x08e723c8 */
void *operator new(unsigned size) throw();

class CFeatureNode;

class CFeatureRef {
public:
    CFeatureRef(CFeatureNode *node = 0);
    CFeatureRef &operator=(CFeatureNode *node) __asm__("FUN_08e62ff0");
    ~CFeatureRef();

private:
    void *m_node;
};

class CTypeMap {
public:
    CTypeMap();
    ~CTypeMap();

private:
    int m_0[9];
};

class CNodeMarkSet {
public:
    CNodeMarkSet(int size);
    ~CNodeMarkSet();

private:
    int m_0[4];
};

class CHBString;

extern const CHBString *anyTypeName __asm__("d_09d115dc");
extern const CHBString *noneTypeName __asm__("d_09d115d8");

class CFeatureNode {
private:
    int m_0[4];
};

class CTopType : public CFeatureNode {
public:
    CTopType();
};

class CBottomType : public CFeatureNode {
public:
    CBottomType();
};

class CAnyType : public CFeatureNode {
public:
    CAnyType();
};

class CNoneType : public CFeatureNode {
public:
    CNoneType();
};

class CNamedType : public CFeatureNode {
public:
    CNamedType(const CHBString *name);
};

class CFufEnvironment {
public:
    CFufEnvironment();
    void initialize() __asm__("FUN_08e7249c");
    ~CFufEnvironment();

private:
    int m_0[7];
    CNodeMarkSet m_marks;
    CTypeMap m_types;
    CFeatureRef m_top;
    CFeatureRef m_bottom;
    CFeatureRef m_any;
    CFeatureRef m_none;
    CFeatureRef m_basic[2];
};

CFufEnvironment::CFufEnvironment()
    : m_marks(0), m_top(new CTopType), m_bottom(new CBottomType), m_any(new CAnyType), m_none(new CNoneType)
{
    m_basic[0] = new CNamedType(anyTypeName);
    m_basic[1] = new CNamedType(noneTypeName);
    initialize();
}

CFufEnvironment::~CFufEnvironment()
{
}
