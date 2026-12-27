/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
/* asmtree-syms: _ZTV11CIDNodeList=0x08096fc8 _ZN11CIDNodeListD1Ev=0x080859e0 _ZN11CIDNodeListD0Ev=0x080859fc _ZN7CIDNodeC1EiPS_RK8NodeInfoi=0x080864ec _ZTV7CIDNode=0x08097190 _ZN7CIDNodeD1Ev=0x08086530 _ZN7CIDNodeD0Ev=0x08086550 _ZTV5CNode=0x0809743c _ZN5CNodeC2EiRK8NodeInfo=0x08086c90 _ZN5CNodeD2Ev=0x08086cb4 _ZN5CNodeD1Ev=0x08086ccc _ZN5CNodeD0Ev=0x08086ce4 _ZTV8CDirNode=0x08097104 _ZN8CDirNodeC1Ei=0x08085f90 _ZN8CDirNodeD1Ev=0x08085fc0 _ZN8CDirNodeD0Ev=0x0808600c _ZTV9CDirEntry=0x080975a8 _ZN9CDirEntryC1EPKcP5CNodePS_i=0x080870b0 _ZN9CDirEntryD1Ev=0x08087148 _ZN9CDirEntryD0Ev=0x080871ac _ZTV10CHfsObject=0x080974c0 _ZN10CHfsObjectC1Ev=0x08086edc _ZN10CHfsObjectD1Ev=0x08086f18 _ZN10CHfsObjectD0Ev=0x08086f38 _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueC1EijPKv=0x08048760 _ZTV11CAttribPool=0x08097034 _ZN11CAttribPoolC1Ei=0x08085bf4 _ZN11CAttribPoolD1Ev=0x08085c54 _ZN11CAttribPoolD0Ev=0x08085c98 */
#define CVALUE_IMPL
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "CIOSObject.h"
#include "CContainer.h"

void *operator new(unsigned n) throw();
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
    virtual void dump(int level) __asm__("FUN_08086d8c");

    int mId;
    NodeInfo mInfo;
};

struct HfsDirent {
    int ino;
    int inoHigh;
    int offset;
    int offsetHigh;
    short reclen;
    short namelen;
    char name[1];
};

class CDirEntry {
public:
    CDirEntry(const char *name, CNode *node, CDirEntry *next, int ino);
    virtual ~CDirEntry();
    void dump(int level) __asm__("FUN_08087268");
    CDirEntry *prev() __asm__("FUN_08087246");
    CDirEntry *next() __asm__("FUN_08087236");
    CNode *node() __asm__("FUN_08087256");
    void *dirent() __asm__("FUN_0808721c");

    CNode *mPrev;
    CDirEntry *mNext;
    char *mNode;
};

class CDirNode : public CNode {
public:
    CDirNode(int id);
    virtual ~CDirNode();
    virtual HfsAttr *openAttr(int noFlags) __asm__("FUN_08086408");
    virtual int v3() __asm__("FUN_08086338");
    virtual int v4() __asm__("FUN_08086348");
    virtual CNode *v5() __asm__("FUN_08086358");
    virtual void dump(int level) __asm__("FUN_08086434");
    virtual HfsAttr *add(const char *name, int noFlags) __asm__("FUN_08086368");
    CNode *lookup(const char *path) __asm__("FUN_080862b8");
    const char *segment(const char *src, char *dst, int max) __asm__("FUN_08086064");
    CNode *at(int i) __asm__("FUN_080863a0");
    CNode *child(const char *name) __asm__("FUN_080860e0");
    int insert(int id, const char *path, const NodeInfo &info, int b) __asm__("FUN_08086170");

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
    virtual void dump(int level) __asm__("FUN_08086c38");
    virtual HfsAttr *open(int write) __asm__("FUN_080865ac");
    void notifyRead(HfsAttr *a) __asm__("FUN_08086aa8");
    int read(int off, char *buf, int n, HfsAttr *const a, int z) __asm__("FUN_080865c0");
    int write(int off, const char *buf, int n, iofunc_attr_t *a) __asm__("FUN_08086744");
    void addNotify() __asm__("FUN_0808691c");
    void removeNotify() __asm__("FUN_08086994");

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
    void dump() __asm__("FUN_08085e88");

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

CIDNode *CIDNodeList::find(int id)
{
    CIDNode *n = mHead;
    int i = 0;
    while (i < mCount) {
        if (n->mId == id)
            return n;
        n = n->mNext;
        i++;
    }
    return n;
}

CIDNode *CIDNodeList::add(int id, const NodeInfo &info, int b)
{
    CIDNode *n = find(id);
    if (n != 0)
        return n;
    mHead = new CIDNode(id, mHead, info, b);
    mCount++;
    return mHead;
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

void CIDNodeList::dump()
{
    traceOut(75, 2, "CIDNodeList @ 0x%p : nr = %ld \n", this, mCount);
    CIDNode *n = mHead;
    for (int i = 0; i < mCount; i++) {
        if (n != 0) {
            traceOut(75, 2, "CIDNode @ 0x%p : idx = %ld \n", n, i);
        } else {
            traceOut(75, 2, "CIDNode idx %ld is NULL \n", i);
            continue;
        }
        n = n->mNext;
    }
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

HfsAttr *CAttribPool::alloc()
{
    if (mAttrs == 0)
        return 0;
    for (int i = 0; i < mCount; i++) {
        if (mAttrs[i].attr.inode == 0)
            return &mAttrs[i];
    }
    traceOut(75, 2, "Pool empty No free Attrib struct\n");
    return 0;
}

int CAttribPool::notify(int id)
{
    if (mAttrs == 0)
        return 0;
    int r = 0;
    for (int i = 0; i < mCount; i++) {
        if (mAttrs[i].attr.inode != 0 && mAttrs[i].mNode != 0 && mAttrs[i].mNode->mId == id) {
            CIDNode *n = (CIDNode *)mAttrs[i].mNode->v5();
            if (n != 0) {
                n->notifyRead(&mAttrs[i]);
                r = 1;
            }
        }
    }
    return r;
}

void CAttribPool::dump()
{
    traceOut(75, 2, "CHBSisAttribPool @ 0x%p : nr = %ld \n", this, mCount);
    for (int i = 0; i < mCount; i++) {
        traceOut(75, 2, "Attrib[ %d ] @ 0x%p : access = %s%s%s, node = 0x%p blocked 0 %d, N %d Rid %d %s %s\n",
                 i, &mAttrs[i],
                 mAttrs[i].info.flags ? "W " : "",
                 mAttrs[i].info.a ? "T " : "",
                 mAttrs[i].info.b ? "S " : "",
                 mAttrs[i].mNode,
                 mAttrs[i].m128, mAttrs[i].m132, mAttrs[i].m136,
                 mAttrs[i].m140 ? "NewData" : "",
                 mAttrs[i].m144 ? "Notify" : "");
    }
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

static inline int isAlpha(const char *p)
{
    return (*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z');
}

const char *CDirNode::segment(const char *src, char *dst, int max)
{
    if (src == 0)
        return 0;
    if (dst == 0)
        return 0;
    if (max <= 0)
        return 0;
    const char *p = src;
    int i = 0;
    while (isAlpha(p) || (*p >= '0' && *p <= '9') || *p == '_' || *p == '$') {
        if (i < max - 1)
            dst[i++] = *p;
        p++;
    }
    dst[i] = 0;
    return p;
}

int CDirNode::insert(int id, const char *path, const NodeInfo &info, int b)
{
    char name[256];
    const char *p = segment(path, name, 256);
    if (p == 0)
        return 0;
    CNode *c = child(name);
    if (c == 0) {
        int ino = mId;
        CNode *node;
        if (*p == '/') {
            CDirNode *d = new CDirNode(ino);
            d->insert(id, p + 1, info, b);
            node = d;
        } else {
            CIDNode *n = CIDNodeList::instance()->add(id, info, b);
            if (n == 0)
                return 0;
            ino = id;
            node = n;
        }
        mEntries = new CDirEntry(name, node, mEntries, ino);
        mCount++;
        return 1;
    }
    CDirNode *d = (CDirNode *)c->v4();
    if (d == 0)
        return 0;
    return d->insert(id, p + 1, info, b);
}

HfsAttr *CDirNode::add(const char *name, int noFlags)
{
    if (name == 0)
        return 0;
    CNode *d = lookup(name);
    if (d == 0)
        return 0;
    return d->openAttr(noFlags);
}

CNode *CDirNode::at(int i)
{
    if (mEntries == 0)
        return 0;
    if (i < 0 || i > mCount)
        return 0;
    CDirEntry *e = mEntries;
    for (int j = 0; j < i; j++)
        e = e->next();
    return e->node();
}

CDirEntry *CDirEntry::prev()
{
    return (CDirEntry *)mPrev;
}

CDirEntry *CDirEntry::next()
{
    return mNext;
}

CNode *CDirEntry::node()
{
    return (CNode *)mNode;
}

void *CDirEntry::dirent()
{
    if (mNode == 0)
        return 0;
    return mNode + 20;
}

CDirEntry::~CDirEntry()
{
    if (mPrev != 0) {
        delete mPrev;
        mPrev = 0;
    }
    if (mNode != 0) {
        delete[] mNode;
        mNode = 0;
    }
    if (mNext != 0) {
        delete mNext;
        mNext = 0;
    }
}

void hfsIndent(int level, char *buf, unsigned size) __asm__("FUN_08086e04");
void hfsTrace(const char *s) __asm__("FUN_08086e4c");

void hfsIndent(int level, char *buf, unsigned size)
{
    if ((size != 0 && buf != 0) != 0) {
        unsigned n = level * 2;
        if (n >= size)
            n = size - 1;
        memset(buf, ' ', n);
        buf[n] = 0;
    }
}

void hfsTrace(const char *s)
{
    char b[64];
    int n = strlen(s);
    if (n > 63)
        n = 63;
    memcpy(b, s, n);
    if (n <= 7) {
        memcpy(b + n, "........", 9);
        n += 9;
    }
    b[n] = 0;
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0x898, b);
}

class CHfsObject : public CIOSObject {
public:
    CHfsObject();
    virtual ~CHfsObject();
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08087008");
    static CHfsObject *instance() __asm__("FUN_08086f80");
    int listen(CIOSObject *o, int arg) __asm__("FUN_08086fd0");
    void unlisten(CIOSObject *o, int arg) __asm__("FUN_08086fea");
};

extern char hfsObjectGuard __asm__("d_080a3fb8");
extern CHfsObject hfsObject __asm__("d_080a3fc0");
static void hfsObjectDestroy() __asm__("FUN_08086f64");

CHfsObject::CHfsObject()
    : CIOSObject(16, "HFS interface", "HFS interface", "no Units")
{
}

CHfsObject::~CHfsObject()
{
}

static void hfsObjectDestroy()
{
    hfsObject.~CHfsObject();
}

CHfsObject *CHfsObject::instance()
{
    if (!hfsObjectGuard) {
        new (&hfsObject) CHfsObject;
        hfsObjectGuard = 1;
        atexit(hfsObjectDestroy);
    }
    return &hfsObject;
}

int CHfsObject::listen(CIOSObject *o, int arg)
{
    return o->addListener(this, arg);
}

void CHfsObject::unlisten(CIOSObject *o, int arg)
{
    o->removeListener(this, arg);
}

void CHfsObject::notify(CIOSObject *src, int arg)
{
    if (arg == -1)
        arg = src->id();
    hfsTrace("CHfsObject::onNotify");
    traceOut(75, 3, "notify id 0x%x", arg);
    if (!CAttribPool::instance()->notify(arg)) {
        int myId = id();
        src->removeListener(this, myId);
    }
    hfsTrace("CHfsObject::onNotify Exit");
}

CDirEntry::CDirEntry(const char *name, CNode *node, CDirEntry *next, int ino)
    : mPrev(node), mNext(next), mNode(0)
{
    if (name == 0)
        return;
    int len = strlen(name);
    int size = (len + 21) & 3 ? ((len + 21) | 3) + 1 : len + 21;
    mNode = new char[size];
    memcpy(mNode + 20, name, len + 1);
    ((HfsDirent *)mNode)->ino = ino;
    ((HfsDirent *)mNode)->inoHigh = 0;
    ((HfsDirent *)mNode)->offset = 0;
    ((HfsDirent *)mNode)->offsetHigh = 0;
    ((HfsDirent *)mNode)->reclen = size;
    ((HfsDirent *)mNode)->namelen = len;
}

void CDirEntry::dump(int level)
{
    char ind[20];
    hfsIndent(level, ind, 20);
    traceOut(75, 2, "%sCHBSisDIRentry @ 0x%p : ", ind, this);
    HfsDirent *d = (HfsDirent *)mNode;
    if (d != 0)
        traceOut(75, 2, "mp_dirent @ 0x%p : Inode = %d %d, offset = %d %d reclen = %d namelen = %d, %s\n", d,
                 d->inoHigh, d->ino, d->offsetHigh, d->offset, d->reclen, d->namelen, d->name);
    else
        traceOut(75, 2, "mp_dirent is NULL\n");
    if (mPrev != 0)
        mPrev->dump(level + 1);
    else
        traceOut(75, 2, "mp_node is NULL\n");
}

void CNode::dump(int level)
{
    char ind[20];
    hfsIndent(level, ind, 20);
    traceOut(75, 2, "%sCHBSisIDNameTreeNode ID = %ld @ 0x%p %s %s %s\n", ind, mId, this, mInfo.flags ? "Write" : "",
             mInfo.b ? "FromStart" : "", mInfo.a ? "Text" : "");
}

void CIDNode::dump(int level)
{
    char ind[20];
    hfsIndent(level, ind, 20);
    CNode::dump(level);
    traceOut(75, 2, "%sCHBSisIDNameTreeIDNode @ 0x%p : next 0x%p nrNotify %d\n", ind, this, mNext, m32);
}

void CDirNode::dump(int level)
{
    char ind[20];
    hfsIndent(level, ind, 20);
    CNode::dump(level);
    traceOut(75, 2, "%sCHBSisIDNameTreeDirNode @ 0x%p : Nr = %ld\n", ind, this, mCount);
    CDirEntry *e = mEntries;
    for (int i = 0; i < mCount; i++) {
        if (e != 0) {
            e->dump(level + 1);
            e = e->next();
        } else {
            traceOut(75, 2, "%s  mp_dirEntryList nr %d ptr is NULL\n", ind, i);
        }
    }
}

CNode *CDirNode::child(const char *name)
{
    if (mEntries == 0)
        return 0;
    CDirEntry *e = mEntries;
    for (int i = 0; i < mCount; i++) {
        if (e == 0)
            return 0;
        if (strcmp((const char *)e->dirent(), name) == 0)
            return (CNode *)e->prev();
        e = e->next();
    }
    return 0;
}

CNode *CDirNode::lookup(const char *path)
{
    char seg[256];
    const char *p = segment(path, seg, 256);
    if (p == 0)
        return 0;
    if (seg[0] == 0)
        return this;
    CNode *c = child(seg);
    if (c == 0)
        return 0;
    CDirNode *d = (CDirNode *)c->v4();
    if (d == 0)
        return c;
    return d->lookup(p + 1);
}

void CIDNode::addNotify()
{
    if (m32 != 0) {
        m32++;
        return;
    }
    if (mObject == 0) {
        traceOut(75, 1, "Add Notification failed: IDNode 0x%p - No Object", this);
        return;
    }
    if (CHfsObject::instance()->listen(mObject, mId)) {
        m32++;
        return;
    }
    traceOut(75, 1, "Add Notification failed: IDNode 0x%p", this);
}

void CIDNode::removeNotify()
{
    if (m32 > 0) {
        if (--m32 == 0 && mObject != 0)
            CHfsObject::instance()->unlisten(mObject, mId);
    }
}

void CIDNode::notifyRead(HfsAttr *a)
{
    if (mObject == 0) {
        traceOut(75, 2, "ignore notify mp_object ptr is NULL");
        return;
    }
    CValue &v = mObject->value(mId);
    if (v.type() == 0) {
        traceOut(75, 2, "Notify with no valid data in ID 0x%x", mId);
        a->m140 = 0;
        a->attr.nbytes = 0U;
        return;
    }
    if (a->m148 != 0) {
        iofunc_notify_trigger((iofunc_notify_t *)a->m88, 1, IOFUNC_NOTIFY_INPUT);
        a->m148 = 0;
    }
    a->m140 = 1;
    int n = v.size();
    long long nb;
    if (a->info.a != 0)
        nb = n * 3;
    else
        nb = n;
    a->attr.nbytes = nb;
    if (a->m136 != -1 && a->m132 > 0) {
        char *buf = (char *)malloc(a->m132);
        if (buf == 0) {
            MsgError(a->m136, ENOMEM);
            a->m136 = -1;
            a->m132 = 0;
            return;
        }
        hfsTrace("CIDNode::Notify Read");
        int r = read(a->m128, buf, a->m132, a, 0);
        traceOut(75, 3, "really sending back %d on channel %d", r, a->m136);
        MsgReply(a->m136, r, buf, r);
        free(buf);
        a->m132 = 0;
        a->m136 = -1;
    }
}

HfsAttr *CIDNode::openAttr(int noFlags)
{
    HfsAttr *a = CNode::openAttr(noFlags);
    if (a != 0) {
        if (mObject == 0) {
            CIOSObject *o = mRoot->member(mId);
            if (o->id() != -1)
                mObject = o;
        }
        a->attr.nbytes = 0U;
        unsigned mode = S_IFREG;
        if (mObject != 0) {
            mode |= 0555;
            if (mInfo.flags != 0) {
                if (noFlags == 0)
                    mode |= 0222;
            }
            a->attr.nbytes = (unsigned)mObject->value(mId).size();
        }
        a->attr.mode = mode;
        if (noFlags)
            a->attr.nbytes *= 3;
        a->info.a = noFlags;
        a->m140 = mObject != 0;
    }
    return a;
}

int hfsOpenName(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra, int text) __asm__("FUN_08084a78");
int hfsOpenNameText(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra) __asm__("FUN_08084b8c");
int hfsOpenNameRaw(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra) __asm__("FUN_08084ba8");
int hfsOpenId(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra, int text) __asm__("FUN_08084bc4");
int hfsOpenIdText(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra) __asm__("FUN_08084d94");
int hfsOpenIdRaw(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra) __asm__("FUN_08084db0");
int hfsUnblock(resmgr_context_t *ctp, io_pulse_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_080858b4");
int hfsCloseOcb(resmgr_context_t *ctp, void *reserved, iofunc_ocb_t *ocb) __asm__("FUN_08085944");

int hfsOpenNameText(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra)
{
    return hfsOpenName(ctp, msg, attr, extra, 1);
}

int hfsOpenNameRaw(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra)
{
    return hfsOpenName(ctp, msg, attr, extra, 0);
}

int hfsOpenId(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra, int text)
{
    traceOut(75, 2, "open_id \"%s\" as %s", msg->connect.path, text ? "Text" : "Normal");
    HfsAttr *a;
    const char *path = msg->connect.path;
    if (*path == 0) {
        a = CAttribPool::instance()->alloc();
        if (a == 0) {
            traceOut(75, 1, "open_id failed no attr available");
            return ENOMEM;
        }
        iofunc_attr_init(&a->attr, 0x416d, 0, 0);
        a->attr.inode = 1;
        a->info.b = 0;
        a->info.a = 0;
        a->info.flags = 0;
        a->mNode = 0;
        int r = iofunc_open_default(ctp, msg, &a->attr, extra);
        traceOut(75, 2, "open_id \"%s\" ok: attr 0x%p, stts %d", path, a, r);
        return r;
    }
    char *end;
    long id = strtol(path, &end, 16);
    if ((*end == 0) & (id != 0)) {
        CIDNode *n = CIDNodeList::instance()->find(id);
        if (n != 0) {
            a = n->open(text);
            if (a == 0) {
                traceOut(75, 2, "open_id failed id %d not found", id);
                return ENOENT;
            }
            n->addNotify();
            a->m144 = 1;
            int r = iofunc_open_default(ctp, msg, &a->attr, extra);
            traceOut(75, 2, "open_id \"%s\" ok: attr 0x%p, stts %d", path, a, r);
            return r;
        }
        traceOut(75, 2, "open_id failed : \"%s\" %ld ID node not found", path, id);
    } else {
        traceOut(75, 2, "open_id failed : \"%s\" not valid", path);
    }
    traceOut(75, 2, "open_id failed : \"%s\" not found", msg->connect.path);
    return ENOENT;
}

int hfsOpenIdText(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra)
{
    return hfsOpenId(ctp, msg, attr, extra, 1);
}

int hfsOpenIdRaw(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra)
{
    return hfsOpenId(ctp, msg, attr, extra, 0);
}

int hfsUnblock(resmgr_context_t *ctp, io_pulse_t *msg, iofunc_ocb_t *ocb)
{
    struct _msg_info info;
    traceOut(75, 3, "io_iofuncs_unblock");
    iofunc_attr_lock(ocb->attr);
    if (MsgInfo(ctp->rcvid, &info) == -1 || !(info.flags & _NTO_MI_UNBLOCK_REQ)) {
        iofunc_attr_unlock(ocb->attr);
        return _RESMGR_NOREPLY;
    }
    MsgError(ctp->rcvid, EINTR);
    iofunc_attr_unlock(ocb->attr);
    return _RESMGR_NOREPLY;
}

HfsAttr *hfsTreeAdd(void *tree, const char *path, int text) __asm__("FUN_080849ec");
int hfsWriteDebug(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_080856ec");

int hfsOpenName(resmgr_context_t *ctp, io_open_t *msg, void *attr, void *extra, int text)
{
    traceOut(75, 2, "open_name \"%s\" as %s", msg->connect.path, text ? "Text" : "Normal");
    if (attr == 0) {
        traceOut(75, 1, "open_name failed no handle to IDNameTree");
        return ENOSYS;
    }
    HfsAttr *a = hfsTreeAdd(attr, msg->connect.path, text);
    if (a == 0) {
        traceOut(75, 2, "open_name failed : \"%s\" not found", msg->connect.path);
        return ENOENT;
    }
    CIDNode *n = (CIDNode *)a->mNode->v5();
    if (__builtin_expect(n != 0, 1)) {
        n->addNotify();
        a->m144 = 1;
    }
    int r = iofunc_open_default(ctp, msg, &a->attr, extra);
    traceOut(75, 2, "open \"%s\" ok: attr 0x%p, stts %d", msg->connect.path, a, r);
    return r;
}

int hfsReadName(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_08085020");

static inline int readNameDir(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb, HfsAttr *a)
{
    CNode *n = a->mNode;
    traceOut(75, 3, "reading from dir @ 0x%p, attr 0x%p", n, a);
    if (n == 0)
        return 302;
    CDirNode *d = (CDirNode *)n->v4();
    if (d == 0) {
        traceOut(75, 1, "No directory node found in NameTree");
        return 302;
    }
    int count = d->mCount;
    if (ocb->offset == count) {
        traceOut(75, 3, "end of dir file");
        MsgReply(ctp->rcvid, 0, 0, 0);
        return _RESMGR_NOREPLY;
    }
    if (ocb->offset > count) {
        traceOut(75, 2, "oops... someone seeked past end of dir");
        return EINVAL;
    }
    HfsDirent *e = (HfsDirent *)d->at(ocb->offset);
    MsgReply(ctp->rcvid, e->reclen, e, e->reclen);
    ocb->offset++;
    if (msg->i.nbytes > 0)
        ocb->attr->flags |= IOFUNC_ATTR_ATIME;
    traceOut(75, 3, "io_read_directory ok");
    return _RESMGR_NOREPLY;
}

int hfsReadFile(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb, int block) __asm__("FUN_08084dcc");

int hfsReadFile(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb, int block)
{
    CNode *node = ((HfsAttr *)ocb->attr)->mNode;
    traceOut(75, 3, "read_ID request: %d, offset: %lld ", msg->i.nbytes, ocb->offset);
    int n = msg->i.nbytes < (ocb->attr->nbytes - ocb->offset) ? msg->i.nbytes : (ocb->attr->nbytes - ocb->offset);
    traceOut(75, 3, "sending back %d", n);
    if (n <= 0) {
        MsgReply(ctp->rcvid, 0, 0, 0);
        return _RESMGR_NOREPLY;
    }
    if (block != 0 && ((HfsAttr *)ocb->attr)->m140 == 0) {
        if (((HfsAttr *)ocb->attr)->m144 == 0) {
            CIDNode *id = (CIDNode *)((HfsAttr *)ocb->attr)->mNode->v5();
            if (id != 0) {
                id->addNotify();
                ((HfsAttr *)ocb->attr)->m144 = 1;
            }
        }
        ((HfsAttr *)ocb->attr)->m136 = ctp->rcvid;
        ((HfsAttr *)ocb->attr)->m132 = n;
        ((HfsAttr *)ocb->attr)->m128 = ocb->offset;
        traceOut(75, 3, "blocking on %d", ctp->rcvid);
        return _RESMGR_NOREPLY;
    }
    char *buf = (char *)malloc(n);
    if (buf == 0) {
        traceOut(75, 1, "can not allocate buffer");
        return ENOMEM;
    }
    if (node == 0) {
        traceOut(75, 1, "No Name tree node");
        return 302;
    }
    CIDNode *id = (CIDNode *)node->v5();
    if (id == 0) {
        traceOut(75, 1, "No Name tree ID node");
        return 302;
    }
    int got = id->read(ocb->offset, buf, n, (HfsAttr *)ocb->attr, 1);
    if (got < 0) {
        traceOut(75, 1, "nameTree read error");
        return 302;
    }
    if (((HfsAttr *)ocb->attr)->info.b == 0)
        ocb->offset += got;
    else
        ocb->offset = 0;
    traceOut(75, 3, "sending back %d to channel %d", n, ctp->rcvid);
    MsgReply(ctp->rcvid, n, buf, n);
    free(buf);
    if (msg->i.nbytes > 0)
        ocb->attr->flags |= IOFUNC_ATTR_ATIME;
    traceOut(75, 3, "io_read_ID ok");
    return _RESMGR_NOREPLY;
}

int hfsReadName(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    int nonblock;
    traceOut(75, 3, "read_name attr %p", ocb->attr);
    int r = iofunc_read_verify(ctp, msg, ocb, &nonblock);
    if (r != 0) {
        traceOut(75, 1, "read_verify failed: %d %s", r, strerror(r));
        return r;
    }
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
        traceOut(75, 1, "read special type requested: 0x%x", msg->i.xtype);
        return ENOSYS;
    }
    HfsAttr *a = (HfsAttr *)ocb->attr;
    if (S_ISDIR(a->attr.mode))
        return readNameDir(ctp, msg, ocb, a);
    if (S_ISREG(a->attr.mode))
        return hfsReadFile(ctp, msg, ocb, nonblock == 0);
    traceOut(75, 1, "attrib corrupt");
    return ENOSYS;
}

int hfsReadId(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_0808522c");

static inline int readIdDir(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb, HfsAttr *a)
{
    traceOut(75, 3, "reading from ID dir attr 0x%p", a);
    int count = CIDNodeList::instance()->mCount;
    if (ocb->offset == count) {
        traceOut(75, 3, "end of dir file");
        MsgReply(ctp->rcvid, 0, 0, 0);
        return _RESMGR_NOREPLY;
    }
    if (ocb->offset > count) {
        traceOut(75, 2, "oops... someone seeked past end of dir");
        return EINVAL;
    }
    CIDNode *n = CIDNodeList::instance()->at(ocb->offset);
    if (n == 0) {
        traceOut(75, 1, "No Name tree ID node index %d", ocb->offset);
        return 302;
    }
    HfsDirent *e = (HfsDirent *)malloc(0x20);
    if (e == 0) {
        traceOut(75, 1, "can not allocate buffer");
        return ENOMEM;
    }
    short len = snprintf(e->name, 11, "0x%lx", n->mId);
    e->ino = 1;
    e->inoHigh = 0;
    e->offset = 0;
    e->offsetHigh = 0;
    e->reclen = 0x20;
    e->namelen = len;
    MsgReply(ctp->rcvid, 0x20, e, 0x20);
    ocb->offset++;
    free(e);
    if (msg->i.nbytes > 0)
        ocb->attr->flags |= IOFUNC_ATTR_ATIME;
    traceOut(75, 3, "io_read_ID_directory ok");
    return _RESMGR_NOREPLY;
}

int hfsReadId(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    int nonblock;
    traceOut(75, 3, "read_id attr %p", ocb->attr);
    if (((HfsAttr *)ocb->attr)->info.b != 0)
        ocb->offset = 0;
    int r = iofunc_read_verify(ctp, msg, ocb, &nonblock);
    if (r != 0) {
        traceOut(75, 1, "read_verify failed: %d %s", r, strerror(r));
        return r;
    }
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
        traceOut(75, 1, "read special type requested: 0x%x", msg->i.xtype);
        return ENOSYS;
    }
    HfsAttr *a = (HfsAttr *)ocb->attr;
    if (S_ISDIR(a->attr.mode))
        return readIdDir(ctp, msg, ocb, a);
    if (S_ISREG(a->attr.mode))
        return hfsReadFile(ctp, msg, ocb, nonblock == 0);
    traceOut(75, 1, "attrib corrupt");
    return ENOSYS;
}

int hfsWrite(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_080854d0");

int hfsWrite(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb)
{
    traceOut(75, 3, "writing ID ln %d, offset %lld", msg->i.nbytes, ocb->offset);
    int r = iofunc_write_verify(ctp, msg, ocb, 0);
    if (r != 0) {
        traceOut(75, 1, "write_verify failed: %d %s", r, strerror(r));
        return r;
    }
    if (msg->i.xtype & 1) {
        traceOut(75, 1, "write special type requested: 0x%x", msg->i.xtype);
        return ENOSYS;
    }
    if (S_ISREG(ocb->attr->mode)) {
        char *buf = (char *)malloc(msg->i.nbytes);
        if (buf == 0) {
            traceOut(75, 1, "can not allocate buffer");
            return ENOMEM;
        }
        CNode *node = ((HfsAttr *)ocb->attr)->mNode;
        if (node == 0) {
            traceOut(75, 1, "No Name tree node");
            return 302;
        }
        CIDNode *n = (CIDNode *)node->v5();
        if (n == 0) {
            traceOut(75, 1, "No Name tree ID node");
            return 302;
        }
        if (((HfsAttr *)ocb->attr)->info.flags == 0) {
            traceOut(75, 2, "write ACCESS not enabled");
            return EACCES;
        }
        resmgr_msgread(ctp, buf, msg->i.nbytes, sizeof(msg->i));
        int w = n->write(ocb->offset, buf, msg->i.nbytes, ocb->attr);
        if (w < 0)
            return 302;
        if (((HfsAttr *)ocb->attr)->info.b == 0)
            ocb->offset += w;
        else
            ocb->offset = 0;
        _IO_SET_WRITE_NBYTES(ctp, w);
        free(buf);
        ocb->attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
        traceOut(75, 3, "hfs_io_write ok");
        return 0;
    }
    traceOut(75, 1, "attrib corrupt");
    return ENOSYS;
}

int hfsWriteDebug(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb)
{
    traceOut(75, 3, "writing to a file - in debug namespacerequest: %d, offset: %lld ", msg->i.nbytes, ocb->offset);
    int r = iofunc_write_verify(ctp, msg, ocb, 0);
    if (r != EOK) {
        traceOut(75, 1, "write_verify failed: %d %s", r, strerror(r));
        return r;
    }
    traceOut(75, 1, "NO ACCESS allowed");
    return EACCES;
}

int hfsCloseOcb(resmgr_context_t *ctp, void *reserved, iofunc_ocb_t *ocb)
{
    HfsAttr *a = (HfsAttr *)ocb->attr;
    iofunc_notify_remove(ctp, (iofunc_notify_t *)a->m88);
    if (a->m144 != 0) {
        CNode *node = ((HfsAttr *)ocb->attr)->mNode;
        if (node != 0) {
            CIDNode *n = (CIDNode *)node->v5();
            if (__builtin_expect(n != 0, 1))
                n->removeNotify();
        }
    }
    int r = iofunc_close_ocb_default(ctp, reserved, ocb);
    CAttribPool::instance()->release(a);
    traceOut(75, 3, "close_ocb : attr 0x%p, stts %d", a, r);
    return r;
}

int hfsNotify(resmgr_context_t *ctp, io_notify_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_08085784");

int hfsNotify(resmgr_context_t *ctp, io_notify_t *msg, iofunc_ocb_t *ocb)
{
    traceOut(75, 3, "hfs_io_notify");
    CNode *node = ((HfsAttr *)ocb->attr)->mNode;
    if (node == 0) {
        traceOut(75, 1, "No Name tree node");
        return ENOSYS;
    }
    CIDNode *n = (CIDNode *)node->v5();
    if (n == 0) {
        traceOut(75, 1, "No Name tree ID node");
        return ENOSYS;
    }
    if (msg->i.flags != 0) {
        n->addNotify();
        ((HfsAttr *)ocb->attr)->m144 = 1;
        ((HfsAttr *)ocb->attr)->m148 = 1;
    }
    int trig = _NOTIFY_COND_OUTPUT;
    if (msg->i.flags != 0 && ((HfsAttr *)ocb->attr)->m140 != 0) {
        trig |= _NOTIFY_COND_INPUT;
        traceOut(75, 3, "hfs_io_notify trigger %p", ocb->attr);
    }
    int r = iofunc_notify(ctp, msg, (iofunc_notify_t *)((HfsAttr *)ocb->attr)->m88, trig, 0, 0);
    traceOut(75, 3, "hfs_io_notify exit %d %p", r, ocb->attr);
    return r;
}

static inline int valueType(int t)
{
    switch (t) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 8;
    case 8: return 10;
    }
    return 0;
}

extern const char hexDigits[16] __asm__("d_080971b8");

int CIDNode::read(int off, char *buf, int n, HfsAttr *const a, int z)
{
    if (buf == 0 || mObject == 0)
        return -1;
    a->m140 = 0;
    CValue *v = &mObject->value(mId);
    if (a->info.a == 0) {
        int cnt = n < v->size() - off ? n : v->size() - off;
        traceOut(75, 3, "CIDNode::read: %d of %d, offset: %d ", cnt, n, off);
        if (cnt <= 0)
            return 0;
        memcpy(buf, (char *)v->payload() + off, cnt);
        return cnt;
    }
    int cnt = v->size();
    int start = off / 3;
    cnt -= start;
    int max = n / 3;
    if (cnt > max)
        cnt = max;
    unsigned char *p = (unsigned char *)v->payload() + start;
    int j = 0;
    for (int i = 0; i < cnt; i++) {
        if (j + 3 > n)
            break;
        int c = p[i];
        *buf++ = hexDigits[(c >> 4) & 15];
        *buf++ = hexDigits[c & 15];
        *buf++ = ' ';
        j += 3;
    }
    if (cnt > 0)
        buf[-1] = '\n';
    return j;
}

static inline int valueSize(int t)
{
    switch (t) {
    case 0: return 1;
    case 1:
    case 2: return 1;
    case 3:
    case 4: return 2;
    case 5:
    case 6: return 4;
    case 7: return 4;
    }
    return 0;
}

int CIDNode::write(int off, const char *buf, int n, iofunc_attr_t *a)
{
    if (buf == 0 || (mObject == 0 || off != 0) != 0) {
        traceOut(75, 1, "write failed: IDNode 0x%p, buffer 0x%p, object 0x%p, offset %d", this, buf, mObject, off);
        return -1;
    }
    int type;
    int size;
    if (m36 == 9) {
        CValue &v = mObject->value(-1);
        size = v.size();
        type = v.type();
        switch (type) {
        case 0:
            size = n;
            type = 10;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (n != size) {
                traceOut(75, 1, "write failed: IDNode 0x%p, can not write %d bytes to %d must be %d", this, n, type, size);
                return -1;
            }
            break;
        case 9:
            traceOut(75, 1, "write failed: IDNode 0x%p, can not write to CValue array", this);
            return -1;
        case 10:
            size = n;
            break;
        case 11:
            traceOut(75, 1, "write failed: IDNode 0x%p, can not write to SUB container", this);
            return -1;
        default:
            traceOut(75, 1, "write failed: IDNode 0x%p, unknown type %d", this, type);
            return -1;
        }
    } else {
        type = valueType(m36);
        if ((unsigned)(type - 1) < 8)
            size = valueSize(m36);
        else
            size = n;
    }
    CValue v(type, size, buf);
    mObject->update(v, -1);
    mObject->notifyListeners();
    return size;
}
