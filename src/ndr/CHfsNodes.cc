/* asmtree-syms: _ZTV11CIDNodeList=0x08096fc8 _ZN11CIDNodeListD1Ev=0x080859e0 _ZN11CIDNodeListD0Ev=0x080859fc _ZN7CIDNodeC1EiPS_RK8NodeInfoi=0x080864ec _ZTV7CIDNode=0x08097190 _ZN7CIDNodeD1Ev=0x08086530 _ZN7CIDNodeD0Ev=0x08086550 _ZTV5CNode=0x0809743c _ZN5CNodeC2EiRK8NodeInfo=0x08086c90 _ZN5CNodeD2Ev=0x08086cb4 _ZN5CNodeD1Ev=0x08086ccc _ZN5CNodeD0Ev=0x08086ce4 _ZTV8CDirNode=0x08097104 _ZN8CDirNodeC1Ei=0x08085f90 _ZN8CDirNodeD1Ev=0x08085fc0 _ZN8CDirNodeD0Ev=0x0808600c _ZTV11CAttribPool=0x08097034 _ZN11CAttribPoolC1Ei=0x08085bf4 _ZN11CAttribPoolD1Ev=0x08085c54 _ZN11CAttribPoolD0Ev=0x08085c98 */
#include <stdlib.h>
#include <string.h>
#include <sys/iofunc.h>
#include "CIOSObject.h"
#include "CContainer.h"

void traceOut(int module, int kind, const char *fmt, ...) __asm__("FUN_0806ee38");

struct HfsAttr;

struct NodeInfo {
    int flags;
    int a;
    int b;
};

class CNode {
public:
    CNode(int id, const NodeInfo &info);
    virtual ~CNode();
    virtual HfsAttr *openAttr(int noFlags) __asm__("FUN_08086d00");
    virtual int v3() = 0;
    virtual int v4() = 0;
    virtual CNode *v5() = 0;
    virtual void dump(const char *indent) __asm__("FUN_08086d8c");

    int mId;
    NodeInfo mInfo;
};

class CDirEntry {
public:
    virtual ~CDirEntry();
    CDirEntry *prev() __asm__("FUN_08087246");
    CDirEntry *next() __asm__("FUN_08087236");
    CNode *node() __asm__("FUN_08087256");
    void *dirent() __asm__("FUN_0808721c");

    CDirEntry *mPrev;
    CDirEntry *mNext;
    CNode *mNode;
};

class CDirNode : public CNode {
public:
    CDirNode(int id);
    virtual ~CDirNode();
    virtual HfsAttr *openAttr(int noFlags) __asm__("FUN_08086408");
    virtual int v3() __asm__("FUN_08086338");
    virtual int v4() __asm__("FUN_08086348");
    virtual CNode *v5() __asm__("FUN_08086358");
    virtual void dump(const char *indent) __asm__("FUN_08086434");
    virtual HfsAttr *add(const char *name, int noFlags) __asm__("FUN_08086368");
    CDirNode *lookup(const char *name) __asm__("FUN_080862b8");
    CNode *at(int i) __asm__("FUN_080863a0");

    int mCount;
    CDirEntry *mEntries;
};

class CIDNode : public CNode {
public:
    CIDNode(int id, CIDNode *next, const NodeInfo &info, int b);
    virtual ~CIDNode();
    virtual HfsAttr *openAttr(int noFlags) __asm__("FUN_080869dc");
    virtual int v3() __asm__("FUN_0808657c");
    virtual int v4() __asm__("FUN_0808658c");
    virtual CNode *v5() __asm__("FUN_0808659c");
    virtual void dump(const char *indent) __asm__("FUN_08086c38");
    virtual HfsAttr *open(int write) __asm__("FUN_080865ac");
    void notifyRead(HfsAttr *a) __asm__("FUN_08086aa8");

    CIDNode *mNext;
    CIOSObject *mObject;
    CContainer *mRoot;
    int m32;
    int m36;
};

struct HfsAttr {
    iofunc_attr_t attr;
    int m88[6];
    NodeInfo info;
    CNode *mNode;
    int m128;
    int m132;
    int m136;
    int m140;
    int m144;
    int m148;
};

class CAttribPool {
public:
    CAttribPool(int n);
    virtual ~CAttribPool();
    static CAttribPool *instance() __asm__("FUN_08085d04");
    HfsAttr *alloc() __asm__("FUN_08085d54");
    void release(HfsAttr *a) __asm__("FUN_08085db0");
    int notify(int id) __asm__("FUN_08085df8");

    HfsAttr *mAttrs;
    int mCount;
};

class CIDNodeList {
public:
    CIDNodeList() : mHead(0), mCount(0) {}
    virtual ~CIDNodeList();
    static CIDNodeList *instance() __asm__("FUN_08085a3c");
    CIDNode *find(int id) __asm__("FUN_08085a88");
    CIDNode *add(int id, const NodeInfo &info, int b) __asm__("FUN_08085ab0");
    CIDNode *at(int i) __asm__("FUN_08085b34");
    void dump() __asm__("FUN_08085b6c");

    CIDNode *mHead;
    int mCount;
};

CContainer *rootObject() __asm__("FUN_08048abc");
extern char idNodeListGuard __asm__("d_080a3f90");
extern CIDNodeList idNodeList __asm__("d_080a3f98");
static void idNodeListDestroy() __asm__("FUN_08085a20");

inline void *operator new(unsigned, void *p) { return p; }

CIDNodeList::~CIDNodeList()
{
    mCount = 0;
    mHead = 0;
}

static void idNodeListDestroy()
{
    idNodeList.~CIDNodeList();
}

CIDNodeList *CIDNodeList::instance()
{
    if (!idNodeListGuard) {
        new (&idNodeList) CIDNodeList;
        idNodeListGuard = 1;
        atexit(idNodeListDestroy);
    }
    return &idNodeList;
}

CIDNode *CIDNodeList::at(int i)
{
    if (i < 0 || i > mCount)
        return 0;
    CIDNode *n = mHead;
    for (int j = 0; j < i; j++) {
        if (n == 0)
            return 0;
        n = n->mNext;
    }
    return n;
}

extern char attribPoolGuard __asm__("d_080a3fa4");
extern CAttribPool attribPool __asm__("d_080a3fac");
static void attribPoolDestroy() __asm__("FUN_08085ce8");

CAttribPool::CAttribPool(int n)
    : mAttrs(0), mCount(0)
{
    mAttrs = new HfsAttr[n];
    if (mAttrs != 0) {
        mCount = n;
        memset(mAttrs, 0, n * sizeof(HfsAttr));
    }
}

CAttribPool::~CAttribPool()
{
    mCount = 0;
    if (mAttrs != 0)
        delete[] mAttrs;
    mAttrs = 0;
}

static void attribPoolDestroy()
{
    attribPool.~CAttribPool();
}

CAttribPool *CAttribPool::instance()
{
    if (!attribPoolGuard) {
        new (&attribPool) CAttribPool(30);
        attribPoolGuard = 1;
        atexit(attribPoolDestroy);
    }
    return &attribPool;
}

void CAttribPool::release(HfsAttr *a)
{
    if (mAttrs == 0)
        return;
    for (int i = 0; i < mCount; i++) {
        if (&mAttrs[i] == a) {
            mAttrs[i].attr.inode = 0;
            return;
        }
    }
}

CNode::CNode(int id, const NodeInfo &info)
    : mId(id), mInfo(info)
{
}

CNode::~CNode()
{
}

HfsAttr *CNode::openAttr(int noFlags)
{
    HfsAttr *a = CAttribPool::instance()->alloc();
    if (a != 0) {
        iofunc_attr_init(&a->attr, 0x416d, 0, 0);
        a->attr.inode = mId;
        a->mNode = this;
        a->info = mInfo;
        if (noFlags)
            a->info.flags = 0;
        a->m140 = 0;
        a->m144 = 0;
        a->m148 = 0;
        a->m136 = -1;
        a->m132 = 0;
        a->m128 = 0;
    }
    return a;
}

CIDNode::CIDNode(int id, CIDNode *next, const NodeInfo &info, int b)
    : CNode(id, info), mNext(next), mObject(0)
{
    mRoot = rootObject();
    m32 = 0;
    m36 = b;
}

CIDNode::~CIDNode()
{
}

int CIDNode::v3()
{
    return 0;
}

int CIDNode::v4()
{
    return 0;
}

CNode *CIDNode::v5()
{
    return this;
}

HfsAttr *CIDNode::open(int write)
{
    return openAttr(write);
}

extern NodeInfo dirNodeInfo __asm__("d_0809712c");

CDirNode::CDirNode(int id)
    : CNode(id, dirNodeInfo), mCount(0), mEntries(0)
{
}

CDirNode::~CDirNode()
{
    if (mEntries != 0) {
        delete mEntries;
        mEntries = 0;
        mCount = 0;
    }
}

HfsAttr *CDirNode::openAttr(int noFlags)
{
    HfsAttr *a = CNode::openAttr(noFlags);
    if (a != 0)
        a->attr.nbytes = mCount;
    return a;
}

int CDirNode::v3()
{
    return 1;
}

int CDirNode::v4()
{
    return (int)this;
}

CNode *CDirNode::v5()
{
    return 0;
}

HfsAttr *CDirNode::add(const char *name, int noFlags)
{
    if (name == 0)
        return 0;
    CDirNode *d = lookup(name);
    if (d == 0)
        return 0;
    return d->openAttr(noFlags);
}

CDirEntry *CDirEntry::prev()
{
    return mPrev;
}

CDirEntry *CDirEntry::next()
{
    return mNext;
}

CNode *CDirEntry::node()
{
    return mNode;
}

void *CDirEntry::dirent()
{
    if (mNode == 0)
        return 0;
    return (char *)mNode + 20;
}
