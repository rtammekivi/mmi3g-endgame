/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CNodeStepC1EP7CFDNodei=0x08e65668 _ZN9CNodeStepD1Ev=0x08e6565a _ZN10CArcCursorC1EP7CFDNode=0x08e6552c _ZN7CArcEndC1ERKS_=0x08e6577c _ZN7CArcEndD1Ev=0x08e5b1fc _ZN10CNode2PathC1EP7CFDNode=0x08e65ea8 _ZN10CNode2PathD1Ev=0x08e658d4 _ZN15CNodePathFinderC1EP8CPattern=0x08e65b54 _ZN15CNodePathFinderD1Ev=0x08e657bc */
void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" int atexit(void (*function)()) __asm__("FUN_0804bfac");

extern const char sourceFileNode2Path[] __asm__("s_0986de18");

class CHBString;
class CPattern;
class CFDNode;

struct SNamedArc {
    int m_0[3];
    const CHBString *m_name;
};

class CArcEnd {
public:
    CArcEnd(const CArcEnd &other);
    ~CArcEnd();
    const SNamedArc *getArc() const __asm__("FUN_08e70fec");

    int m_0;
    CFDNode *m_node;
};

class CFDNode {
public:
    int getNumber() const { return m_number; }

    int m_0[23];
    int m_number;
    int m_96;
    CArcEnd m_end;
};

int getNodeNumber(const CFDNode *node) __asm__("FUN_08e65510");

class CArcCursor {
public:
    CArcCursor(CFDNode *node);
    int isEnd() const __asm__("FUN_08e65540");
    const CArcEnd *get() const __asm__("FUN_08e6556c");
    void next() __asm__("FUN_08e6dcb8");

private:
    int m_0[2];
};

class CNameList {
public:
    int count() const { return m_count; }
    void resize(int count, const CHBString *const &fill) __asm__("FUN_08e65f58");
    void append(const CHBString *const &name) __asm__("FUN_08e5c534");
    const CHBString *&operator[](int index) __asm__("FUN_08e5f198");

    int m_count;
    int m_4[3];
};

struct SFeaturePath {
    int m_0[3];
    CNameList m_names;
    int m_depth;
};

void initializePath(SFeaturePath *path, int depth) __asm__("FUN_08e71cc0");
void destroyNodePath() __asm__("FUN_08e65760");
void destroyNumberedPath() __asm__("FUN_08e655a8");
extern char isNodePathReady __asm__("d_09d11458");
extern char isNumberedPathReady __asm__("d_09d11460");
extern SFeaturePath nodePath __asm__("d_09d11468");
extern CNameList nodePathNames __asm__("d_09d11474");
extern SFeaturePath numberedPath __asm__("d_09d11488");
extern CNameList numberedPathNames __asm__("d_09d11494");

class CNodePath {
public:
    class CPrevious {
    public:
        CNodePath *&operator[](int index) __asm__("FUN_08e65848");

    private:
        int m_0[4];
    };

    int m_0[3];
    const SNamedArc *m_arc;
    CPrevious m_previous;
};

class CNodeStep {
public:
    CNodeStep(CFDNode *node, int depth);
    ~CNodeStep();

    CFDNode *m_node;
    int m_depth;
    CNodeStep *m_next;
};

class CNodeSteps {
public:
    void append(CNodeStep *step) __asm__("FUN_08e659a8");
    CNodeStep *take() __asm__("FUN_08e656dc");
    CNodeStep *getFirst() const { return m_first; }

private:
    int m_count;
    CNodeStep *m_first;
    CNodeStep *m_last;
};

class CNodeMarks {
public:
    int &operator[](int number) __asm__("FUN_08e6d248");

private:
    int m_0[4];
};

class CNode2Path {
public:
    CNode2Path(CFDNode *node);
    ~CNode2Path();
    CNodePath *find(int number) __asm__("FUN_08e6596c");

private:
    int m_0[19];
};

class CNodePathFinder {
public:
    CNodePathFinder(CPattern *pattern);
    ~CNodePathFinder();
    int isEnd() const __asm__("FUN_08e65728");
    CFDNode *getNode() const __asm__("FUN_08e6573c");
    int getDepth() const __asm__("FUN_08e6574e");
    void next() __asm__("FUN_08e65b20");
    void advance() __asm__("FUN_08e65a24");

private:
    int m_0;
    CNodeMarks m_marks;
    CNodeSteps m_steps;
};

class CNodeNumbers {
public:
    int count() const __asm__("FUN_08e72390");
    int at(int index) const __asm__("FUN_08e72720");
};

struct SFufState {
    static SFufState *instance() __asm__("FUN_08e72610");

    int m_0[11];
    CNodeNumbers m_numbers;
};

SFeaturePath *getNodePath(CFDNode *node) __asm__("FUN_08e65fc4");
SFeaturePath *getNumberedPath(CNodePath *path, int depth, int isNumbered) __asm__("FUN_08e660dc");
SFeaturePath *getPath(CPattern *pattern, CFDNode *node, int isNumbered) __asm__("FUN_08e661a0");

void CNodePathFinder::advance()
{
    CFDNode *node = m_steps.getFirst()->m_node;
    int depth = m_steps.getFirst()->m_depth;
    delete m_steps.take();
    depth++;
    m_marks[getNodeNumber(node)] = 1;
    for (CArcCursor cursor(node); !cursor.isEnd(); cursor.next()) {
        int number = cursor.get()->m_node->getNumber();
        if (!m_marks[number]) {
            m_steps.append(new CNodeStep(cursor.get()->m_node, depth));
            m_marks[number] = 1;
        }
    }
}

SFeaturePath *getNodePath(CFDNode *node)
{
    if (!node)
        hbAssertFailed(372, sourceFileNode2Path);
    if (!isNodePathReady) {
        initializePath(&nodePath, -1);
        isNodePathReady = 1;
        atexit(destroyNodePath);
    }
    nodePathNames.resize(0, 0);
    CFDNode *current = node;
    while (getNodeNumber(current) > 0) {
        CArcEnd end(current->m_end);
        const CHBString *name = end.getArc()->m_name;
        nodePathNames.append(name);
        current = end.m_node;
    }
    int amount = nodePathNames.count();
    for (int i = (amount >> 1) - 1; i >= 0; i--) {
        const CHBString *name = nodePathNames[i];
        nodePathNames[i] = nodePathNames[amount - i - 1];
        nodePathNames[amount - i - 1] = name;
    }
    return &nodePath;
}

SFeaturePath *getNumberedPath(CNodePath *path, int depth, int isNumbered)
{
    if (!isNumberedPathReady) {
        initializePath(&numberedPath, -1);
        isNumberedPathReady = 1;
        atexit(destroyNumberedPath);
    }
    numberedPathNames.resize(0, 0);
    numberedPath.m_depth = depth;
    CNodePath *current = path;
    while (current->m_arc) {
        const CHBString *name = current->m_arc->m_name;
        numberedPathNames.append(name);
        current = current->m_previous[0];
    }
    if (isNumbered) {
        if (depth == 1) {
            if (numberedPathNames.count() == 1)
                numberedPath.m_depth = 0;
        }
    }
    return &numberedPath;
}

SFeaturePath *getPath(CPattern *pattern, CFDNode *node, int isNumbered)
{
    if (!pattern)
        hbAssertFailed(398, sourceFileNode2Path);
    CNode2Path paths(node);
    if (SFufState::instance()->m_numbers.count()) {
        int depth = 0;
        for (int i = SFufState::instance()->m_numbers.count() - 1; i >= 0; i--) {
            CNodePath *path = paths.find(SFufState::instance()->m_numbers.at(i));
            if (path)
                return getNumberedPath(path, depth, isNumbered);
            depth++;
        }
    } else {
        for (CNodePathFinder finder(pattern); !finder.isEnd(); finder.next()) {
            CNodePath *path = paths.find(getNodeNumber(finder.getNode()));
            if (path)
                return getNumberedPath(path, finder.getDepth(), isNumbered);
        }
    }
    hbAssertFailed(430, sourceFileNode2Path);
    return 0;
}
