/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct W0806db68 {
    int eq(const W0806db68 &w) const __asm__("FUN_08073cb0");
    char m_[8];
};
struct L0806db68 {
    int m_count;
    int m_capacity;
    W0806db68 *m_data;
    int lastIndexOf(const W0806db68 &w) const __asm__("FUN_0806db68");
};

int L0806db68::lastIndexOf(const W0806db68 &w) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            if (--i == -1)
                break;
        } while (!w.eq(m_data[i]));
    }
    return i;
}

struct W08996c78 {
    int eq(const W08996c78 &w) const __asm__("FUN_0907b970");
    char m_[32];
};
struct L08996c78 {
    int m_count;
    int m_capacity;
    W08996c78 *m_data;
    int lastIndexOf(const W08996c78 &w) const __asm__("FUN_08996c78");
};

int L08996c78::lastIndexOf(const W08996c78 &w) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            if (--i == -1)
                break;
        } while (!w.eq(m_data[i]));
    }
    return i;
}

struct W089d24cc {
    int eq(const W089d24cc &w) const __asm__("FUN_089cc258");
    char m_[8];
};
struct L089d24cc {
    int m_count;
    int m_capacity;
    W089d24cc *m_data;
    int lastIndexOf(const W089d24cc &w) const __asm__("FUN_089d24cc");
};

int L089d24cc::lastIndexOf(const W089d24cc &w) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            if (--i == -1)
                break;
        } while (!w.eq(m_data[i]));
    }
    return i;
}

struct W08dc0d9c {
    int eq(const W08dc0d9c &w) const __asm__("FUN_08dc0d84");
    char m_[32];
};
struct L08dc0d9c {
    int m_count;
    int m_capacity;
    W08dc0d9c *m_data;
    int lastIndexOf(const W08dc0d9c &w) const __asm__("FUN_08dc0d9c");
};

int L08dc0d9c::lastIndexOf(const W08dc0d9c &w) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            if (--i == -1)
                break;
        } while (!w.eq(m_data[i]));
    }
    return i;
}

struct W08dc3800 {
    int eq(const W08dc3800 &w) const __asm__("FUN_08dc37e8");
    char m_[32];
};
struct L08dc3800 {
    int m_count;
    int m_capacity;
    W08dc3800 *m_data;
    int lastIndexOf(const W08dc3800 &w) const __asm__("FUN_08dc3800");
};

int L08dc3800::lastIndexOf(const W08dc3800 &w) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            if (--i == -1)
                break;
        } while (!w.eq(m_data[i]));
    }
    return i;
}

struct W08dc72e8 {
    int eq(const W08dc72e8 &w) const __asm__("FUN_08dc72d0");
    char m_[32];
};
struct L08dc72e8 {
    int m_count;
    int m_capacity;
    W08dc72e8 *m_data;
    int lastIndexOf(const W08dc72e8 &w) const __asm__("FUN_08dc72e8");
};

int L08dc72e8::lastIndexOf(const W08dc72e8 &w) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            if (--i == -1)
                break;
        } while (!w.eq(m_data[i]));
    }
    return i;
}

struct W08dc7870 {
    int eq(const W08dc7870 &w) const __asm__("FUN_08dc7858");
    char m_[32];
};
struct L08dc7870 {
    int m_count;
    int m_capacity;
    W08dc7870 *m_data;
    int lastIndexOf(const W08dc7870 &w) const __asm__("FUN_08dc7870");
};

int L08dc7870::lastIndexOf(const W08dc7870 &w) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            if (--i == -1)
                break;
        } while (!w.eq(m_data[i]));
    }
    return i;
}
