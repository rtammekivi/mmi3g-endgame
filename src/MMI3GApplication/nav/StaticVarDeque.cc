/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates */
/* asmtree-syms: __assert=0x0804cd20 memmove=0x0804929c _ZN22StaticVarDequeIteratorC1EPc=0x09389730 _ZN22StaticVarDequeIteratorC1EPci=0x093c9c50 _ZN22StaticVarDequeIteratorC1ERKS_=0x09389740 _ZN14StaticVarDequeC1EPcji=0x093c9cb0 */
#include "StaticVarDeque.h"

extern "C" void __assert(const char *expression, const char *file, int line, const char *function);
extern "C" void *memmove(void *to, const void *from, unsigned size);

extern const char fileName[] __asm__("s_09a29720");
extern const char textBufferTooSmall[] __asm__("s_09a29704");
extern const char textIsEnd[] __asm__("s_09a29778");
extern const char textIsEmpty[] __asm__("s_09a29784");

StaticVarDequeIterator &StaticVarDequeIterator::operator++()
{
    m_data += (size() + 7) & ~3;
    int offset = ((int *)m_data)[-1];
    if (offset < 0)
        m_data += offset;
    return *this;
}

StaticVarDeque::StaticVarDeque(char *buffer, unsigned bufferSize, int count)
    : m_buffer(buffer), m_bufferSize(bufferSize), m_count(count), m_begin(buffer + 8), m_end(buffer + 8)
{
    if (bufferSize <= 8)
        __assert(textBufferTooSmall, fileName, 73, 0);
    if (count) {
        m_begin = buffer + *(int *)m_buffer + 4;
        m_end = m_begin;
        for (; count; count--) {
            StaticVarDequeIterator position(m_end);
            ++position;
            m_end = position.data();
            if (m_end > m_buffer + m_bufferSize) {
                m_end = buffer + 8;
                m_count = 0;
                *(int *)m_buffer = 8;
                break;
            }
        }
    } else {
        *(int *)m_buffer = 8;
    }
}

StaticVarDequeIterator StaticVarDeque::pushBack(unsigned size)
{
    unsigned alignedSize = (size + 3) & ~3;
    if (m_end + alignedSize > m_buffer + m_bufferSize) {
        if (m_buffer + alignedSize + 4 > m_begin)
            return StaticVarDequeIterator(0);
        StaticVarDequeIterator jump(m_end, m_buffer - m_end + 4);
        m_end = m_buffer + 8;
    }
    m_count++;
    StaticVarDequeIterator position(m_end, size);
    m_end += alignedSize + 4;
    return position;
}

StaticVarDequeIterator StaticVarDeque::erase(StaticVarDequeIterator position, int *offset)
{
    char *to;
    char *from;
    int size;
    if (m_end > position.data()) {
        to = position.data();
        if (to == m_end)
            __assert(textIsEnd, fileName, 136, 0);
        from = to + ((position.size() + 3) & ~3);
        size = m_end - from;
        m_count--;
        m_end -= (position.size() + 7) & ~3;
        to -= 4;
        size -= 4;
    } else {
        from = m_begin;
        to = m_begin + ((position.size() + 7) & ~3);
        size = position.data() - m_begin;
        m_count--;
        setBegin(to);
    }
    ++position;
    if (size)
        memmove(to, from, size);
    if (offset)
        *offset = to - from;
    return position;
}

void StaticVarDeque::popFront()
{
    if (m_begin == m_end)
        __assert(textIsEmpty, fileName, 168, 0);
    StaticVarDequeIterator position(m_begin);
    ++position;
    m_count--;
    setBegin(position.data());
}
