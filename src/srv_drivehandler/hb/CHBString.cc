/* asmtree-syms: _ZN9CHBStringD1Ev=0x0804fd4c _ZN9CHBStringC1ERKS_=0x08050474 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN15CHBFormatStringC1EPKcz=0x080494e8 _ZN15CHBFormatStringD1Ev=0x0804931c */
extern char hbEmptyString[] __asm__("d_0807f608");
extern const unsigned char hbUtf8Length[] __asm__("d_0807f508");

extern "C" void atomic_add(volatile unsigned *loc, unsigned incr);
extern "C" unsigned atomic_sub_value(volatile unsigned *loc, unsigned decr);
extern "C" void *memcpy(void *dst, const void *src, unsigned n);
void operator delete(void *p);
void *operator new(unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_08055810");
extern const char sourceFileString[] __asm__("s_08076aa0");
extern const char msgBadCapacity[] __asm__("s_08076ab0");
extern const char msgBadUtf8[] __asm__("s_08076ae0");

struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void error(const char *fmt, ...) __asm__("FUN_08050a08");

private:
    const CHBTraceInfo *const m_info;
};

extern const CHBTraceInfo traceStringFromText __asm__("d_08080624");

class CHBFormatString {
public:
    CHBFormatString(const char *fmt, ...);
    ~CHBFormatString();
    const char *c_str() const __asm__("FUN_0804932a");

private:
    char m_buf[256];
};

class CHBString;

class CHBStringIterator {
public:
    void advance(const CHBStringIterator &from, int n) __asm__("FUN_0804fc5c");

private:
    const char *m_p;
    friend class CHBString;
};

class CHBString {
public:
    CHBString(const CHBString &s);
    ~CHBString();
    void grow(int keep, unsigned n) __asm__("FUN_0804fe9c");
    void release() __asm__("FUN_0804fce4");
    void assign(const char *s, unsigned size) __asm__("FUN_0804ff84");

private:
    char *m_p;
};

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

CHBString::~CHBString()
{
    release();
}

void CHBString::grow(int keep, unsigned n)
{
    if (keep || *(unsigned *)(m_p + 4) < n) {
        if (*(unsigned *)m_p > 1 || *(unsigned *)(m_p + 4) < n) {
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
        }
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

CHBString::CHBString(const CHBString &s) : m_p(s.m_p)
{
    grow(0, *(unsigned *)(s.m_p + 4));
}
