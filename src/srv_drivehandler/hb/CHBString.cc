/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN9CHBStringC1EPKc=0x08050088 _ZN9CHBStringC1ERKS_=0x08050474 _ZN9CHBStringC1Ej=0x08050494 _ZN9CHBStringD1Ev=0x0804fd4c _ZdlPv=0x08054dcc _Znwj=0x080550a0 _ZN15CHBFormatStringC1EPKcz=0x080494e8 _ZN15CHBFormatStringD1Ev=0x0804931c */
typedef __builtin_va_list va_list;
#define CHBSTRING_IMPL
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" unsigned strlen(const char *s);
extern "C" void *memcpy(void *dst, const void *src, unsigned n);


extern const CHBTraceInfo traceStringFromText __asm__("d_08080624");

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
extern const unsigned char hbUtf8Length[] __asm__("d_0807f508");

CHBStringIterator CHBString::find(const CHBString &s) const
{
    return find(CHBStringIterator(m_p + 17), s, 1);
}

CHBStringIterator CHBString::end() const
{
    return CHBStringIterator(m_p + size() + 17);
}

CHBString &CHBString::append(const CHBString &s)
{
    if (s.length())
        return *this += s;
    return *this;
}

CHBString &CHBString::append(const char *s)
{
    if (s && *s)
        return *this += s;
    return *this;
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

extern "C" void atomic_add(volatile unsigned *loc, unsigned incr);
extern "C" unsigned atomic_sub_value(volatile unsigned *loc, unsigned decr);
void operator delete(void *p);
void *operator new(unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_08055810");
extern const char sourceFileString[] __asm__("s_08076aa0");
extern const char msgBadCapacity[] __asm__("s_08076ab0");
extern const char msgBadUtf8[] __asm__("s_08076ae0");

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
extern const CHBTraceInfo traceStringFormat __asm__("d_08080618");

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


