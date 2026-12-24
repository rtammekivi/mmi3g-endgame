/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CNavTelegram.h"

const int &smallerValue(const int &left, const int &right) __asm__("FUN_08f3a438");
const int &largerValue(const int &left, const int &right) __asm__("FUN_08f3a452");

int CNavTelegram::putText(const char *text, int length)
{
    enum { ShortBits = 6, LongBits = 8, MaximumStep = 31, LargeStep = 31, SmallStep = -32 };

    m_stream.put(0, 2);
    m_stream.put(length, 8);
    if (length) {
        m_stream.put(*text++, 8);
        while (--length > 0) {
            int step = text[0] - text[-1];
            if (step >= MaximumStep) {
                m_stream.put(LargeStep, ShortBits);
                m_stream.put(step, LongBits);
            } else if (step <= SmallStep) {
                m_stream.put(SmallStep, ShortBits);
                m_stream.put(step, LongBits);
            } else {
                m_stream.put(step, ShortBits);
            }
            text++;
        }
    }
    return 1;
}

static inline int isShorter(unsigned range, unsigned limit, int bits)
{
    return range < limit && bits > 2;
}

int CNavTelegram::putWords(const int *words, int count)
{
    int largest = -0x7fffffff - 1;
    int smallest = 0x7fffffff;
    int isEmpty = !count || !words;
    if (isEmpty)
        return 0;
    m_stream.put(0, 2);
    int step;
    int i;
    for (i = 1; i < count; i++) {
        step = words[i] - words[i - 1];
        largest = largerValue(largest, step);
        smallest = smallerValue(smallest, step);
    }
    unsigned range = largest - smallest;
    if (range & 0xc0000000) {
        m_stream.put(0, 3);
        m_stream.put(count - 1, 8);
        m_stream.put(31, 7);
        for (i = 0; i < count; i++)
            m_stream.put(words[i], 32);
        return 1;
    }
    int bits = 32;
    unsigned limit = 0x40000000;
    while (isShorter(range, limit, bits)) {
        limit >>= 1;
        bits--;
    }
    m_stream.put(1, 3);
    m_stream.put(count - 1, 8);
    m_stream.put(bits - 1, 7);
    m_stream.put(words[0], 32);
    for (i = 1; i < count; i++) {
        step = words[i] - words[i - 1];
        m_stream.put(step, bits);
    }
    return 1;
}
