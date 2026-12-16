/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTrace9isEnabledEj=0x080796b0 _ZN8S0907e81C1ERKS_=0x0907d8b4 _ZN8C0907e812atEi=0x0907e81c _ZN8S0907f3eC1ERKS_=0x0907d8b4 _ZN8S0907f3eD1Ev=0x0907e804 _ZN8C0907f3e8getChildEPKcPi=0x0907f344 _ZN8C0907f3e6getNthEPKci=0x0907f3ec */
#include "CHBTrace.h"

int xmlStrLen(const char *s) __asm__("FUN_0804cc08");
int xmlStrNCmp(const char *a, const char *b, int n) __asm__("FUN_0804a25c");
void *xmlMalloc(int) __asm__("FUN_0805e5e0");
void *xmlRealloc(void *, int) __asm__("FUN_0805e680");
void xmlFree(void *) __asm__("FUN_0805e7a0");

static inline int eq2Char(char c, char a, char b) { return c == a || c == b; }

int f0907dbd0(const char *s, const char *p) __asm__("FUN_0907dbd0");
int f0907dbd0(const char *s, const char *p)
{
    if (!s)
        return 1;
    int len = xmlStrLen(s);
    if (xmlStrNCmp(s, p, len) != 0)
        return 1;
    char c = p[len];
    if (eq2Char(c, 10, 32) || eq2Char(c, 9, 13) || eq2Char(c, 47, 60) || eq2Char(c, 62, 61))
        return 0;
    return 1;
}

void *f0907df3c(void *p, int n, int gran, int sz) __asm__("FUN_0907df3c");
void *f0907df3c(void *p, int n, int gran, int sz)
{
    if (!p) {
        if (gran)
            return xmlMalloc(gran * sz);
        return xmlMalloc(sz);
    }
    if (!gran || (n % gran) == 0)
        p = xmlRealloc(p, (n + gran) * sz);
    return p;
}

struct S0907e81 {
    int a;
    S0907e81(const S0907e81 &o);
};
extern const S0907e81 gEmpty0907e81 __asm__("d_09d7e3e8");
struct Inner0907e81 {
    int m_0;
    int m_cnt;
    char pad[20];
    S0907e81 *m_items;
};
struct C0907e81 {
    Inner0907e81 *m_p;
    S0907e81 at(int i);
};

S0907e81 C0907e81::at(int i)
{
    if (!m_p || i >= m_p->m_cnt)
        return gEmpty0907e81;
    return m_p->m_items[i];
}

struct Inner0907e22 {
    char pad[8];
    int m_8;
    char pad2[20];
    void **m_32;
};
struct C0907e22 {
    Inner0907e22 *m_p;
    void **grow(int, int *, int, void **, int, int) __asm__("FUN_0907e050");
    void *add(int a, void *item, int idx) __asm__("FUN_0907e220");
};

void *C0907e22::add(int a, void *item, int idx)
{
    if (!item)
        return 0;
    if (!m_p) {
        xmlFree(item);
        return 0;
    }
    m_p->m_32 = grow(a, &idx, m_p->m_8, m_p->m_32, 4, 2);
    m_p->m_32[idx] = item;
    m_p->m_8++;
    return item;
}

struct Buf09074 {
    char pad[16];
    unsigned m_len;
    unsigned char *data() const __asm__("FUN_0807d964");
};

struct C090740a0 {
    int m_0;
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    void parse(const Buf09074 &b) __asm__("FUN_090740a0");
};

void C090740a0::parse(const Buf09074 &b)
{
    unsigned char *p = b.data();
    if (b.m_len > 7) {
        m_0 = p[0] << 8;
        m_0 += p[1];
        p += 2;
        m_8 = *p++;
        m_9 = *p++;
        m_4 = *p++ << 8;
        m_4 += *p++;
        m_10 = *p++;
        m_11 = *p++;
    }
}

struct C090743b4 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    void parse(const Buf09074 &b) __asm__("FUN_090743b4");
};

void C090743b4::parse(const Buf09074 &b)
{
    unsigned char *p = b.data();
    if (b.m_len > 8) {
        m_7 = p[0];
        m_8 = p[1];
        p += 2;
        m_9 = *p++;
        m_10 = *p++;
        m_0 = *p++ << 8;
        m_0 += *p++;
        m_4 = *p++;
        m_5 = *p++;
        m_6 = *p++;
    }
}

struct Str0907643c {
    int m_0;
    Str0907643c &operator=(const Str0907643c &o) __asm__("FUN_080641d0");
};
struct C0907643c {
    char pad[16];
    int m_16;
    unsigned short m_20;
    int m_24;
    char pad2[12];
    Str0907643c m_40;
    unsigned char m_44;
    void baseInit(int a, int b, unsigned short f, int h) __asm__("FUN_0907603c");
    void midInit(int i, unsigned short g) __asm__("FUN_090763fc");
    void init(int a, int b, int c, unsigned short d, int e, unsigned short f, unsigned short g, int h, int i, const Str0907643c &j, unsigned char k) __asm__("FUN_0907643c");
};

void C0907643c::init(int a, int b, int c, unsigned short d, int e, unsigned short f, unsigned short g, int h, int i, const Str0907643c &j, unsigned char k)
{
    baseInit(a, b, f, h);
    m_16 = c;
    m_20 = d;
    m_24 = e;
    midInit(i, g);
    m_40 = j;
    m_44 = k;
}

struct Elem0907964c {
    char d[6];
};
struct Vec0907964c {
    int m_size;
    int m_cap;
    Elem0907964c *m_data;
    int check(int n, int line) __asm__("FUN_080849a4");
    int growCap(int n) __asm__("FUN_08084a3c");
    void reserve(int n) __asm__("FUN_090795d8");
    void resize(int n, const Elem0907964c &v) __asm__("FUN_0907964c");
};

void Vec0907964c::resize(int n, const Elem0907964c &v)
{
    if (!check(n, 0x330))
        return;
    if (m_size < n) {
        if (m_cap < n)
            reserve(growCap(n));
        for (int i = m_size; i < n; i++)
            m_data[i] = v;
    }
    m_size = n;
}

void *xmlReallocGran(void *, int, int, int) __asm__("FUN_0907df3c");
struct Pair0907e1a0 { void *k; void *v; };
extern Pair0907e1a0 gEmpty0907e1a0 __asm__("d_09a5ccf0");
struct Inner0907e1a0 { char pad[16]; int m_16; char pad2[20]; Pair0907e1a0 *m_40; };
struct C0907e1a0 {
    Inner0907e1a0 *m_p;
    Pair0907e1a0 *addAttr(int gran, void *k, void *v) __asm__("FUN_0907e1a0");
};

Pair0907e1a0 *C0907e1a0::addAttr(int gran, void *k, void *v)
{
    if (!k)
        return &gEmpty0907e1a0;
    if (!m_p) {
        xmlFree(k);
        if (v)
            xmlFree(v);
        return &gEmpty0907e1a0;
    }
    int idx = m_p->m_16;
    m_p->m_40 = (Pair0907e1a0 *)xmlReallocGran(m_p->m_40, idx + 1, gran, 8);
    Pair0907e1a0 *p = &m_p->m_40[idx];
    p->k = k;
    p->v = v;
    m_p->m_16++;
    return p;
}

struct S0907f3e {
    int a;
    S0907f3e(const S0907f3e &o);
    ~S0907f3e();
};
extern const S0907f3e gEmpty0907f3e __asm__("d_09d7e3e8");
struct C0907f3e {
    void *m_p;
    S0907f3e getChild(const char *name, int *pos);
    S0907f3e getNth(const char *name, int i);
};

S0907f3e C0907f3e::getNth(const char *name, int i)
{
    if (!m_p)
        return gEmpty0907f3e;
    int pos = 0;
    while (i-- > 0)
        getChild(name, &pos);
    return getChild(name, &pos);
}

extern const CHBTraceInfo ti090749f4 __asm__("d_09d7e298");
extern const char m090749f4_1[] __asm__("d_0998cc78");
extern const char m090749f4_2[] __asm__("d_0998cc98");
struct C090749f4 {
    int m_0;
    unsigned short m_4;
    unsigned short m_6;
    unsigned short m_8;
    unsigned short m_10;
    unsigned char m_12;
    void f() __asm__("FUN_090749f4");
};

void C090749f4::f()
{
    CHBTrace trace(&ti090749f4);
    if (!m_12) {
        if (trace.isEnabled(64))
            trace.debug(m090749f4_1, m_0 + 17);
    } else {
        trace.info(m090749f4_2, m_4, m_6, m_8, m_10);
    }
}

int f0907d7d0(const void *buf, int len) __asm__("FUN_0907d7d0");
int f0907d7d0(const void *buf, int len)
{
    if (len < 4)
        return 0;
    if (len & 1)
        return 0;
    int t = (unsigned)len >> 2;
    int w = t > 256 ? 256 : t;
    unsigned short bom = *(const unsigned short *)buf;
    if (bom == 0xfffe)
        return 1;
    if (bom == 0xfeff)
        return 1;
    const int *p = (const int *)buf;
    int cnt = 0;
    for (int i = 0; i < w; i++)
        if (p[i] <= 255)
            cnt++;
    if (cnt > (int)((unsigned)w >> 1))
        return 1;
    for (int i = 0; i < w; i++)
        if (p[i] == 0)
            return 1;
    return 0;
}

extern const char s6a58_dflt[] __asm__("d_0998cf5c");
extern const char s6a58_0[] __asm__("d_0998cf64");
extern const char s6a58_1[] __asm__("d_0998cf6c");
extern const char s6a58_2[] __asm__("d_0998cf74");
extern const char s6a58_3[] __asm__("d_0998cf7c");
extern const char s6a58_4[] __asm__("d_0998cf84");
extern const char s6a58_5[] __asm__("d_0998cf8c");
extern const char s6a58_6[] __asm__("d_0998cf94");
extern const char s6a58_7[] __asm__("d_0998cf9c");
extern const char s6a58_8[] __asm__("d_0998cfa4");
extern const char s6a58_9[] __asm__("d_0998cfac");
extern const char s6a58_10[] __asm__("d_0998cfb4");
extern const char s6a58_11[] __asm__("d_0998cfbc");
extern const char s6a58_12[] __asm__("d_0998cfc4");
extern const char s6a58_13[] __asm__("d_0998cfcc");
extern const char s6a58_14[] __asm__("d_0998cfd4");
extern const char s6a58_15[] __asm__("d_0998cfe0");
extern const char s6a58_16[] __asm__("d_0998cfe8");
extern const char s6a58_17[] __asm__("d_0998cff0");
extern const char s6a58_18[] __asm__("d_0998cff8");
extern const char s6a58_19[] __asm__("d_0998d004");
extern const char s6a58_20[] __asm__("d_0998d00c");
extern const char s6a58_21[] __asm__("d_0998d018");
extern const char s6a58_22[] __asm__("d_0998d020");
extern const char s6a58_23[] __asm__("d_0998d028");
extern const char s6a58_24[] __asm__("d_0998d030");
extern const char s6a58_25[] __asm__("d_0998d038");
extern const char s6a58_26[] __asm__("d_0998d040");
extern const char s6a58_27[] __asm__("d_0998d04c");
extern const char s6a58_28[] __asm__("d_0998d054");
extern const char s6a58_29[] __asm__("d_0998d05c");
extern const char s6a58_30[] __asm__("d_0998d068");
extern const char s6a58_31[] __asm__("d_0998d070");

struct List09076a58 {
    int m_cnt;
    inline int count() const { return m_cnt; }
    char *at(int i) __asm__("FUN_0832be04");
};
struct C09076a58 {
    char pad[20];
    List09076a58 m_list;
    const char *f(int idx) __asm__("FUN_09076a58");
};

const char *C09076a58::f(int idx)
{
    if (idx >= 0 && idx < m_list.count()) {
        switch (*m_list.at(idx)) {
        case 0: return s6a58_0;
        case 1: return s6a58_1;
        case 2: return s6a58_2;
        case 3: return s6a58_3;
        case 4: return s6a58_4;
        case 5: return s6a58_5;
        case 6: return s6a58_6;
        case 7: return s6a58_7;
        case 8: return s6a58_8;
        case 9: return s6a58_9;
        case 10: return s6a58_10;
        case 11: return s6a58_11;
        case 12: return s6a58_12;
        case 13: return s6a58_13;
        case 14: return s6a58_14;
        case 15: return s6a58_15;
        case 16: return s6a58_16;
        case 17: return s6a58_17;
        case 18: return s6a58_18;
        case 19: return s6a58_19;
        case 20: return s6a58_20;
        case 21: return s6a58_21;
        case 22: return s6a58_22;
        case 23: return s6a58_23;
        case 24: return s6a58_24;
        case 25: return s6a58_25;
        case 26: return s6a58_26;
        case 27: return s6a58_27;
        case 28: return s6a58_28;
        case 29: return s6a58_29;
        case 30: return s6a58_30;
        case 31: return s6a58_31;
        default: return s6a58_dflt;
        }
    }
    return s6a58_0;
}
