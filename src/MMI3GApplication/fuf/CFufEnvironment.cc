/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN11CFeatureRefD1Ev=0x08e5a73c _ZN8CTypeMapD1Ev=0x08e723a0 _ZN12CNodeMarkSetD1Ev=0x08e72208 _ZN15CFufEnvironmentD1Ev=0x08e723c8 */
class CFeatureRef {
public:
    ~CFeatureRef();

private:
    void *m_node;
};

class CTypeMap {
public:
    ~CTypeMap();

private:
    int m_0[9];
};

class CNodeMarkSet {
public:
    ~CNodeMarkSet();

private:
    int m_0[4];
};

class CFufEnvironment {
public:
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

CFufEnvironment::~CFufEnvironment()
{
}
