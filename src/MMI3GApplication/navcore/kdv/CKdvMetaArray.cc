/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 _ZN16CKdvMetaArrayPosC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderP16SKdvMetaArrayPos=0x08ed69a6 _ZN16CKdvMetaArrayPosD1Ev=0x08ed6994 _ZN21CKdvMetaArrayIteratorC1EP16CKdvSubArrayPoolP19SKdvMetaArrayHeaderi=0x08ed743c */
#include "CKdvMetaArray.h"
#include "kdvTrace.h"

extern const char s_file[] __asm__("s_098a1944");
extern const char s_assignFailed[] __asm__("s_098a19b4");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

void navAssert(int value, const char *file, int line) __asm__("FUN_08e8ba78");

static inline void check(int condition, int line)
{
    if (!condition)
        navAssert(0, s_file, line);
}

void CKdvMetaArray::clear()
{
    check(!m_isReadOnly, 82);
    m_pool->releaseAll(m_header->m_first);
    m_header->m_first = m_header->m_last = m_pool->acquire();
    m_header->m_count = 0;
    SKdvSubArray *subArray = m_pool->subArray(m_header->m_last);
    if (subArray)
        clearWayInfo(&subArray->m_info);
}

void CKdvMetaArray::assign(const CKdvMetaArray &other)
{
    check(!m_isReadOnly, 152);
    clear();
    unsigned short from = other.m_header->m_first;
    unsigned short number = m_header->m_first;
    SKdvSubArray *to = m_pool->subArray(number);
    const SKdvSubArray *source = m_pool->subArray(from);
    do {
        memcpy(to->m_twids, source->m_twids, source->m_count * sizeof(unsigned));
        to->m_info = source->m_info;
        to->m_count = source->m_count;
        m_header->m_count += source->m_count;
        from = source->m_next;
        if (from) {
            unsigned short next = m_pool->acquire();
            if (next) {
                to->m_next = next;
                m_header->m_last = next;
                to = m_pool->subArray(next);
                source = m_pool->subArray(from);
                to->m_previous = number;
            } else
                kdvTrace(&traceKdvWay, s_assignFailed);
            number = next;
        } else
            number = 0;
    } while (number);
}

CKdvMetaArrayIterator::CKdvMetaArrayIterator(CKdvSubArrayPool *pool, SKdvMetaArrayHeader *header, int position)
    : m_position(), m_current(pool, header, &m_position)
{
    if (position >= 0) {
        CKdvMetaArrayPos &toBegin = m_current;
        toBegin.toStart();
        m_current.moveTo(position);
    } else {
        m_current.toEnd();
    }
    if (position) {
    }
}
