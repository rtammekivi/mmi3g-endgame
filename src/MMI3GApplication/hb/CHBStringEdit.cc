/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringC1EPKj=0x080784cc _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 memmove=0x0804929c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZN9CHBStringC1EPKc=0x08078040 */
#define CHBSTRING_IMPL
#include "CHBString.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned n);
extern "C" void *memmove(void *dst, const void *src, unsigned n);
int hbCompareMemory(const void *a, const void *b, unsigned n) __asm__("FUN_0804b44c");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
extern const unsigned char hbUtf8Length[] __asm__("d_09a31290");
extern const char sourceFileString[] __asm__("s_093d5338");
extern const char badConstructorCapacity[] __asm__("s_093d5410");

static inline int notEnd(const char *p) { return *p != 0; }
static inline int below(unsigned a, unsigned b) { return a < b; }

CHBString::CHBString(unsigned capacity) : m_p(hbEmptyString)
{
    if (capacity > capacity + 20) {
        CHBFormatString text(badConstructorCapacity, capacity);
        hbCheckFailed(161, sourceFileString, text.c_str());
    }
    if (capacity <= capacity + 20)
        grow(1, capacity);
}

CHBString::CHBString(const unsigned *text) : m_p(hbEmptyString)
{
    if (text) {
        const unsigned *end = text;
        while (*end)
            end++;
        assign(text, end);
    }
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

inline void CHBString::unshare()
{
    struct Header { unsigned m_references, m_capacity, m_size, m_length; };
    Header *old = (Header *)m_p;
    if (old->m_references > 1)
        grow(1, old->m_capacity);
    ((Header *)m_p)->m_length = old->m_length;
    ((Header *)m_p)->m_size = old->m_size;
}

void CHBString::swap(CHBString &s)
{
    unshare();
    s.unshare();
    char *p = s.m_p;
    s.m_p = m_p;
    m_p = p;
}

int CHBString::format(char *buf, int size, const char *fmt, ...)
{
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    return vformat(buf, size, fmt, ap);
}

void CHBString::truncate(const CHBStringIterator &at)
{
    char *old = m_p;
    const char *p = at.m_p;
    if (p >= old + 17 && p < old + *(unsigned *)(old + 8) + 17) {
        unsigned size = 0;
        unsigned count = 0;
        while (old + size + 17 < p) {
            size += hbUtf8Length[(unsigned char)*(old + size + 17)];
            count++;
        }
        unsigned capacity = *(unsigned *)(old + 4);
        grow(1, size);
        if (old == m_p)
            *(unsigned *)(old + 4) = capacity;
        *(m_p + size + 17) = 0;
        *(unsigned *)(m_p + 12) = count;
        *(unsigned *)(m_p + 8) = size;
    }
}

CHBString &CHBString::erase(CHBStringIterator &at, unsigned n)
{
    if (at.m_p >= m_p + 17 && at.m_p <= m_p + *(unsigned *)(m_p + 8) + 17) {
        unsigned count = 0;
        const char *q = at.m_p;
        while (notEnd(q) & below(count, n)) {
            count++;
            q += hbUtf8Length[(unsigned char)*q];
        }
        char *old = m_p;
        int pos = at.m_p - old - 17;
        int length = q - at.m_p;
        grow(1, *(unsigned *)(old + 8) - length);
        memmove(m_p + pos + 17, old + pos + length + 17, *(unsigned *)(old + 8) - pos - length + 1);
        if (m_p + pos + 17 > m_p + size() + 17)
            at.m_p = m_p + size() + 17;
        else
            at.m_p = m_p + pos + 17;
        *(unsigned *)(m_p + 8) -= length;
        *(unsigned *)(m_p + 12) -= count;
    }
    return *this;
}

CHBString &CHBString::insert(CHBStringIterator &at, const CHBString &s)
{
    if (s.length() != 0) {
        if (at.m_p >= m_p + 17 && at.m_p <= m_p + size() + 17) {
            int pos = at.m_p - m_p - 17;
            grow(1, size() + s.size());
            memmove(m_p + pos + s.size() + 17, m_p + pos + 17, *(unsigned *)(m_p + 8) - pos + 1);
            memcpy(m_p + pos + 17, s.m_p + 17, s.size());
            at.m_p = m_p + pos + 17;
            *(unsigned *)(m_p + 8) = size() + s.size();
            *(unsigned *)(m_p + 12) = length() + s.length();
        }
    }
    return *this;
}

CHBString &CHBString::append(const char *s, unsigned n)
{
    if (s && *s) {
        if (n != 0) {
            grow(1, size() + n);
            const char *p = s;
            unsigned i = 0;
            unsigned count = 0;
            while (i < n) {
                unsigned char length = hbUtf8Length[(unsigned char)*p];
                count++;
                i += length;
                p += length;
            }
            memcpy(m_p + size() + 17, s, n);
            *(unsigned *)(m_p + 12) += count;
            *(unsigned *)(m_p + 8) += n;
            *(m_p + size() + 17) = 0;
        }
    }
    return *this;
}

CHBString &CHBString::replaceAll(const CHBString &from, const CHBString &to)
{
    CHBStringIterator at = find(from);
    int fromLength = from.length();
    int toLength = to.length();
    while (at != end()) {
        replace(at, fromLength, to);
        at.advance(at, toLength);
        at = find(from, at);
    }
    return *this;
}

CHBString CHBString::mid(const CHBStringIterator &from, int n) const
{
    const char *p = from.m_p;
    if (p >= m_p + 17) {
        int inside = p < m_p + this->size() + 17;
        int wanted = n != 0;
        if ((inside & wanted) && length() != 0) {
            unsigned size = 0;
            unsigned count = 0;
            while (count < (unsigned)n && p + size < m_p + this->size() + 17) {
                size += hbUtf8Length[(unsigned char)p[size]];
                count++;
            }
            CHBString s(size);
            memcpy(s.m_p + 17, from.m_p, size);
            *(s.m_p + size + 17) = 0;
            *(unsigned *)(s.m_p + 12) = count;
            *(unsigned *)(s.m_p + 8) = size;
            return s;
        }
    }
    return CHBString();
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

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *operator new(__SIZE_TYPE__ size);
extern const char badTrimCapacity[] __asm__("s_093d53b8");
extern const char placeholder[] __asm__("d_093d540c");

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

void CHBString::assign(const unsigned *first, const unsigned *last)
{
    CHBString s;
    int ends = last != 0;
    int begins = first != 0;
    if (ends & begins) {
        s.reserve(last - first);
        unsigned pos = 0;
        while (first != last) {
            unsigned c = *first++;
            if ((int)c >= 0) {
                encodeShort(s, pos, c)
                else if (c <= 0xffff) encodeTriple(s, pos, c)
                else encodeSupplementary(s, pos, c)
                else encodeLongest(s, pos, c)
            } else {
                hbAssertFailed(1258, sourceFileString);
                first = last;
            }
            *(unsigned *)(s.m_p + 8) = pos;
            (*(unsigned *)(s.m_p + 12))++;
        }
        *(s.m_p + pos++ + 17) = 0;
    }
    swap(s);
}

void CHBString::assign(const unsigned *text, unsigned n)
{
    unsigned pos = 0;
    reserve(n);
    *(unsigned *)(m_p + 8) = pos;
    unsigned count = 0;
    while (n-- != 0) {
        unsigned c = *text++;
        count++;
        encodeShort(*this, pos, c)
        else if (c <= 0xffff) encodeTriple(*this, pos, c)
        else encodeSupplementary(*this, pos, c)
        else if ((int)c >= 0)
            encodeLongest(*this, pos, c)
        else {
            count--;
            hbAssertFailed(1514, sourceFileString);
            n = 0;
        }
    }
    *(unsigned *)(m_p + 12) = count;
    *(m_p + pos + 17) = 0;
    *(unsigned *)(m_p + 8) = pos;
}

void CHBString::assign(const unsigned short *text, unsigned n)
{
    unsigned pos = 0;
    reserve(n);
    *(unsigned *)(m_p + 8) = pos;
    *(unsigned *)(m_p + 12) = n;
    while (n-- != 0) {
        unsigned c = *text++;
        encodeShort(*this, pos, c)
        else encodeTriple(*this, pos, c)
    }
    *(m_p + pos + 17) = 0;
    *(unsigned *)(m_p + 8) = pos;
}

static inline int isSpace(const char & c)
{
    bool control = (unsigned char)(c - 9) <= 4;
    bool blank = c == ' ';
    return control | blank;
}

CHBString &CHBString::trim()
{
    unsigned leading = 0;
    const char *p = m_p + 17;
    while (*p && isSpace(*p)) {
        p++;
        leading++;
    }
    bool trailing = false;
    unsigned removed = leading;
    if (leading < *(unsigned *)(m_p + 12)) {
        p = m_p + *(unsigned *)(m_p + 8) + 16;
        while (isSpace(*p)) {
            trailing = true;
            p--;
            removed++;
        }
    }
    if (removed) {
        unsigned capacity = *(unsigned *)(m_p + 4);
        if (capacity > capacity + 20) {
            CHBFormatString text(badTrimCapacity, capacity);
            hbCheckFailed(789, sourceFileString, text.c_str());
        }
        char *old = (char *)operator new(*(unsigned *)(m_p + 4) + 20);
        memcpy(old, m_p, *(unsigned *)(m_p + 4) + 20);
        grow(1, *(unsigned *)(m_p + 4) - removed);
        memmove(m_p + 17, old + leading + 17, *(unsigned *)(old + 8) - removed + 1);
        *(unsigned *)(m_p + 12) -= removed;
        *(unsigned *)(m_p + 8) -= removed;
        if (trailing)
            *(m_p + size() + 17) = 0;
        delete old;
    }
    return *this;
}

CHBString &CHBString::arg(const CHBString &s)
{
    CHBStringIterator at = begin();
    CHBStringIterator last = s.end();
    CHBStringIterator lowestAt = last;
    unsigned lowest = 0xffffffff;
    do {
        at = find(CHBString(placeholder), at);
        at.advance(at, 1);
        unsigned digit = *at;
        if (digit - '0' <= 9) {
            if (digit < lowest) {
                lowest = digit;
                lowestAt = at;
                lowestAt.advance(lowestAt, -1);
            }
        }
    } while (at != end());
    if (lowestAt != end())
        return replace(lowestAt, 2, s);
    return *this;
}
