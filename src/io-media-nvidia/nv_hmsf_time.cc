/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c __divdi3_i4=0x08045630 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    struct Zero {
    };
    NvHmsf();
    NvHmsf(Zero) { Set(0, 0, 0, 0); }
    NvHmsf(unsigned char h, unsigned char m, unsigned char s, unsigned char f);
    NvHmsf(long long t);
    NvHmsf(const NvHmsf &o);
    NvHmsf &operator=(const NvHmsf &o) { memcpy(this, &o, 4); return *this; }
    NvHmsf &Set(unsigned char h, unsigned char m, unsigned char s, unsigned char f);
    NvHmsf &Set(long long t);
    bool operator==(const NvHmsf &o) const;
    bool operator!=(const NvHmsf &o) const;
    bool operator>(const NvHmsf &o) const;
    bool operator>=(const NvHmsf &o) const;
    bool operator<(const NvHmsf &o) const;
    bool operator<=(const NvHmsf &o) const;
    NvHmsf operator+(const NvHmsf &o) const;
    NvHmsf &operator+=(const NvHmsf &o);
    NvHmsf operator-(const NvHmsf &o) const;
    NvHmsf &operator-=(const NvHmsf &o);
    unsigned Seconds() const;
};

NvHmsf::NvHmsf()
{
    Set(0, 0, 0, 0);
}

NvHmsf::NvHmsf(unsigned char h, unsigned char m, unsigned char s, unsigned char f)
{
    Set(h, m, s, f);
}

NvHmsf::NvHmsf(long long t)
{
    Set(t);
}

NvHmsf::NvHmsf(const NvHmsf &o)
{
    memcpy(this, &o, 4);
}

NvHmsf &NvHmsf::Set(unsigned char h, unsigned char m, unsigned char s, unsigned char f)
{
    this->h = h;
    this->m = m;
    this->s = s;
    this->f = f;
    return *this;
}

NvHmsf &NvHmsf::Set(long long t)
{
    h = t / 324000000;
    m = t / 5400000 % 60;
    s = t / 90000 % 60;
    f = t / 600 % 150;
    return *this;
}

static inline bool hmsf_eq(const NvHmsf &a, const NvHmsf &o)
{
    bool r = false;
    if (a.h == o.h && a.m == o.m && a.s == o.s && a.f == o.f)
        r = true;
    return r;
}

bool NvHmsf::operator==(const NvHmsf &o) const
{
    return hmsf_eq(*this, o);
}

bool NvHmsf::operator!=(const NvHmsf &o) const
{
    return !hmsf_eq(*this, o);
}

bool NvHmsf::operator>(const NvHmsf &o) const
{
    if (h != o.h)
        return h > o.h;
    if (m != o.m)
        return m > o.m;
    if (s != o.s)
        return s > o.s;
    return f > o.f;
}

bool NvHmsf::operator>=(const NvHmsf &o) const
{
    if (h != o.h)
        return h >= o.h;
    if (m != o.m)
        return m >= o.m;
    if (s != o.s)
        return s >= o.s;
    return f >= o.f;
}

bool NvHmsf::operator<(const NvHmsf &o) const
{
    if (h != o.h)
        return h < o.h;
    if (m != o.m)
        return m < o.m;
    if (s != o.s)
        return s < o.s;
    return f < o.f;
}

bool NvHmsf::operator<=(const NvHmsf &o) const
{
    if (h != o.h)
        return h <= o.h;
    if (m != o.m)
        return m <= o.m;
    if (s != o.s)
        return s <= o.s;
    return f <= o.f;
}

NvHmsf NvHmsf::operator+(const NvHmsf &o) const
{
    NvHmsf r = Zero();
    int c = 0;
    unsigned t = f + o.f;
    if (t > 149) {
        c = 1;
        r.f = t - 150;
    } else
        r.f = t;
    r.s = s + o.s + c;
    if (r.s > 59) {
        r.s -= 60;
        c = 1;
    } else
        c = 0;
    r.m = m + o.m + c;
    if (r.m > 59) {
        r.m -= 60;
        c = 1;
    } else
        c = 0;
    r.h = h + o.h + c;
    return r;
}

NvHmsf &NvHmsf::operator+=(const NvHmsf &o)
{
    *this = *this + o;
    return *this;
}

NvHmsf NvHmsf::operator-(const NvHmsf &o) const
{
    NvHmsf r = Zero();
    int c = 0;
    if (f < o.f) {
        r.f = f + 150 - o.f;
        c = 1;
    } else
        r.f = f - o.f;
    if (s < o.s + c) {
        r.s = s - (o.s + c) + 60;
        c = 1;
    } else {
        r.s = s - (o.s + c);
        c = 0;
    }
    if (m < o.m + c) {
        r.m = m - (o.m + c) + 60;
        c = 1;
    } else {
        r.m = m - (o.m + c);
        c = 0;
    }
    r.h = h - (o.h + c);
    return r;
}

NvHmsf &NvHmsf::operator-=(const NvHmsf &o)
{
    *this = *this - o;
    return *this;
}

unsigned NvHmsf::Seconds() const
{
    return m * 60 + h * 3600 + s;
}

struct NvTrackInfo {
    int x0;
    short x4;
    short x6;
    int x8;
    int x12;
    int x16;
    int x20;
    int x24;
    int x28;
    short x32;
    int x36;
    int x40;
    int x44;
    int x48;
    int x52;
    int x56;
    int x60;
    int x64;
    int x68;
    int x72;
    int x76;
    short x80;
    int x84;
    short x88;
    int x92;
    unsigned char x96;
    int x100;
    int x104;
    int x108;
    int x112;
    int x116;
    int x120;
    int x124;
    int x128;
    NvTrackInfo();
};

NvTrackInfo::NvTrackInfo()
{
    x0 = 0;
    x4 = -1;
    x6 = -1;
    x8 = 0;
    x12 = 0;
    x16 = 0;
    x20 = 0;
    x24 = 0;
    x28 = 0;
    x32 = -1;
    x36 = 15;
    x40 = 1;
    x44 = 1;
    x48 = 1;
    x52 = 0;
    x56 = 0;
    x60 = 0;
    x64 = 0;
    x68 = 0;
    x72 = 0;
    x76 = 0;
    x80 = -1;
    x84 = 0;
    x88 = -1;
    x92 = 0;
    x96 = 1;
    x100 = 1;
    x108 = 0;
    x112 = 0;
    x116 = 0;
    x120 = 0;
    x124 = 0;
    x128 = 0;
}

void nv_track_info_copy(NvTrackInfo *d, const NvTrackInfo *s) __asm__("FUN_08113580");
void nv_track_info_copy(NvTrackInfo *d, const NvTrackInfo *s)
{
    *d = *s;
}

__asm__(".global FUN_08112d80\n.set FUN_08112d80, _ZN6NvHmsfC2Ev\n"
        ".global FUN_08112da0\n.set FUN_08112da0, _ZN6NvHmsfC1Ev\n"
        ".global thunk_FUN_08112ea0\n.set thunk_FUN_08112ea0, _ZN6NvHmsfC1Ex\n"
        ".global FUN_08112e60\n.set FUN_08112e60, _ZN6NvHmsfC1ERKS_\n"
        ".global FUN_08112e80\n.set FUN_08112e80, _ZN6NvHmsf3SetEhhhh\n"
        ".global FUN_08112ea0\n.set FUN_08112ea0, _ZN6NvHmsf3SetEx\n"
        ".global FUN_08113000\n.set FUN_08113000, _ZNK6NvHmsfneERKS_\n"
        ".global FUN_08113060\n.set FUN_08113060, _ZNK6NvHmsfgtERKS_\n"
        ".global FUN_08113180\n.set FUN_08113180, _ZNK6NvHmsfleERKS_\n"
        ".global FUN_081131e0\n.set FUN_081131e0, _ZNK6NvHmsfplERKS_\n"
        ".global FUN_081132a0\n.set FUN_081132a0, _ZN6NvHmsfpLERKS_\n"
        ".global FUN_081132e0\n.set FUN_081132e0, _ZNK6NvHmsfmiERKS_\n"
        ".global FUN_08113400\n.set FUN_08113400, _ZN6NvHmsfmIERKS_\n"
        ".global FUN_08113440\n.set FUN_08113440, _ZNK6NvHmsf7SecondsEv\n"
        ".global FUN_08113500\n.set FUN_08113500, _ZN11NvTrackInfoC1Ev\n"
        ".global FUN_08113584\n.set FUN_08113584, FUN_08113580 + 4");
