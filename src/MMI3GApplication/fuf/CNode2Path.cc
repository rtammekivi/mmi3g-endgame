/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN8CPathRefC1EP9CNodePath=0x08e655c4 _ZN8CPathRefD1Ev=0x08e655e0 _ZN10CPathTableC1ERK8CPathRef=0x08e65898 _ZN9CNodePathC1EP16CConstituentNodeP8CCurNodePS_=0x08e65d44 _ZN10CArcCursorC1EP16CConstituentNode=0x08e6552c _ZN10CNode2PathC1EP16CConstituentNode=0x08e65ea8 */
void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileNode2Path[] __asm__("s_0986de18");

class CConstituentNode;
class CFeatureNode;
class CCurNode;

class CNodePath {
public:
    CNodePath(CConstituentNode *node, CCurNode *arc, CNodePath *previous);
    CConstituentNode *getNode() const __asm__("FUN_08e65596");
    void addPrevious(CNodePath *path) __asm__("FUN_08e65d24");

private:
    int m_0[8];
};

class CPathRef {
public:
    CPathRef(CNodePath *path);
    ~CPathRef();
    CPathRef &operator=(CNodePath *path) __asm__("FUN_08e65604");
    CNodePath *operator->() const { return m_path; }

private:
    CNodePath *m_path;
};

class CPathTable {
public:
    CPathTable(const CPathRef &empty);
    CPathRef &operator[](CFeatureNode *const &key) __asm__("FUN_08e65954");
    int contains(CFeatureNode *key) const { return seek(key) != 0; }

private:
    int seek(CFeatureNode *key) const __asm__("FUN_08c7bd40");

    int m_0[20];
};

struct SArcEnd {
    CCurNode *getArc() const __asm__("FUN_08e7121c");

    int m_0;
    CConstituentNode *m_node;
};

class CArcCursor {
public:
    CArcCursor(CConstituentNode *node);
    int isEnd() const __asm__("FUN_08e65540");
    const SArcEnd *get() const __asm__("FUN_08e6556c");
    void next() __asm__("FUN_08e6dcb8");

private:
    int m_0[2];
};

CFeatureNode *getFeature(CConstituentNode *node) __asm__("FUN_08e65510");

struct CPathKey {
    CPathKey(CFeatureNode *key) : m_key(key) {}
    operator CFeatureNode *const &() const { return m_key; }

    CFeatureNode *m_key;
};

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

void CNode2Path::collect(CNodePath *path)
{
    if (!path)
        hbAssertFailed(162, sourceFileNode2Path);
    for (CArcCursor cursor(path->getNode()); !cursor.isEnd(); cursor.next()) {
        CPathKey key(getFeature(cursor.get()->m_node));
        if (m_paths.contains(key)) {
            m_paths[key]->addPrevious(path);
        } else {
            CCurNode *arc = cursor.get()->getArc();
            CNodePath *next = new CNodePath(cursor.get()->m_node, arc, path);
            m_paths[key] = next;
            collect(next);
        }
    }
}
