/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 */
#include "CKdvMetaArray.h"

extern const char s_file[] __asm__("s_098a1894");

extern "C" void *memcpy(void *to, const void *from, unsigned size);

void navAssert(int value, const char *file, int line) __asm__("FUN_08e8ba78");

static inline void check(int condition, int line)
{
    if (!condition)
        navAssert(0, s_file, line);
}

int CKdvMetaArrayPos::isBeforeFirst()
{
    if (m_position->m_index == -1) {
        const SKdvSubArray *current = subArray();
        return current && !current->m_previous;
    }
    return 0;
}

CKdvMetaArrayPos &CKdvMetaArrayPos::operator=(const CKdvMetaArrayPos &other)
{
    check(m_header == other.m_header, 123);
    if (this != &other) {
        *m_position = *other.m_position;
        load();
        m_isReadOnly = other.m_isReadOnly;
    }
    return *this;
}

int CKdvMetaArrayPos::isInFirst()
{
    if (m_position->m_index > 0 || m_position->m_position > 0)
        return 0;
    const SKdvSubArray *current = subArray();
    return current && !current->m_previous;
}

void CKdvMetaArrayPos::nextSubArray()
{
    check(!m_isReadOnly, 297);
    m_position->m_position += SUB_ARRAY_SIZE;
    if (subArray())
        m_position->m_subArray = m_subArray->m_next;
    load();
}

void CKdvMetaArrayPos::previousSubArray()
{
    check(!m_isReadOnly, 319);
    m_position->m_position -= SUB_ARRAY_SIZE;
    if (subArray())
        m_position->m_subArray = m_subArray->m_previous;
    load();
}

void CKdvMetaArrayPos::stepBack()
{
    check(!m_isReadOnly, 471);
    if (!isAtStart() && m_position->m_position != NO_POSITION)
        previous();
}

void CKdvMetaArrayPos::moveTo(int position)
{
    check(!m_isReadOnly, 250);
    check(m_position->m_position >= NO_POSITION && m_position->m_position <= m_header->m_count, 251);
    if (position < 0)
        toStart();
    else if (position >= m_header->m_count)
        toEnd();
    else if (position > m_position->m_position) {
        while (!isAtEnd() && position != m_position->m_position)
            if (position - m_position->m_position > SUB_ARRAY_SIZE)
                nextSubArray();
            else
                next();
    } else if (position < m_position->m_position) {
        while (!isAtStart() && position != m_position->m_position)
            if (m_position->m_position - position > SUB_ARRAY_SIZE)
                previousSubArray();
            else
                previous();
    }
}

void CKdvMetaArrayPos::skipSubArray()
{
    check(!m_isReadOnly, 338);
    if (!isAtEnd() && m_position->m_position != NO_POSITION) {
        if (m_position->m_index > 0)
            navAssert(0, s_file, 341);
        if (isAtStart())
            next();
        nextSubArray();
    }
}

void CKdvMetaArrayPos::skipSubArrayBack()
{
    check(!m_isReadOnly, 353);
    if (!isAtStart() && m_position->m_position != NO_POSITION) {
        check(m_position->m_index == 0, 356);
        previousSubArray();
    }
}

void CKdvMetaArrayPos::split(int *subArray, int *index)
{
    *subArray = 0;
    *index = 0;
    if (m_position->m_position != NO_POSITION) {
        *subArray = m_position->m_position / SUB_ARRAY_SIZE;
        *index = m_position->m_position % SUB_ARRAY_SIZE;
        if (!*index && isAtEnd()) {
            --*subArray;
            *index = SUB_ARRAY_SIZE;
        }
    }
}

int CKdvMetaArrayPos::isInLast()
{
    if (m_position->m_position != NO_POSITION && subArray())
        return !m_subArray->m_next;
    return 1;
}

void CKdvMetaArrayPos::readInfo(SKdvWayInfo *info)
{
    if (subArray())
        *info = m_subArray->m_info;
    else
        clearWayInfo(info);
}
