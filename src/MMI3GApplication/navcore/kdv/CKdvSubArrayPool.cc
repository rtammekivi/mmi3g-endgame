/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "CKdvMetaArray.h"
#include "kdvTrace.h"

extern const char s_file[] __asm__("s_0989f68c");
extern const char s_constFile[] __asm__("s_098a1778");
extern const char s_acquireFailed[] __asm__("s_098a17d0");
extern const char s_acquire[] __asm__("s_098a17f4");

void navAssert(int value, const char *file, int line) __asm__("FUN_08e8ba78");

SKdvSubArray *CKdvSubArrayPool::subArray(unsigned short number)
{
    if ((unsigned short)(number - 1) >= SUB_ARRAY_COUNT)
        navAssert(0, s_file, 106);
    return &m_subArrays[number - 1];
}

const SKdvSubArray *CKdvSubArrayPool::constSubArray(unsigned short number) const
{
    if ((unsigned short)(number - 1) >= SUB_ARRAY_COUNT)
        navAssert(0, s_constFile, 113);
    return &m_subArrays[number - 1];
}

unsigned short CKdvSubArrayPool::acquire()
{
    unsigned short number = *m_free;
    if (!number)
        kdvTrace(&traceKdvWay, s_acquireFailed);
    else {
        *m_free = next(number);
        setNext(number, 0);
        kdvTrace(0, s_acquire, number);
    }
    return number;
}

void CKdvSubArrayPool::init()
{
    *m_free = 0;
    for (unsigned short i = 1; i <= SUB_ARRAY_COUNT; i++)
        release(i);
}

void CKdvSubArrayPool::releaseAll(unsigned short number)
{
    while (number) {
        unsigned short following = next(number);
        release(number);
        number = following;
    }
}
