/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Strm;
struct E08d25320 { int m[12]; };
struct L08d25320 { int m_count; int m_capacity; E08d25320 *m_data; E08d25320 m_default; };
Strm *rint08d25320(Strm *s, int &v) __asm__("FUN_08062310");
void rel08d25320(Strm *s, E08d25320 &e) __asm__("FUN_08d31a30");
void rsz08d25320(L08d25320 *l, int n) __asm__("FUN_08125760");
Strm *f08d25320(L08d25320 *l, Strm *s) __asm__("FUN_08d25320");
Strm *f08d25320(L08d25320 *l, Strm *s)
{
    int n = 0;
    rel08d25320(rint08d25320(s, n), l->m_default);
    rsz08d25320(l, n);
    for (int i = 0; i < n; i++)
        rel08d25320(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08d2d68c { int m[5]; };
struct L08d2d68c { int m_count; int m_capacity; E08d2d68c *m_data; E08d2d68c m_default; };
Strm *rint08d2d68c(Strm *s, int &v) __asm__("FUN_08062310");
void rel08d2d68c(Strm *s, E08d2d68c &e) __asm__("FUN_08d3131c");
void rsz08d2d68c(L08d2d68c *l, int n) __asm__("FUN_08d2d5f0");
Strm *f08d2d68c(L08d2d68c *l, Strm *s) __asm__("FUN_08d2d68c");
Strm *f08d2d68c(L08d2d68c *l, Strm *s)
{
    int n = 0;
    rel08d2d68c(rint08d2d68c(s, n), l->m_default);
    rsz08d2d68c(l, n);
    for (int i = 0; i < n; i++)
        rel08d2d68c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08d2da8c { int m[6]; };
struct L08d2da8c { int m_count; int m_capacity; E08d2da8c *m_data; E08d2da8c m_default; };
Strm *rint08d2da8c(Strm *s, int &v) __asm__("FUN_08062310");
void rel08d2da8c(Strm *s, E08d2da8c &e) __asm__("FUN_08d30f1c");
void rsz08d2da8c(L08d2da8c *l, int n) __asm__("FUN_08d2d9cc");
Strm *f08d2da8c(L08d2da8c *l, Strm *s) __asm__("FUN_08d2da8c");
Strm *f08d2da8c(L08d2da8c *l, Strm *s)
{
    int n = 0;
    rel08d2da8c(rint08d2da8c(s, n), l->m_default);
    rsz08d2da8c(l, n);
    for (int i = 0; i < n; i++)
        rel08d2da8c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08d2dbcc { int m[5]; };
struct L08d2dbcc { int m_count; int m_capacity; E08d2dbcc *m_data; E08d2dbcc m_default; };
Strm *rint08d2dbcc(Strm *s, int &v) __asm__("FUN_08062310");
void rel08d2dbcc(Strm *s, E08d2dbcc &e) __asm__("FUN_081b06c8");
void rsz08d2dbcc(L08d2dbcc *l, int n) __asm__("FUN_08d2db00");
Strm *f08d2dbcc(L08d2dbcc *l, Strm *s) __asm__("FUN_08d2dbcc");
Strm *f08d2dbcc(L08d2dbcc *l, Strm *s)
{
    int n = 0;
    rel08d2dbcc(rint08d2dbcc(s, n), l->m_default);
    rsz08d2dbcc(l, n);
    for (int i = 0; i < n; i++)
        rel08d2dbcc(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08d2e918 { int m[2]; };
struct L08d2e918 { int m_count; int m_capacity; E08d2e918 *m_data; E08d2e918 m_default; };
Strm *rint08d2e918(Strm *s, int &v) __asm__("FUN_08062310");
void rel08d2e918(Strm *s, E08d2e918 &e) __asm__("FUN_08d2e2ac");
void rsz08d2e918(L08d2e918 *l, int n) __asm__("FUN_08d2e8a4");
Strm *f08d2e918(L08d2e918 *l, Strm *s) __asm__("FUN_08d2e918");
Strm *f08d2e918(L08d2e918 *l, Strm *s)
{
    int n = 0;
    rel08d2e918(rint08d2e918(s, n), l->m_default);
    rsz08d2e918(l, n);
    for (int i = 0; i < n; i++)
        rel08d2e918(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08d2e98c { int m[28]; };
struct L08d2e98c { int m_count; int m_capacity; E08d2e98c *m_data; E08d2e98c m_default; };
Strm *rint08d2e98c(Strm *s, int &v) __asm__("FUN_08062310");
void rel08d2e98c(Strm *s, E08d2e98c &e) __asm__("FUN_08d30974");
void rsz08d2e98c(L08d2e98c *l, int n) __asm__("FUN_081140b8");
Strm *f08d2e98c(L08d2e98c *l, Strm *s) __asm__("FUN_08d2e98c");
Strm *f08d2e98c(L08d2e98c *l, Strm *s)
{
    int n = 0;
    rel08d2e98c(rint08d2e98c(s, n), l->m_default);
    rsz08d2e98c(l, n);
    for (int i = 0; i < n; i++)
        rel08d2e98c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08d308dc { int m[8]; };
struct L08d308dc { int m_count; int m_capacity; E08d308dc *m_data; E08d308dc m_default; };
Strm *rint08d308dc(Strm *s, int &v) __asm__("FUN_08062310");
void rel08d308dc(Strm *s, E08d308dc &e) __asm__("FUN_08d30320");
void rsz08d308dc(L08d308dc *l, int n) __asm__("FUN_0816502c");
Strm *f08d308dc(L08d308dc *l, Strm *s) __asm__("FUN_08d308dc");
Strm *f08d308dc(L08d308dc *l, Strm *s)
{
    int n = 0;
    rel08d308dc(rint08d308dc(s, n), l->m_default);
    rsz08d308dc(l, n);
    for (int i = 0; i < n; i++)
        rel08d308dc(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08d68438 { int m[2]; };
struct L08d68438 { int m_count; int m_capacity; E08d68438 *m_data; E08d68438 m_default; };
Strm *rint08d68438(Strm *s, int &v) __asm__("FUN_08062310");
void rel08d68438(Strm *s, E08d68438 &e) __asm__("FUN_0816ac98");
void rsz08d68438(L08d68438 *l, int n) __asm__("FUN_08d6836c");
Strm *f08d68438(L08d68438 *l, Strm *s) __asm__("FUN_08d68438");
Strm *f08d68438(L08d68438 *l, Strm *s)
{
    int n = 0;
    rel08d68438(rint08d68438(s, n), l->m_default);
    rsz08d68438(l, n);
    for (int i = 0; i < n; i++)
        rel08d68438(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08f6dc40 { int m[3]; };
struct L08f6dc40 { int m_count; int m_capacity; E08f6dc40 *m_data; E08f6dc40 m_default; };
Strm *rint08f6dc40(Strm *s, int &v) __asm__("FUN_08062310");
void rel08f6dc40(Strm *s, E08f6dc40 &e) __asm__("FUN_08f6d590");
void rsz08f6dc40(L08f6dc40 *l, int n) __asm__("FUN_08f6dacc");
Strm *f08f6dc40(L08f6dc40 *l, Strm *s) __asm__("FUN_08f6dc40");
Strm *f08f6dc40(L08f6dc40 *l, Strm *s)
{
    int n = 0;
    rel08f6dc40(rint08f6dc40(s, n), l->m_default);
    rsz08f6dc40(l, n);
    for (int i = 0; i < n; i++)
        rel08f6dc40(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08f6e378 { int m[20]; };
struct L08f6e378 { int m_count; int m_capacity; E08f6e378 *m_data; E08f6e378 m_default; };
Strm *rint08f6e378(Strm *s, int &v) __asm__("FUN_08062310");
void rel08f6e378(Strm *s, E08f6e378 &e) __asm__("FUN_08f6dd60");
void rsz08f6e378(L08f6e378 *l, int n) __asm__("FUN_08f6e2a8");
Strm *f08f6e378(L08f6e378 *l, Strm *s) __asm__("FUN_08f6e378");
Strm *f08f6e378(L08f6e378 *l, Strm *s)
{
    int n = 0;
    rel08f6e378(rint08f6e378(s, n), l->m_default);
    rsz08f6e378(l, n);
    for (int i = 0; i < n; i++)
        rel08f6e378(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08f76318 { int m[5]; };
struct L08f76318 { int m_count; int m_capacity; E08f76318 *m_data; E08f76318 m_default; };
Strm *rint08f76318(Strm *s, int &v) __asm__("FUN_08062310");
void rel08f76318(Strm *s, E08f76318 &e) __asm__("FUN_08f7611c");
void rsz08f76318(L08f76318 *l, int n) __asm__("FUN_08f76258");
Strm *f08f76318(L08f76318 *l, Strm *s) __asm__("FUN_08f76318");
Strm *f08f76318(L08f76318 *l, Strm *s)
{
    int n = 0;
    rel08f76318(rint08f76318(s, n), l->m_default);
    rsz08f76318(l, n);
    for (int i = 0; i < n; i++)
        rel08f76318(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08f7e4f4 { int m[7]; };
struct L08f7e4f4 { int m_count; int m_capacity; E08f7e4f4 *m_data; E08f7e4f4 m_default; };
Strm *rint08f7e4f4(Strm *s, int &v) __asm__("FUN_08062310");
void rel08f7e4f4(Strm *s, E08f7e4f4 &e) __asm__("FUN_08f7e134");
void rsz08f7e4f4(L08f7e4f4 *l, int n) __asm__("FUN_08410544");
Strm *f08f7e4f4(L08f7e4f4 *l, Strm *s) __asm__("FUN_08f7e4f4");
Strm *f08f7e4f4(L08f7e4f4 *l, Strm *s)
{
    int n = 0;
    rel08f7e4f4(rint08f7e4f4(s, n), l->m_default);
    rsz08f7e4f4(l, n);
    for (int i = 0; i < n; i++)
        rel08f7e4f4(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08fb4700 { int m[7]; };
struct L08fb4700 { int m_count; int m_capacity; E08fb4700 *m_data; E08fb4700 m_default; };
Strm *rint08fb4700(Strm *s, int &v) __asm__("FUN_08062310");
void rel08fb4700(Strm *s, E08fb4700 &e) __asm__("FUN_08f6ecec");
void rsz08fb4700(L08fb4700 *l, int n) __asm__("FUN_08f84034");
Strm *f08fb4700(L08fb4700 *l, Strm *s) __asm__("FUN_08fb4700");
Strm *f08fb4700(L08fb4700 *l, Strm *s)
{
    int n = 0;
    rel08fb4700(rint08fb4700(s, n), l->m_default);
    rsz08fb4700(l, n);
    for (int i = 0; i < n; i++)
        rel08fb4700(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08fba98c { int m[3]; };
struct L08fba98c { int m_count; int m_capacity; E08fba98c *m_data; E08fba98c m_default; };
Strm *rint08fba98c(Strm *s, int &v) __asm__("FUN_08062310");
void rel08fba98c(Strm *s, E08fba98c &e) __asm__("FUN_08fb93c4");
void rsz08fba98c(L08fba98c *l, int n) __asm__("FUN_08fba8bc");
Strm *f08fba98c(L08fba98c *l, Strm *s) __asm__("FUN_08fba98c");
Strm *f08fba98c(L08fba98c *l, Strm *s)
{
    int n = 0;
    rel08fba98c(rint08fba98c(s, n), l->m_default);
    rsz08fba98c(l, n);
    for (int i = 0; i < n; i++)
        rel08fba98c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E091d21c4 { int m[2]; };
struct L091d21c4 { int m_count; int m_capacity; E091d21c4 *m_data; E091d21c4 m_default; };
Strm *rint091d21c4(Strm *s, int &v) __asm__("FUN_08062310");
void rel091d21c4(Strm *s, E091d21c4 &e) __asm__("FUN_0907a3ac");
void rsz091d21c4(L091d21c4 *l, int n) __asm__("FUN_091d2150");
Strm *f091d21c4(L091d21c4 *l, Strm *s) __asm__("FUN_091d21c4");
Strm *f091d21c4(L091d21c4 *l, Strm *s)
{
    int n = 0;
    rel091d21c4(rint091d21c4(s, n), l->m_default);
    rsz091d21c4(l, n);
    for (int i = 0; i < n; i++)
        rel091d21c4(s, l->m_data[i]);
    l->m_count = n;
    return s;
}
