/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN8CPathRefC1EP9CNodePath=0x08e655c4 _ZN8CPathRefD1Ev=0x08e655e0 _ZN10CPathTableC1ERK8CPathRef=0x08e65898 _ZN9CNodePathC1EP16CConstituentNodePS_S2_=0x08e65d44 _ZN10CNode2PathC1EP16CConstituentNode=0x08e65ea8 */
void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileNode2Path[] __asm__("s_0986de18");

class CConstituentNode;
class CFeatureNode;

class CNodePath {
public:
    CNodePath(CConstituentNode *node, CNodePath *previous, CNodePath *next);

private:
    int m_0[8];
};

class CPathRef {
public:
    CPathRef(CNodePath *path);
    ~CPathRef();
    CPathRef &operator=(CNodePath *path) __asm__("FUN_08e65604");

private:
    CNodePath *m_path;
};

class CPathTable {
public:
    CPathTable(const CPathRef &empty);
    CPathRef &operator[](CFeatureNode *const &key) __asm__("FUN_08e65954");

private:
    int m_0[20];
};

CFeatureNode *getFeature(CConstituentNode *node) __asm__("FUN_08e65510");

class CNode2Path {
public:
    CNode2Path(CConstituentNode *node);
    void collect(CNodePath *path) __asm__("FUN_08e65d88");

private:
    CPathTable m_paths;
};

CNode2Path::CNode2Path(CConstituentNode *node) : m_paths(CPathRef(0))
{
    if (!node)
        hbAssertFailed(152, sourceFileNode2Path);
    CNodePath *path = new CNodePath(node, 0, 0);
    m_paths[getFeature(node)] = path;
    collect(path);
}
