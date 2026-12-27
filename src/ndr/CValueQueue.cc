/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fweb */
/* asmtree-syms: _ZTV11CValueQueue=0x0809764c _ZN11CValueQueueC1EiPKcS1_i=0x08087b6c _ZN11CValueQueueD1Ev=0x08087aec _ZN11CValueQueueD0Ev=0x08087a64 _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 */
/* asmtree-syms: _ZN6CMutexC1EPKc=0x08081f10 _ZN6CMutexD1Ev=0x08081ffc _ZN6CValueC1Ev=0x08048910 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x08055f98 _ZN5TListIP10CIOSObjectED1Ev=0x08054f70 _ZN5TListIP10CIOSObjectE3addEiS1_=0x080552e8 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08056322 _ZN5TListIP10CIOSObjectE5objAtEi=0x08054448 */
#include <string.h>
#include "CValueQueue.h"
#include "CTrace.h"

void *operator new(unsigned n) throw();

extern template class TList<CIOSObject *>;

extern CIOSObject valueQueueInvalid __asm__("d_0809ac94");

int CValueQueue::empty(int handle)
{
    return mPos[handle] <= 0;
}

void CValueQueue::deleteReadHandle(unsigned handle)
{
    if (handle > 9) {
        debugErr("CValueQueue::deleteReadHandle failed with wrong handle value[%d]\n", handle);
        return;
    }
    mRead[handle] = -1;
    mHandles--;
    mPos[handle] = 0;
}

int CValueQueue::size(int handle)
{
    int r = -1;
    if (mRead[handle] != -1)
        r = mPos[handle];
    return r;
}

int CValueQueue::calcQueueSize(int handle)
{
    int sum = 0;
    int n = mWrite + 1;
    if (n >= mSize)
        n = 0;
    for (int i = 0; i < n; i++)
        sum += ((CValue *)mValues.objAt(i))->totalSize();
    debugErr("CValueQueue::calcQueueSize: %ld\n", sum);
    return sum;
}

int CValueQueue::createReadHandle()
{
    int h = -1;
    for (int i = 0; i < 10; i++) {
        if (mRead[i] < 0) {
            h = i;
            mRead[i] = mWrite;
            if (mRead[i] != -1) {
                if (++mRead[i] >= mSize)
                    mRead[i] = 0;
            }
            mHandles++;
            mPos[i] = 0;
            if (strnicmp((const char *)name().payload(), "MSQ", 3) == 0) {
                debugErr("CValueQueue::createReadHandle -> use the whole buffer content and start in large queue mode\n");
                mRead[i] = 0;
                mPos[i] = calcQueueSize(i);
                debugErr("CValueQueue::createReadHandle -> the writeHandle is [%d]\n", mWrite);
            }
            break;
        }
    }
    return h;
}

void CValueQueue::lock()
{
    mMutex.lock(-1);
}

void CValueQueue::unlock()
{
    mMutex.unlock();
}

CValueQueue::CValueQueue(int id, const char *name, const char *b, int size)
    : CIOSObject(id, name, b, ""), mValues(&valueQueueInvalid, size, 5), mHandles(0), mSize(size),
      mWrite(size), mMutex(name)
{
    for (int i = 0; i < 10; i++) {
        mRead[i] = -1;
        mPos[i] = 0;
    }
    for (int i = 0; i < size; i++) {
        CValue *v = new CValue;
        mValues.add(i, (CIOSObject *)v);
    }
    memset(mF8, 0, sizeof(mF8));
    memset(m14c, 0, sizeof(m14c));
}

CValueQueue::~CValueQueue()
{
    for (int i = 0; i < mSize; i++)
        delete (CValue *)mValues.objOfKey(i);
}

CIOSObject *CValueQueue::readValue(int handle)
{
    if (mRead[handle] < 0)
        return &valueQueueInvalid;
    return mValues.objAt(mRead[handle]);
}

int CValueQueue::put(const void *buf, unsigned n)
{
    advance();
    ((CValue *)mValues.objAt(mWrite))->setRaw(n, buf);
    return 0;
}

int CValueQueue::advance()
{
    int ret = 0;
    if (++mWrite >= mSize)
        mWrite = 0;
    for (int i = 0; i < 10; i++) {
        if (mRead[i] == mWrite) {
            int n = -1;
            if (mRead[i] != -1)
                n = mPos[i];
            if (n > 0) {
                CValue *v = (CValue *)readValue(i);
                int id;
                memcpy(&id, v->payload(), 4);
                if (strnicmp((const char *)name().payload(), "ENG", 3) != 0) {
                    if (strnicmp((const char *)name().payload(), "NOTIFY", 6) == 0) {
                        mF8[11 + i]++;
                        if (mF8[1 + i] != mWrite - 1)
                            debugErr("data loss on %s, id[0x%08X] for client[%d] on pos[%02d] \n",
                                     (const char *)name().payload(), id, i, mWrite);
                        if (mWrite == 0) {
                            debugErr("data loss on %s, client[%d] on pos[%02d] %02d times \n",
                                     (const char *)name().payload(), i, mWrite, mF8[11 + i]);
                            mF8[11 + i] = 0;
                        }
                        mF8[1 + i] = mWrite;
                    } else if (strnicmp((const char *)name().payload(), "MSQ", 3) == 0) {
                        m14c[11 + i]++;
                        if (m14c[1 + i] != mWrite - 1)
                            debugErr("data loss on %s, id[0x%08X] for client[%d] on pos[%02d] \n",
                                     (const char *)name().payload(), id, i, mWrite);
                        if (mWrite == 0) {
                            debugErr("data loss on %s, client[%d] on pos[%02d] %02d times \n",
                                     (const char *)name().payload(), i, mWrite, m14c[11 + i]);
                            m14c[11 + i] = 0;
                        }
                        m14c[1 + i] = mWrite;
                    } else {
                        debugErr("data loss on %s, client[%d] on pos[%02d] device not supported \n",
                                 (const char *)name().payload(), i, mWrite);
                    }
                }
                if (mRead[i] != -1) {
                    if (++mRead[i] >= mSize)
                        mRead[i] = 0;
                }
                int sz = v->totalSize();
                if (mRead[i] != -1) {
                    mPos[i] -= sz;
                    if (mPos[i] < 0)
                        mPos[i] = 0;
                }
                ret = -1;
            }
        }
    }
    return ret;
}

int CValueQueue::read(int handle, void **buf)
{
    CValue *v = (CValue *)readValue(handle);
    int n;
    if (v->scalar() != 0 || v->type() != 0) {
        n = v->totalSize();
        if (mRead[handle] != -1) {
            mPos[handle] -= n;
            if (mPos[handle] < 0)
                mPos[handle] = 0;
        }
    } else {
        n = 0;
    }
    if (mRead[handle] != -1) {
        if (++mRead[handle] >= mSize)
            mRead[handle] = 0;
    }
    if (strnicmp((const char *)name().payload(), "MSQ", 3) != 0) {
        if (buf != 0)
            *buf = v->header();
    } else {
        if (buf != 0)
            *buf = v->payload();
        n -= 8;
        if (n < 0)
            n = 0;
    }
    return n;
}

static inline void moved(CValueQueue *q, int n)
{
    for (int i = 0; i < 10; i++)
        if (q->mRead[i] != -1)
            q->mPos[i] += n;
}

int CValueQueue::write(const void *buf, unsigned n)
{
    if (strnicmp((const char *)name().payload(), "MSQ", 3) == 0) {
        CValue *v = &mValue;
        v->setBytes(buf, n);
        int r = put(v->header(), v->totalSize());
        moved(this, v->totalSize());
        return r;
    }
    int r = put(buf, n);
    moved(this, n);
    return r;
}
