/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x080689dc _ZN8CHBTraceD1Ev=0x08068990 _ZN9CHBStringC1EPKc=0x08068150 _ZN9CHBStringC1ERKS_=0x08068430 _ZN9CHBStringD1Ev=0x08067e04 _ZdlPv=0x0806a364 _Znwj=0x0806a470 _ZN15CHBFormatStringC1EPKcz=0x08067ed8 _ZN15CHBFormatStringD1Ev=0x08067e7c */
typedef __builtin_va_list va_list;
#define CHBSTRING_IMPL
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" unsigned strlen(const char *s);
extern "C" void *memcpy(void *dst, const void *src, unsigned n);


extern const CHBTraceInfo traceStringFromText __asm__("d_0807620c");

CHBString &CHBString::operator=(const CHBString &s)
{
    if (m_p != s.m_p) {
        release();
        m_p = s.m_p;
        grow(0, *(unsigned *)(s.m_p + 4));
    }
    return *this;
}

CHBString::CHBString(const CHBString &s) : m_p(s.m_p)
{
    grow(0, *(unsigned *)(s.m_p + 4));
}

CHBString::~CHBString()
{
    release();
}

CHBString::CHBString(const char *s) : m_p(hbEmptyString)
{
    CHBTrace trace(&traceStringFromText);
    if (s)
        assign(s, strlen(s));
}

int CHBString::format(const char *fmt, ...)
{
    va_list ap;
    char buf[257];
    __builtin_va_start(ap, fmt);
    return vformat(buf, sizeof(buf), fmt, ap);
}

extern "C" int strcmp(const char *a, const char *b);
extern const unsigned char hbUtf8Length[] __asm__("d_08074d50");

CHBStringIterator CHBString::begin() const
{
    return CHBStringIterator(m_p + 17);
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
void hbAssertFailed(int line, const char *file) __asm__("FUN_0806bc78");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_08042ffc");
extern const char sourceFileString[] __asm__("s_08072848");
extern const char msgBadCapacity[] __asm__("s_08072858");
extern const char msgBadUtf8[] __asm__("s_08072888");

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
extern const CHBTraceInfo traceStringFormat __asm__("d_08076200");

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

CHBString &CHBString::append(const char *s)
{
    if (s && *s)
        return *this += s;
    return *this;
}
