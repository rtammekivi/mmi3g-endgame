/* asmtree-syms: _ZTV15CTransTelBuffer=0x08090e1c _ZN15CTransTelBufferC1Ei=0x08064564 _ZN15CTransTelBufferD1Ev=0x08064448 _ZN15CTransTelBufferD0Ev=0x080643c8 _ZN9CTransTelC1Eiii=0x08064754 _ZN9CTransTelD1Ev=0x08064a24 _ZN6CMutexC1EPKc=0x08081f10 _ZN6CMutexD1Ev=0x08081ffc _ZN3Ndr11TCollectionD1Ev=0x080643b4 */
#include <stdlib.h>
#include <string.h>
#include "CIOSObject.h"
#include "CTrace.h"

namespace Ndr {

struct TEntry {
    int key;
    void *obj;
};

class TCollection {
public:
    TCollection(void *invalid, int x, int initial, int growBy) { init(invalid, x, initial, growBy); }
    void init(void *invalid, int x, const int &initial, const int &growBy) __asm__("FUN_08064538");
    int grow(const int &by) __asm__("FUN_080644bc");
    void clear() __asm__("FUN_08064374");
    ~TCollection();

    void *mInvalid;
    int mCount;
    int mCapacity;
    int mGrowBy;
    int mX;
    int m20;
    int m24;
    TEntry *mData;
};

void TCollection::init(void *invalid, int x, const int &initial, const int &growBy)
{
    mInvalid = invalid;
    mCount = 0;
    mCapacity = 0;
    mGrowBy = growBy;
    mX = x;
    m20 = 0;
    m24 = 0;
    mData = 0;
    grow(initial);
}

int TCollection::grow(const int &by)
{
    if (by > 0) {
        int n = mCapacity + by;
        TEntry *p = (TEntry *)realloc(mData, n * sizeof(TEntry));
        if (p == 0) {
            debugCrit("Ndr::TCollection::grow - realloc returned NULL\n");
            return -5;
        }
        mData = p;
        for (int i = mCapacity; i < n; i++)
            mData[i].key = -1;
        mCapacity = n;
        return n;
    }
    return -2;
}

void TCollection::clear()
{
    if (mData != 0) {
        free(mData);
        mData = 0;
    }
    mCount = 0;
    mCapacity = 0;
}

TCollection::~TCollection()
{
    clear();
}

}

extern char transTelInvalid __asm__("d_0809b544");

class CTransTel {
public:
    CTransTel(int a, int b, int c);
    virtual ~CTransTel();
    int read(int n, const char *p) __asm__("FUN_08064c80");
    int start(int n, const char *p) __asm__("FUN_08064908");

    int m4;
    int m8;
};

class CTransTelBuffer {
public:
    CTransTelBuffer(int size);
    virtual ~CTransTelBuffer();
    void reset() __asm__("FUN_0806422c");
    int append(int len, const void *data) __asm__("FUN_08064274");
    CTransTel &next(int *key) __asm__("FUN_0806411c");

    char *mBuf;
    CTransTel mTel;
    int mRead;
    int mWrite;
    int mSize;
    int mNeed;
    int mState;
    Ndr::TCollection mList;
    CMutex mMutex;
};

CTransTelBuffer::CTransTelBuffer(int size)
    : mBuf(0), mTel(0, 0, 0), mRead(0), mWrite(0), mSize(0), mNeed(0), mState(0),
      mList(&transTelInvalid, 0, 20, 10), mMutex("TransTelBuffer")
{
    mBuf = (char *)malloc(size);
    if (mBuf == 0) {
        CTrace::instance();
        CTrace::point(0x578, 5);
        CTrace::log(1, "CTransTelBuffer::ctor, no memory to allocate %ld Bytes\n", size);
        return;
    }
    mSize = size;
}

CTransTelBuffer::~CTransTelBuffer()
{
    if (mBuf != 0)
        free(mBuf);
}

CTransTel &CTransTelBuffer::next(int *key)
{
    if (mBuf == 0) {
        *key = -1;
        return mTel;
    }
    int avail = mWrite - mRead;
    if (mState == 1) {
        if (mNeed <= avail) {
            mTel.read(mNeed, mBuf + mRead);
            mRead += mNeed;
            mState = 0;
            mNeed = 0;
            *key = 0;
        } else {
            mTel.read(avail, mBuf + mRead);
            mRead += avail;
            mNeed -= avail;
            *key = -1;
        }
    } else {
        if (avail <= 23) {
            mNeed = 24 - avail;
            *key = -1;
        } else {
            int len = 0;
            memcpy(&len, mBuf + mRead + 4, 4);
            if (len > avail) {
                mTel.start(avail, mBuf + mRead);
                mNeed = len - avail;
                mState = 1;
                *key = -1;
                mRead += avail;
            } else {
                mTel.start(len, mBuf + mRead);
                mNeed = 0;
                *key = 0;
                mRead += len;
            }
        }
    }
    if (mRead >= mWrite) {
        mWrite = 0;
        mRead = 0;
    }
    return mTel;
}

void CTransTelBuffer::reset()
{
    if (mBuf != 0) {
        free(mBuf);
        mBuf = 0;
    }
    mRead = 0;
    mWrite = 0;
    mSize = 0;
    mNeed = 0;
}

int CTransTelBuffer::append(int len, const void *data)
{
    int ret = -1;
    if (data == 0)
        return ret;
    if (mBuf == 0) {
        mBuf = (char *)malloc(len);
        if (mBuf == 0) {
            CTrace::instance();
            CTrace::point(0x578, 5);
            CTrace::log(1, "CTransTelBuffer::append, no memory to allocate %ld Bytes\n", len);
        } else {
            memcpy(mBuf, data, len);
            mRead = 0;
            mWrite = len;
            mSize = len;
            ret = 0;
        }
    } else {
        int need = mWrite + len;
        if (mSize < need) {
            char *p = (char *)realloc(mBuf, need);
            if (p == 0) {
                CTrace::instance();
                CTrace::point(0x578, 5);
                CTrace::log(1, "CTransTelBuffer::append, no memory to allocate %ld Bytes\n", len);
                reset();
            } else {
                mBuf = p;
                memcpy(mBuf + mWrite, data, len);
                mSize = need;
                mWrite = need;
                ret = 0;
            }
        } else {
            memcpy(mBuf + mWrite, data, len);
            mWrite += len;
            ret = 0;
        }
    }
    return ret;
}

void transTelInit(void *t, int a, int b, int c) __asm__("FUN_08064754");
void transTelExit(void *t) __asm__("FUN_08064a24");

void staticInit(int init, int prio) __asm__("FUN_08064630");
void globalInit() __asm__("FUN_08064694");
void globalExit() __asm__("FUN_080646b0");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        transTelInit(&transTelInvalid, 0, 0, 0);
    if (int c = (prio == 0xffff) & (init == 0))
        transTelExit(&transTelInvalid);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
