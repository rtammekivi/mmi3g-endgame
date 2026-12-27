/* asmtree-syms: _ZN6CArrayC1Eii=0x08084668 _ZN6CArrayD1Ev=0x08084614 _ZN7CHfsOcbC1Ev=0x080845d4 _ZN7CHfsOcbD1Ev=0x080845fc _ZN10CHfsDeviceC1Ei=0x080847c8 _ZN10CHfsDeviceC1EPKci=0x080848e8 _ZN10CHfsDeviceD1Ev=0x08084814 _ZTV8CHfsTree=0x08096a88 _ZN8CHfsTreeC1Ev=0x08084964 _ZN8CHfsTreeD1Ev=0x08084984 _ZN8CHfsTreeD0Ev=0x080849a4 _ZN8CDirNodeC1Ei=0x08085f90 _ZN8CDirNodeD1Ev=0x08085fc0 */
/* asmtree-syms: _ZN6CMutexC1EPKc=0x08081f10 _ZN6CMutexD1Ev=0x08081ffc _ZN11CValueQueueC1EiPKcS1_i=0x08087b6c _ZN11CValueQueueD1Ev=0x08087aec */
#include <stdlib.h>
#include <string.h>
#include <sys/iofunc.h>
#include "CIOSObject.h"
#include "CValueQueue.h"

class CArray {
public:
    CArray(int elemSize, int cap);
    ~CArray();
    int init(int elemSize, int cap) __asm__("FUN_0808462c");
    unsigned count() __asm__("FUN_080846b0");
    void *add() __asm__("FUN_080846c0");
    int remove(unsigned i) __asm__("FUN_080846f4");
    void *at(unsigned i) __asm__("FUN_08084764");
    int lock() __asm__("FUN_08084790");
    int unlock() __asm__("FUN_080847ac");

    unsigned mCount;
    int mElemSize;
    unsigned mCap;
    char *mData;
    CMutex mMutex;
};

class CHfsOcb {
public:
    CHfsOcb();
    ~CHfsOcb();

    iofunc_ocb_t mOcb;
    int mHandle;
    int mRcvid;
    int mBlocked;
    int m36;
    CMutex mMutex;
};


class CHfsDevice {
public:
    CHfsDevice(int index);
    CHfsDevice(const char *name, int size);
    ~CHfsDevice();
    void setName(const char *name) __asm__("FUN_08084874");
    const char *name() __asm__("FUN_0808493c");
    int nameLen() __asm__("FUN_08084950");

    char m0[0x80];
    CValueQueue mQueue;
    int mIndex;
    char *mName;
    int mNameLen;
};

void traceOut(int module, int kind, const char *fmt, ...) __asm__("FUN_0806ee38");

class CDirNode {
public:
    CDirNode(int n);
    ~CDirNode();
    int find(int a, int b, int c) __asm__("FUN_08086170");
    int add(int a, int b, int c) __asm__("FUN_08086368");
    void dump(int indent) __asm__("FUN_08086434");
    char mData[40];
};

class CIDNodeList {
public:
    static CIDNodeList *instance() __asm__("FUN_08085a3c");
    void dump() __asm__("FUN_08085b6c");
};

class CAttribPool {
public:
    static CAttribPool *instance() __asm__("FUN_08085d04");
    void dump() __asm__("FUN_08085e88");
};

class CHfsTree {
public:
    CHfsTree();
    virtual ~CHfsTree();
    int find(int a, int b, int c) __asm__("FUN_080849d4");
    int add(int a, int b, int c) __asm__("FUN_080849ec");
    void dump() __asm__("FUN_08084a04");

    CDirNode mRoot;
};

extern CHfsTree hfsTree __asm__("d_080a3d10");

int hfsDump() __asm__("FUN_0808451c");

int hfsDump()
{
    hfsTree.dump();
    return 0;
}

CHfsTree::CHfsTree()
    : mRoot(1)
{
}

CHfsTree::~CHfsTree()
{
}

int CHfsTree::find(int a, int b, int c)
{
    return mRoot.find(a, b, c);
}

int CHfsTree::add(int a, int b, int c)
{
    return mRoot.add(a, b, c);
}

void CHfsTree::dump()
{
    traceOut(75, 2, "ID Name Tree \n");
    mRoot.dump(0);
    traceOut(75, 2, "\n");
    CIDNodeList::instance()->dump();
    traceOut(75, 2, "\n");
    CAttribPool::instance()->dump();
}

CHfsOcb::CHfsOcb()
    : mHandle(-1), mRcvid(-1), mBlocked(0), m36(0), mMutex("Ocb")
{
}

CHfsOcb::~CHfsOcb()
{
}

CArray::~CArray()
{
}

int CArray::init(int elemSize, int cap)
{
    mData = (char *)calloc(cap, elemSize);
    if (mData == 0)
        return -1;
    mCap = cap;
    mElemSize = elemSize;
    mCount = 0;
    return 0;
}

CArray::CArray(int elemSize, int cap)
    : mCount(0), mElemSize(0), mCap(0), mData(0), mMutex("Array")
{
    init(elemSize, cap);
}

unsigned CArray::count()
{
    return mCount;
}

void *CArray::add()
{
    if (mCount >= mCap || mData == 0)
        return 0;
    return mData + mCount++ * mElemSize;
}

int CArray::remove(unsigned i)
{
    if (i >= mCount || mData == 0)
        return 0;
    for (unsigned j = i; j < mCount - 1; j++)
        memcpy(mData + j * mElemSize, mData + (j + 1) * mElemSize, mElemSize);
    mCount--;
    return 1;
}

void *CArray::at(unsigned i)
{
    if (i >= mCount || mData == 0)
        return 0;
    return mData + i * mElemSize;
}

int CArray::lock()
{
    mMutex.lock(-1);
    return 0;
}

int CArray::unlock()
{
    mMutex.unlock();
    return 0;
}

CHfsDevice::CHfsDevice(int index)
    : mQueue(0, "ERROR", "", 0)
{
    mName = 0;
    mIndex = index;
}

CHfsDevice::~CHfsDevice()
{
    if (mName != 0)
        delete[] mName;
    mName = 0;
}

void CHfsDevice::setName(const char *name)
{
    mNameLen = strlen(name) + 1;
    if (mName != 0)
        delete[] mName;
    mName = new char[mNameLen];
    memcpy(mName, name, mNameLen);
}

CHfsDevice::CHfsDevice(const char *name, int size)
    : mQueue(0, name, "", size)
{
    mName = 0;
    mNameLen = 0;
    setName(name);
}

const char *CHfsDevice::name()
{
    return mName;
}

int CHfsDevice::nameLen()
{
    return mNameLen;
}

void hfsTreeInit(CHfsTree *t) __asm__("FUN_08084964");
void hfsTreeExit(CHfsTree *t) __asm__("FUN_08084984");

void staticInit(int init, int prio) __asm__("FUN_0808453c");
void globalInit() __asm__("FUN_0808459c");
void globalExit() __asm__("FUN_080845b8");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        hfsTreeInit(&hfsTree);
    if (int c = (prio == 0xffff) & (init == 0))
        hfsTreeExit(&hfsTree);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
