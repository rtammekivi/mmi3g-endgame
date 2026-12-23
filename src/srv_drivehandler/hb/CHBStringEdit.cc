/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08050474 _ZN9CHBStringC1Ej=0x08050494 _ZN9CHBStringD1Ev=0x0804fd4c _ZN15CHBFormatStringC1EPKcz=0x080494e8 _ZN15CHBFormatStringD1Ev=0x0804931c */
#define CHBSTRING_IMPL
#include "CHBString.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned n);
int hbCompareMemory(const void *a, const void *b, unsigned n) __asm__("FUN_08042f70");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_08055810");
extern const unsigned char hbUtf8Length[] __asm__("d_0807f508");
extern const char sourceFileString[] __asm__("s_08076aa0");
extern const char badConstructorCapacity[] __asm__("s_08076b78");

CHBString::CHBString(unsigned capacity) : m_p(hbEmptyString)
{
    if (capacity > capacity + 20) {
        CHBFormatString text(badConstructorCapacity, capacity);
        hbCheckFailed(161, sourceFileString, text.c_str());
    }
    if (capacity <= capacity + 20)
        grow(1, capacity);
}

CHBStringIterator CHBString::find(CHBStringIterator from, const CHBString &s, int forward) const
{
    if (from.m_p >= m_p + 17 && from.m_p <= m_p + 17 + size() && s.m_p[17] != 0 && s.length() != 0) {
        int step = 1;
        if (!forward) {
            step = -1;
            if (from.m_p == m_p + 17 + size())
                from.advance(from, -1);
        }
        while (*from.m_p != 0) {
            while (*from.m_p != 0 && *from.m_p != s.m_p[17])
                from.advance(from, step);
            if (*from.m_p != 0) {
                if (from.m_p + s.size() <= m_p + size() + 17
                    && hbCompareMemory(from.m_p, s.m_p + 17, s.size()) == 0)
                    return from;
            } else {
                return end();
            }
            from.advance(from, step);
        }
    }
    return end();
}

CHBString CHBString::left(const CHBStringIterator &to) const
{
    const char *p = to.m_p;
    if (p >= m_p + 17 && p <= m_p + size() + 17) {
        unsigned size = 0;
        unsigned count = 0;
        while (m_p + size + 17 < p) {
            size += hbUtf8Length[(unsigned char)*(m_p + size + 17)];
            count++;
        }
        CHBString s(size);
        memcpy(s.m_p + 17, m_p + 17, size);
        *(s.m_p + size + 17) = 0;
        *(unsigned *)(s.m_p + 12) = count;
        *(unsigned *)(s.m_p + 8) = size;
        return s;
    }
    return CHBString();
}

CHBString CHBString::left(int n) const
{
    if (n == 0 || length() == 0)
        return CHBString();
    unsigned size = 0;
    unsigned i = 0;
    unsigned count = n;
    if (count > (unsigned)length())
        count = length();
    for (; i < count; i++)
        size += hbUtf8Length[(unsigned char)*(m_p + size + 17)];
    CHBString s(size);
    memcpy(s.m_p + 17, m_p + 17, size);
    *(s.m_p + size + 17) = 0;
    *(unsigned *)(s.m_p + 12) = count;
    *(unsigned *)(s.m_p + 8) = size;
    return s;
}

#define encodeShort(string, pos, c) \
    if (c <= 0x7f) { \
        (string).reserve(pos + 1); \
        *((string).m_p + pos++ + 17) = c & 0x7f; \
    } \
    else if (c <= 0x7ff) { \
        (string).reserve(pos + 2); \
        *((string).m_p + pos++ + 17) = 0xc0 | c >> 6; \
        *((string).m_p + pos++ + 17) = 0x80 | (c & 0x3f); \
    }

#define encodeTriple(string, pos, c) \
    { \
        (string).reserve(pos + 3); \
        *((string).m_p + pos++ + 17) = 0xe0 | c >> 12; \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 6 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c & 0x3f); \
    }

#define encodeSupplementary(string, pos, c) \
    if (c <= 0x1fffff) { \
        (string).reserve(pos + 4); \
        *((string).m_p + pos++ + 17) = 0xf0 | c >> 18; \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 12 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 6 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c & 0x3f); \
    } \
    else if (c <= 0x3ffffff) { \
        (string).reserve(pos + 5); \
        *((string).m_p + pos++ + 17) = 0xf8 | c >> 24; \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 18 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 12 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 6 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c & 0x3f); \
    }

#define encodeLongest(string, pos, c) \
    { \
        (string).reserve(pos + 6); \
        *((string).m_p + pos++ + 17) = 0xfc | c >> 30; \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 24 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 18 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 12 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c >> 6 & 0x3f); \
        *((string).m_p + pos++ + 17) = 0x80 | (c & 0x3f); \
    }
