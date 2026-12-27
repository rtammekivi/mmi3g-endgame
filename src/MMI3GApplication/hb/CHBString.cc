/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 memmove=0x0804929c vsnprintf=0x08049d70 strlen=0x0804cc08 strcmp=0x0804bcd4 _ZdlPv=0x0807e414 _Znwj=0x0807e738 atomic_add=0x0804992c atomic_sub_value=0x0804aac8 _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
typedef __builtin_va_list va_list;
#define CHBSTRING_IMPL
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" unsigned strlen(const char *s);
extern "C" void *memcpy(void *dst, const void *src, unsigned n);


extern const CHBTraceInfo traceStringFromText __asm__("d_09a6b4d0");

CHBString &CHBString::operator=(const CHBString &s)
{
    if (m_p != s.m_p) {
        release();
        m_p = s.m_p;
        grow(0, *(unsigned *)(s.m_p + 4));
    }
    return *this;
}

CHBString::CHBString(const char *s) : m_p(hbEmptyString)
{
    CHBTrace trace(&traceStringFromText);
    if (s)
        assign(s, strlen(s));
}

CHBString CHBString::mid(int n) const
{
    if (n == 0 || length() == 0)
        return CHBString();
    unsigned size = 0;
    unsigned count = n;
    if (count > (unsigned)length())
        count = length();
    const char *p = m_p + 17 + *(int *)(m_p + 8);
    for (unsigned i = 0; i < count; i++) {
        p--;
        size++;
        while ((*p & (char)0xc0) == (char)0x80) {
            p--;
            size++;
        }
    }
    CHBString s(size);
    memcpy(s.m_p + 17, p, size + 1);
    *(unsigned *)(s.m_p + 12) = count;
    *(unsigned *)(s.m_p + 8) = size;
    return s;
}

CHBString CHBString::mid(const CHBStringIterator &from) const
{
    const char *p = from.m_p;
    if (p >= m_p + 17 && p <= m_p + 17 + size()) {
        unsigned length = 0;
        unsigned count = 0;
        const char *e = m_p + 17 + size();
        while (e > p) {
            e--;
            length++;
            while ((*e & (char)0xc0) == (char)0x80) {
                e--;
                length++;
            }
            count++;
        }
        CHBString s(length);
        memcpy(s.m_p + 17, e, length + 1);
        *(unsigned *)(s.m_p + 12) = count;
        *(unsigned *)(s.m_p + 8) = length;
        return s;
    }
    return CHBString();
}

int CHBString::format(const char *fmt, ...)
{
    va_list ap;
    char buf[257];
    __builtin_va_start(ap, fmt);
    return vformat(buf, sizeof(buf), fmt, ap);
}

extern "C" int strcmp(const char *a, const char *b);
extern const unsigned char hbUtf8Length[] __asm__("d_09a31290");

CHBStringIterator CHBString::begin() const
{
    return CHBStringIterator(m_p + 17);
}

CHBStringIterator CHBString::find(const CHBString &s) const
{
    return find(CHBStringIterator(m_p + 17), s, 1);
}

CHBStringIterator CHBString::find(const CHBString &s, const CHBStringIterator &from) const
{
    return find(from, s, 1);
}

CHBStringIterator CHBString::findLast(const CHBString &s) const
{
    return find(end(), s, 0);
}

CHBString operator+(const CHBString &a, const CHBString &b)
{
    CHBString s(a);
    s += b;
    return s;
}

CHBString &CHBString::operator=(const char *s)
{
    *this = CHBString(s);
    return *this;
}

bool CHBString::operator==(const CHBString &s) const
{
    if (length() != s.length())
        return false;
    if (m_p == s.m_p)
        return true;
    return strcmp(c_str(), s.c_str()) == 0;
}

bool CHBString::operator!=(const CHBString &s) const
{
    if (length() != s.length())
        return true;
    if (strcmp(c_str(), s.c_str()) != 0)
        return true;
    return false;
}

int CHBStringIterator::operator*() const
{
    const unsigned char *p = (const unsigned char *)m_p;
    unsigned char len = hbUtf8Length[*p];
    int value = (char)*p;
    if (len > 1) {
        value = (char)(*p & (0xff >> (len + 1)));
        len--;
        value <<= len * 6;
        len--;
        do {
            p++;
            value |= (*p & 0x3f) << (len * 6);
        } while (len-- != 0);
    }
    return value;
}

CHBStringIterator CHBStringIterator::operator++(int)
{
    CHBStringIterator old(*this);
    advance(*this, 1);
    return old;
}

void CHBStringIterator::advance(const CHBStringIterator &from, int n)
{
    CHBStringIterator *it = const_cast<CHBStringIterator *>(&from);
    int valid = it != 0;
    int moves = n != 0;
    if (valid & moves) {
        int count = n;
        int dir = 1;
        if (n < 0) {
            count = -n;
            dir = -1;
            if (*it->m_p == 0) {
                it->m_p--;
                count--;
                while ((*it->m_p & (char)0xc0) == (char)0x80)
                    it->m_p--;
            }
        }
        for (int i = 0; i < count; i++) {
            if (*it->m_p != 0) {
                do
                    it->m_p += dir;
                while ((*it->m_p & (char)0xc0) == (char)0x80);
            } else {
                if (n < 0)
                    it->m_p++;
                i = count;
            }
        }
    }
}

static inline int isWithinRange(const char *p, const char *next, const char *end)
{
    int nonNull = *p != 0;
    int within = next <= end;
    return nonNull & within;
}

int CHBStringIterator::operator-(const CHBStringIterator &it) const
{
    int step = 1;
    const char *p = it.m_p;
    const char *end = m_p;
    if (p > end) {
        const char *tmp = p;
        p = end;
        end = tmp;
        step = -1;
    }
    int count = 0;
    const char *next = p;
    unsigned char len = hbUtf8Length[(unsigned char)*p];
    if (len <= 6)
        next += len;
    else
        next = end + 1;
    while (isWithinRange(p, next, end)) {
        p = next;
        count += step;
        unsigned char stepLen = hbUtf8Length[(unsigned char)*next];
        const char *after;
        if (stepLen <= 6)
            after = next + stepLen;
        else
            after = end + 1;
        next = after;
    }
    return count;
}

int CHBString::at(int i) const
{
    CHBStringIterator it = begin();
    it.advance(it, i);
    return *it;
}

extern "C" void atomic_add(volatile unsigned *loc, unsigned incr);
extern "C" unsigned atomic_sub_value(volatile unsigned *loc, unsigned decr);
void operator delete(void *p);
void *operator new(unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
extern const char sourceFileString[] __asm__("s_093d5338");
extern const char msgBadCapacity[] __asm__("s_093d5348");
extern const char msgBadUtf8[] __asm__("s_093d5378");

void CHBString::release()
{
    if (m_p != hbEmptyString) {
        if (*(unsigned *)m_p == 0)
            hbAssertFailed(1226, sourceFileString);
        else {
            bool shared = atomic_sub_value((unsigned *)m_p, 1) != 1;
            if (!shared) {
                delete m_p;
                m_p = hbEmptyString;
            }
        }
    }
}

void CHBString::grow(int keep, unsigned n)
{
    if (keep || !(*(unsigned *)(m_p + 4) >= n)) {
        if (*(unsigned *)m_p <= 1 && *(unsigned *)(m_p + 4) >= n)
            return;
        unsigned size = n + 20;
        if (n > size) {
            CHBFormatString msg(msgBadCapacity, n);
            hbCheckFailed(1179, sourceFileString, msg.c_str());
        }
        char *p = (char *)operator new(size);
        if (n >= *(unsigned *)(m_p + 4))
            memcpy(p, m_p, *(unsigned *)(m_p + 4) + 20);
        else if (m_p != hbEmptyString)
            memcpy(p, m_p, size);
        else
            memcpy(p, m_p, 20);
        *(unsigned *)p = 1;
        *(unsigned *)(p + 4) = n;
        release();
        m_p = p;
    } else
        atomic_add((unsigned *)m_p, 1);
}

void CHBString::assign(const char *s, unsigned size)
{
    CHBTrace trace(&traceStringFromText);
    unsigned pos = 0;
    grow(1, size);
    const char *q = s;
    while (pos < size) {
        unsigned char len = hbUtf8Length[(unsigned char)*q++];
        unsigned next = pos + len;
        int bad = next > size || len == 0xff;
        if (bad) {
            trace.error(msgBadUtf8);
            break;
        }
        if (len > 1) {
            unsigned char k = len - 1;
            while (k-- != 0) {
                char c = *q;
                if (!((c & 0x80) && !(c & 0x40)))
                    break;
                q++;
            }
            if (++k != 0) {
                trace.error(msgBadUtf8);
                break;
            }
        }
        pos = next;
        (*(unsigned *)(m_p + 12))++;
    }
    *(unsigned *)(m_p + 8) = pos;
    if (pos) {
        memcpy(m_p + 17, s, *(unsigned *)(m_p + 8));
        m_p[17 + *(unsigned *)(m_p + 8)] = 0;
    }
}

void CHBString::truncate(int n)
{
    if ((unsigned)n < *(unsigned *)(m_p + 12)) {
        unsigned size = 0;
        for (unsigned i = 0; i < (unsigned)n; i++)
            size += hbUtf8Length[(unsigned char)m_p[17 + size]];
        char *old = m_p;
        unsigned capacity = *(unsigned *)(old + 4);
        grow(1, size);
        if (old == m_p)
            *(unsigned *)(old + 4) = capacity;
        m_p[17 + size] = 0;
        *(unsigned *)(m_p + 12) = n;
        *(unsigned *)(m_p + 8) = size;
    }
}

CHBString &CHBString::operator+=(const CHBString &s)
{
    if (s.length() != 0) {
        grow(1, size() + s.size());
        memcpy(m_p + 17 + size(), s.m_p + 17, s.size() + 1);
        *(unsigned *)(m_p + 12) = length() + s.length();
        *(unsigned *)(m_p + 8) = size() + s.size();
    }
    return *this;
}

CHBString &CHBString::operator+=(const char *s)
{
    if (s && *s)
        return *this += CHBString(s);
    return *this;
}

extern "C" int vsnprintf(char *buf, unsigned size, const char *fmt, va_list ap);
extern "C" void *memmove(void *dst, const void *src, unsigned n);
extern const CHBTraceInfo traceStringFormat __asm__("d_09a6b4c4");

int CHBString::vformat(char *buf, int size, const char *fmt, va_list ap)
{
    CHBTrace trace(&traceStringFormat);
    int truncated = 0;
    int n = vsnprintf(buf, size, fmt, ap);
    if ((unsigned)n > (unsigned)(size - 1)) {
        n = size - 1;
        truncated = 1;
    }
    buf[size - 1] = 0;
    int count = 0;
    int pos = 0;
    const char *q = buf;
    while (pos < n) {
        unsigned char len = hbUtf8Length[(unsigned char)*q++];
        unsigned next = pos + len;
        int bad = next > (unsigned)n || len == 0xff;
        if (bad) {
            trace.error(msgBadUtf8);
            break;
        }
        if (len > 1) {
            unsigned char k = len - 1;
            while (k-- != 0) {
                char c = *q;
                if (!((c & 0x80) && !(c & 0x40)))
                    break;
                q++;
            }
            if (++k != 0) {
                trace.error(msgBadUtf8);
                break;
            }
        }
        pos = next;
        count++;
    }
    grow(1, pos);
    memmove(m_p + 17, buf, pos + 1);
    *(unsigned *)(m_p + 12) = count;
    *(unsigned *)(m_p + 8) = pos;
    m_p[17 + *(unsigned *)(m_p + 8)] = 0;
    return !truncated;
}

extern const char msgReplaceCapacity[] __asm__("s_093d53e0");

static inline int notEnd(const char *p) { return *p != 0; }
static inline int below(unsigned a, unsigned b) { return a < b; }

CHBString &CHBString::replace(CHBStringIterator &at, unsigned n, const CHBString &s)
{
    if (at.m_p >= m_p + 17 && at.m_p <= m_p + 17 + *(unsigned *)(m_p + 8)) {
        if (n == 0)
            return insert(at, s);
        if (at.m_p < m_p + 17 + *(unsigned *)(m_p + 8)) {
            unsigned count = 0;
            const char *p = at.m_p;
            while (notEnd(p) & below(count, n)) {
                count++;
                p += hbUtf8Length[(unsigned char)*p];
            }
            int pos = at.m_p - m_p - 17;
            int len = p - at.m_p;
            unsigned capacity = *(unsigned *)(m_p + 4);
            if (capacity > capacity + 20) {
                CHBFormatString msg(msgReplaceCapacity, capacity);
                hbCheckFailed(500, sourceFileString, msg.c_str());
            }
            char *old = (char *)operator new(*(unsigned *)(m_p + 4) + 20);
            memcpy(old, m_p, *(unsigned *)(m_p + 4) + 20);
            grow(1, *(unsigned *)(m_p + 8) - len + *(unsigned *)(s.m_p + 8));
            memmove(m_p + 17 + pos + *(unsigned *)(s.m_p + 8), old + 17 + pos + len,
                    *(unsigned *)(old + 8) - pos - len + 1);
            memmove(m_p + 17 + pos, s.m_p + 17, *(unsigned *)(s.m_p + 8));
            at.m_p = m_p + 17 + pos;
            *(unsigned *)(m_p + 8) += *(unsigned *)(s.m_p + 8) - len;
            *(unsigned *)(m_p + 12) += *(unsigned *)(s.m_p + 12) - count;
            delete old;
        }
        return *this;
    }
    return *this;
}
