/* asmtree-syms: _ZTV11CIDNodeList=0x08096fc8 _ZN11CIDNodeListD1Ev=0x080859e0 _ZN11CIDNodeListD0Ev=0x080859fc _ZN7CIDNodeC1EiPS_ii=0x080864ec */
#include <stdlib.h>
#include "CIOSObject.h"

void traceOut(int module, int kind, const char *fmt, ...) __asm__("FUN_0806ee38");

class CIDNode {
public:
    CIDNode(int id, CIDNode *next, int a, int b);
    int mVptr;
    int mId;
    int m8[3];
    CIDNode *mNext;
    int m24[4];
};

class CIDNodeList {
public:
    CIDNodeList() : mHead(0), mCount(0) {}
    virtual ~CIDNodeList();
    static CIDNodeList *instance() __asm__("FUN_08085a3c");
    CIDNode *find(int id) __asm__("FUN_08085a88");
    CIDNode *add(int id, int a, int b) __asm__("FUN_08085ab0");
    CIDNode *at(int i) __asm__("FUN_08085b34");
    void dump() __asm__("FUN_08085b6c");

    CIDNode *mHead;
    int mCount;
};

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
