/* asmtree-syms: _ZN6CArrayC1Eii=0x08084668 _ZN6CArrayD1Ev=0x08084614 _ZN7CHfsOcbC1Ev=0x080845d4 _ZN7CHfsOcbD1Ev=0x080845fc _ZN10CHfsDeviceC1Ei=0x080847c8 _ZN10CHfsDeviceC1EPKci=0x080848e8 _ZN10CHfsDeviceD1Ev=0x08084814 */
/* asmtree-syms: _ZN6CMutexC1EPKc=0x08081f10 _ZN6CMutexD1Ev=0x08081ffc _ZN11CValueQueueC1EiPKcS1_i=0x08087b6c _ZN11CValueQueueD1Ev=0x08087aec */
#include <stdlib.h>
#include <string.h>
#include <sys/iofunc.h>
#include "CIOSObject.h"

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

class CValueQueue {
public:
    CValueQueue(int a, const char *name, const char *b, int c);
    ~CValueQueue();
    char mData[0x1fc - 0x80];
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
    char m1fc[0x220 - 0x1fc];
    int mIndex;
    char *mName;
    int mNameLen;
};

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
