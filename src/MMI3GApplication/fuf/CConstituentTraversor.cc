/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN8CUnifierC1EP16CConstituentNodeS1_=0x08e61218 */
void *operator new(unsigned size) throw();

class CConstituentNode;

class CUnifier {
public:
    CUnifier(CConstituentNode *root, CConstituentNode *node);

private:
    int m_0[9];
};

void visitRoot(CConstituentNode *root, CConstituentNode *node) __asm__("FUN_08e5e81c");

struct STraversal {
    CConstituentNode *m_node;
    CUnifier *m_unifier;
};

class CConstituentTraversor {
public:
    int start(CConstituentNode *path, CConstituentNode *node, CConstituentNode *first) __asm__("FUN_08e60598");
    int isVisited(CConstituentNode *path) __asm__("FUN_08e5f000");
    int resume() __asm__("FUN_08e604ac");

private:
    CConstituentNode *m_root;
    CConstituentNode *m_first;
    int m_8[13];
    CConstituentNode *m_path;
    STraversal m_current;
};

int CConstituentTraversor::start(CConstituentNode *path, CConstituentNode *node, CConstituentNode *first)
{
    m_path = path;
    m_current.m_node = node;
    visitRoot(m_root, node);
    if (!isVisited(m_path)) {
        m_current.m_unifier = 0;
        return resume();
    }
    m_current.m_unifier = new CUnifier(m_root, first ? first : m_first);
    return 0;
}
