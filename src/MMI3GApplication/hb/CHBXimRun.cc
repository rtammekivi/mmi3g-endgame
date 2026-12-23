/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -fno-implicit-templates */
/* asmtree-syms: _ZN9CHBXimRunIhE4nextEv=0x09242568 _ZN9CHBXimRunIhE4skipEj=0x092425b4 _ZN9CHBXimRunIjE4nextEv=0x092427d0 _ZN9CHBXimRunIjE4skipEj=0x09242818 _ZN9CHBXimRunItE4nextEv=0x09242a34 _ZN9CHBXimRunItE4skipEj=0x09242a88 _ZN17CHBXimColorStreamIhE4readEPjj=0x09242608 _ZN17CHBXimColorStreamIjE4readEPjj=0x0924286c _ZN17CHBXimColorStreamItE4readEPjj=0x09242ae4 _ZN17CHBXimColorStreamIhEC1EPKh=0x09242448 _ZN17CHBXimColorStreamIjEC1EPKj=0x092426b0 _ZN17CHBXimColorStreamItEC1EPKt=0x09242914 _ZN14CHBColorStreamC2Ev=0x09244718 _ZTV17CHBXimColorStreamIhE=0x099f01f8 _ZTV17CHBXimColorStreamIjE=0x099f0210 _ZTV17CHBXimColorStreamItE=0x099f0228 */
#include "CHBXimStreams.h"

template <class T>
CHBXimColorStream<T>::CHBXimColorStream(const T *data) : m_run(data)
{
}

template <class T>
int CHBXimRun<T>::next()
{
    if (m_state == XIM_RUN_NONE) {
        unsigned head = *m_next++;
        unsigned count = head & ((T)-1 >> 1);
        if (head & ((T)1 << (sizeof(T) * 8 - 1))) {
            set(XIM_RUN_LITERAL, count, 0);
            m_data = m_next;
            m_next = m_data + count;
        } else {
            T value = *m_next++;
            set(XIM_RUN_REPEATED, count, value);
        }
    }
    return m_state;
}

template <class T>
void CHBXimRun<T>::skip(unsigned count)
{
    while (count) {
        next();
        if (count < m_count) {
            m_data += count;
            set(m_state, m_count - count, m_value);
            break;
        }
        count -= m_count;
        m_data += m_count;
        set(XIM_RUN_NONE, 0, 0);
    }
}

template <class T>
void CHBXimColorStream<T>::read(unsigned *out, unsigned count)
{
    if (out) {
        while (count) {
            unsigned length = m_run.count();
            if (length > count)
                length = count;
            unsigned *end = out + length;
            if (m_run.next() == XIM_RUN_LITERAL) {
                const T *data = m_run.data();
                for (; out != end; out++)
                    *out = *data++;
            } else {
                unsigned value = m_run.value();
                for (; out != end; out++)
                    *out = value;
            }
            m_run.skip(length);
            count -= length;
        }
    }
}

template <>
void CHBXimColorStream<unsigned char>::read(unsigned *out, unsigned count)
{
    if (out) {
        while (count) {
            unsigned length = m_run.count();
            if (length > count)
                length = count;
            unsigned *end = out + length;
            if (m_run.m_state == XIM_RUN_LITERAL) {
                const unsigned char *data = m_run.data();
                for (; out != end; out++)
                    *out = *data++;
            } else {
                unsigned value = m_run.value();
                while (out != end)
                    *out++ = value;
            }
            m_run.skip(length);
            count -= length;
        }
    }
}

template class CHBXimRun<unsigned char>;
template class CHBXimRun<unsigned int>;
template class CHBXimRun<unsigned short>;
template CHBXimColorStream<unsigned char>::CHBXimColorStream(const unsigned char *);
template CHBXimColorStream<unsigned int>::CHBXimColorStream(const unsigned int *);
template CHBXimColorStream<unsigned short>::CHBXimColorStream(const unsigned short *);
template void CHBXimColorStream<unsigned int>::read(unsigned *, unsigned);
template void CHBXimColorStream<unsigned short>::read(unsigned *, unsigned);
