/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:                                          _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Strm;
struct E080633fc { int m[3]; };
struct L080633fc { int m_count; int m_capacity; E080633fc *m_data; E080633fc m_default; };
Strm *rint080633fc(Strm *s, int &v) __asm__("FUN_08062310");
void rel080633fc(Strm *s, E080633fc &e) __asm__("FUN_080623d4");
void rsz080633fc(L080633fc *l, int n) __asm__("FUN_0806332c");
Strm *f080633fc(L080633fc *l, Strm *s) __asm__("FUN_080633fc");
Strm *f080633fc(L080633fc *l, Strm *s)
{
    int n = 0;
    rel080633fc(rint080633fc(s, n), l->m_default);
    rsz080633fc(l, n);
    for (int i = 0; i < n; i++)
        rel080633fc(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E080ecf8c { int m[14]; };
struct L080ecf8c { int m_count; int m_capacity; E080ecf8c *m_data; E080ecf8c m_default; };
Strm *rint080ecf8c(Strm *s, int &v) __asm__("FUN_08062310");
void rel080ecf8c(Strm *s, E080ecf8c &e) __asm__("FUN_080f43d4");
void rsz080ecf8c(L080ecf8c *l, int n) __asm__("FUN_080ecec0");
Strm *f080ecf8c(L080ecf8c *l, Strm *s) __asm__("FUN_080ecf8c");
Strm *f080ecf8c(L080ecf8c *l, Strm *s)
{
    int n = 0;
    rel080ecf8c(rint080ecf8c(s, n), l->m_default);
    rsz080ecf8c(l, n);
    for (int i = 0; i < n; i++)
        rel080ecf8c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E080ee87c { int m[2]; };
struct L080ee87c { int m_count; int m_capacity; E080ee87c *m_data; E080ee87c m_default; };
Strm *rint080ee87c(Strm *s, int &v) __asm__("FUN_08062310");
void rel080ee87c(Strm *s, E080ee87c &e) __asm__("FUN_080f66f4");
void rsz080ee87c(L080ee87c *l, int n) __asm__("FUN_080e50d4");
Strm *f080ee87c(L080ee87c *l, Strm *s) __asm__("FUN_080ee87c");
Strm *f080ee87c(L080ee87c *l, Strm *s)
{
    int n = 0;
    rel080ee87c(rint080ee87c(s, n), l->m_default);
    rsz080ee87c(l, n);
    for (int i = 0; i < n; i++)
        rel080ee87c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E080ee9c0 { int m[6]; };
struct L080ee9c0 { int m_count; int m_capacity; E080ee9c0 *m_data; E080ee9c0 m_default; };
Strm *rint080ee9c0(Strm *s, int &v) __asm__("FUN_08062310");
void rel080ee9c0(Strm *s, E080ee9c0 &e) __asm__("FUN_080f6580");
void rsz080ee9c0(L080ee9c0 *l, int n) __asm__("FUN_080ee8f0");
Strm *f080ee9c0(L080ee9c0 *l, Strm *s) __asm__("FUN_080ee9c0");
Strm *f080ee9c0(L080ee9c0 *l, Strm *s)
{
    int n = 0;
    rel080ee9c0(rint080ee9c0(s, n), l->m_default);
    rsz080ee9c0(l, n);
    for (int i = 0; i < n; i++)
        rel080ee9c0(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E080f0cd0 { int m[5]; };
struct L080f0cd0 { int m_count; int m_capacity; E080f0cd0 *m_data; E080f0cd0 m_default; };
Strm *rint080f0cd0(Strm *s, int &v) __asm__("FUN_08062310");
void rel080f0cd0(Strm *s, E080f0cd0 &e) __asm__("FUN_080f8050");
void rsz080f0cd0(L080f0cd0 *l, int n) __asm__("FUN_080e0bfc");
Strm *f080f0cd0(L080f0cd0 *l, Strm *s) __asm__("FUN_080f0cd0");
Strm *f080f0cd0(L080f0cd0 *l, Strm *s)
{
    int n = 0;
    rel080f0cd0(rint080f0cd0(s, n), l->m_default);
    rsz080f0cd0(l, n);
    for (int i = 0; i < n; i++)
        rel080f0cd0(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E080f5bbc { int m[2]; };
struct L080f5bbc { int m_count; int m_capacity; E080f5bbc *m_data; E080f5bbc m_default; };
Strm *rint080f5bbc(Strm *s, int &v) __asm__("FUN_08062310");
void rel080f5bbc(Strm *s, E080f5bbc &e) __asm__("FUN_080f7c8c");
void rsz080f5bbc(L080f5bbc *l, int n) __asm__("FUN_080f5aec");
Strm *f080f5bbc(L080f5bbc *l, Strm *s) __asm__("FUN_080f5bbc");
Strm *f080f5bbc(L080f5bbc *l, Strm *s)
{
    int n = 0;
    rel080f5bbc(rint080f5bbc(s, n), l->m_default);
    rsz080f5bbc(l, n);
    for (int i = 0; i < n; i++)
        rel080f5bbc(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E080f5d00 { int m[2]; };
struct L080f5d00 { int m_count; int m_capacity; E080f5d00 *m_data; E080f5d00 m_default; };
Strm *rint080f5d00(Strm *s, int &v) __asm__("FUN_08062310");
void rel080f5d00(Strm *s, E080f5d00 &e) __asm__("FUN_080f7d2c");
void rsz080f5d00(L080f5d00 *l, int n) __asm__("FUN_080f5c30");
Strm *f080f5d00(L080f5d00 *l, Strm *s) __asm__("FUN_080f5d00");
Strm *f080f5d00(L080f5d00 *l, Strm *s)
{
    int n = 0;
    rel080f5d00(rint080f5d00(s, n), l->m_default);
    rsz080f5d00(l, n);
    for (int i = 0; i < n; i++)
        rel080f5d00(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E080f5f28 { int m[3]; };
struct L080f5f28 { int m_count; int m_capacity; E080f5f28 *m_data; E080f5f28 m_default; };
Strm *rint080f5f28(Strm *s, int &v) __asm__("FUN_08062310");
void rel080f5f28(Strm *s, E080f5f28 &e) __asm__("FUN_080f7e50");
void rsz080f5f28(L080f5f28 *l, int n) __asm__("FUN_080f5e88");
Strm *f080f5f28(L080f5f28 *l, Strm *s) __asm__("FUN_080f5f28");
Strm *f080f5f28(L080f5f28 *l, Strm *s)
{
    int n = 0;
    rel080f5f28(rint080f5f28(s, n), l->m_default);
    rsz080f5f28(l, n);
    for (int i = 0; i < n; i++)
        rel080f5f28(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E080f89ac { int m[5]; };
struct L080f89ac { int m_count; int m_capacity; E080f89ac *m_data; E080f89ac m_default; };
Strm *rint080f89ac(Strm *s, int &v) __asm__("FUN_08062310");
void rel080f89ac(Strm *s, E080f89ac &e) __asm__("FUN_080f8828");
void rsz080f89ac(L080f89ac *l, int n) __asm__("FUN_080f88dc");
Strm *f080f89ac(L080f89ac *l, Strm *s) __asm__("FUN_080f89ac");
Strm *f080f89ac(L080f89ac *l, Strm *s)
{
    int n = 0;
    rel080f89ac(rint080f89ac(s, n), l->m_default);
    rsz080f89ac(l, n);
    for (int i = 0; i < n; i++)
        rel080f89ac(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0810a768 { int m[13]; };
struct L0810a768 { int m_count; int m_capacity; E0810a768 *m_data; E0810a768 m_default; };
Strm *rint0810a768(Strm *s, int &v) __asm__("FUN_08062310");
void rel0810a768(Strm *s, E0810a768 &e) __asm__("FUN_08108f5c");
void rsz0810a768(L0810a768 *l, int n) __asm__("FUN_0810a6c8");
Strm *f0810a768(L0810a768 *l, Strm *s) __asm__("FUN_0810a768");
Strm *f0810a768(L0810a768 *l, Strm *s)
{
    int n = 0;
    rel0810a768(rint0810a768(s, n), l->m_default);
    rsz0810a768(l, n);
    for (int i = 0; i < n; i++)
        rel0810a768(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0810a8ac { int m[17]; };
struct L0810a8ac { int m_count; int m_capacity; E0810a8ac *m_data; E0810a8ac m_default; };
Strm *rint0810a8ac(Strm *s, int &v) __asm__("FUN_08062310");
void rel0810a8ac(Strm *s, E0810a8ac &e) __asm__("FUN_0833cfd8");
void rsz0810a8ac(L0810a8ac *l, int n) __asm__("FUN_0810a7dc");
Strm *f0810a8ac(L0810a8ac *l, Strm *s) __asm__("FUN_0810a8ac");
Strm *f0810a8ac(L0810a8ac *l, Strm *s)
{
    int n = 0;
    rel0810a8ac(rint0810a8ac(s, n), l->m_default);
    rsz0810a8ac(l, n);
    for (int i = 0; i < n; i++)
        rel0810a8ac(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0810a9f0 { int m[3]; };
struct L0810a9f0 { int m_count; int m_capacity; E0810a9f0 *m_data; E0810a9f0 m_default; };
Strm *rint0810a9f0(Strm *s, int &v) __asm__("FUN_08062310");
void rel0810a9f0(Strm *s, E0810a9f0 &e) __asm__("FUN_08108fd4");
void rsz0810a9f0(L0810a9f0 *l, int n) __asm__("FUN_0810a920");
Strm *f0810a9f0(L0810a9f0 *l, Strm *s) __asm__("FUN_0810a9f0");
Strm *f0810a9f0(L0810a9f0 *l, Strm *s)
{
    int n = 0;
    rel0810a9f0(rint0810a9f0(s, n), l->m_default);
    rsz0810a9f0(l, n);
    for (int i = 0; i < n; i++)
        rel0810a9f0(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0810ab70 { int m[8]; };
struct L0810ab70 { int m_count; int m_capacity; E0810ab70 *m_data; E0810ab70 m_default; };
Strm *rint0810ab70(Strm *s, int &v) __asm__("FUN_08062310");
void rel0810ab70(Strm *s, E0810ab70 &e) __asm__("FUN_0810aa64");
void rsz0810ab70(L0810ab70 *l, int n) __asm__("FUN_0810aaa4");
Strm *f0810ab70(L0810ab70 *l, Strm *s) __asm__("FUN_0810ab70");
Strm *f0810ab70(L0810ab70 *l, Strm *s)
{
    int n = 0;
    rel0810ab70(rint0810ab70(s, n), l->m_default);
    rsz0810ab70(l, n);
    for (int i = 0; i < n; i++)
        rel0810ab70(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0810e768 { int m[4]; };
struct L0810e768 { int m_count; int m_capacity; E0810e768 *m_data; E0810e768 m_default; };
Strm *rint0810e768(Strm *s, int &v) __asm__("FUN_08062310");
void rel0810e768(Strm *s, E0810e768 &e) __asm__("FUN_08d5fc30");
void rsz0810e768(L0810e768 *l, int n) __asm__("FUN_0810e6f4");
Strm *f0810e768(L0810e768 *l, Strm *s) __asm__("FUN_0810e768");
Strm *f0810e768(L0810e768 *l, Strm *s)
{
    int n = 0;
    rel0810e768(rint0810e768(s, n), l->m_default);
    rsz0810e768(l, n);
    for (int i = 0; i < n; i++)
        rel0810e768(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0810eaa0 { int m[5]; };
struct L0810eaa0 { int m_count; int m_capacity; E0810eaa0 *m_data; E0810eaa0 m_default; };
Strm *rint0810eaa0(Strm *s, int &v) __asm__("FUN_08062310");
void rel0810eaa0(Strm *s, E0810eaa0 &e) __asm__("FUN_080f6888");
void rsz0810eaa0(L0810eaa0 *l, int n) __asm__("FUN_0810e9d0");
Strm *f0810eaa0(L0810eaa0 *l, Strm *s) __asm__("FUN_0810eaa0");
Strm *f0810eaa0(L0810eaa0 *l, Strm *s)
{
    int n = 0;
    rel0810eaa0(rint0810eaa0(s, n), l->m_default);
    rsz0810eaa0(l, n);
    for (int i = 0; i < n; i++)
        rel0810eaa0(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0814ef20 { int m[26]; };
struct L0814ef20 { int m_count; int m_capacity; E0814ef20 *m_data; E0814ef20 m_default; };
Strm *rint0814ef20(Strm *s, int &v) __asm__("FUN_08062310");
void rel0814ef20(Strm *s, E0814ef20 &e) __asm__("FUN_0814eef8");
void rsz0814ef20(L0814ef20 *l, int n) __asm__("FUN_0814e918");
Strm *f0814ef20(L0814ef20 *l, Strm *s) __asm__("FUN_0814ef20");
Strm *f0814ef20(L0814ef20 *l, Strm *s)
{
    int n = 0;
    rel0814ef20(rint0814ef20(s, n), l->m_default);
    rsz0814ef20(l, n);
    for (int i = 0; i < n; i++)
        rel0814ef20(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08159040 { int m[7]; };
struct L08159040 { int m_count; int m_capacity; E08159040 *m_data; E08159040 m_default; };
Strm *rint08159040(Strm *s, int &v) __asm__("FUN_08062310");
void rel08159040(Strm *s, E08159040 &e) __asm__("FUN_08158c58");
void rsz08159040(L08159040 *l, int n) __asm__("FUN_08158f70");
Strm *f08159040(L08159040 *l, Strm *s) __asm__("FUN_08159040");
Strm *f08159040(L08159040 *l, Strm *s)
{
    int n = 0;
    rel08159040(rint08159040(s, n), l->m_default);
    rsz08159040(l, n);
    for (int i = 0; i < n; i++)
        rel08159040(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08169d54 { int m[2]; };
struct L08169d54 { int m_count; int m_capacity; E08169d54 *m_data; E08169d54 m_default; };
Strm *rint08169d54(Strm *s, int &v) __asm__("FUN_08062310");
void rel08169d54(Strm *s, E08169d54 &e) __asm__("FUN_08169400");
void rsz08169d54(L08169d54 *l, int n) __asm__("FUN_08169c88");
Strm *f08169d54(L08169d54 *l, Strm *s) __asm__("FUN_08169d54");
Strm *f08169d54(L08169d54 *l, Strm *s)
{
    int n = 0;
    rel08169d54(rint08169d54(s, n), l->m_default);
    rsz08169d54(l, n);
    for (int i = 0; i < n; i++)
        rel08169d54(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08169e6c { int m[4]; };
struct L08169e6c { int m_count; int m_capacity; E08169e6c *m_data; E08169e6c m_default; };
Strm *rint08169e6c(Strm *s, int &v) __asm__("FUN_08062310");
void rel08169e6c(Strm *s, E08169e6c &e) __asm__("FUN_08d664f8");
void rsz08169e6c(L08169e6c *l, int n) __asm__("FUN_08169dc8");
Strm *f08169e6c(L08169e6c *l, Strm *s) __asm__("FUN_08169e6c");
Strm *f08169e6c(L08169e6c *l, Strm *s)
{
    int n = 0;
    rel08169e6c(rint08169e6c(s, n), l->m_default);
    rsz08169e6c(l, n);
    for (int i = 0; i < n; i++)
        rel08169e6c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08169ee0 { int m[2]; };
struct L08169ee0 { int m_count; int m_capacity; E08169ee0 *m_data; E08169ee0 m_default; };
Strm *rint08169ee0(Strm *s, int &v) __asm__("FUN_08062310");
void rel08169ee0(Strm *s, E08169ee0 &e) __asm__("FUN_081695f0");
void rsz08169ee0(L08169ee0 *l, int n) __asm__("FUN_08113748");
Strm *f08169ee0(L08169ee0 *l, Strm *s) __asm__("FUN_08169ee0");
Strm *f08169ee0(L08169ee0 *l, Strm *s)
{
    int n = 0;
    rel08169ee0(rint08169ee0(s, n), l->m_default);
    rsz08169ee0(l, n);
    for (int i = 0; i < n; i++)
        rel08169ee0(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08169f54 { int m[2]; };
struct L08169f54 { int m_count; int m_capacity; E08169f54 *m_data; E08169f54 m_default; };
Strm *rint08169f54(Strm *s, int &v) __asm__("FUN_08062310");
void rel08169f54(Strm *s, E08169f54 &e) __asm__("FUN_08169618");
void rsz08169f54(L08169f54 *l, int n) __asm__("FUN_081217b8");
Strm *f08169f54(L08169f54 *l, Strm *s) __asm__("FUN_08169f54");
Strm *f08169f54(L08169f54 *l, Strm *s)
{
    int n = 0;
    rel08169f54(rint08169f54(s, n), l->m_default);
    rsz08169f54(l, n);
    for (int i = 0; i < n; i++)
        rel08169f54(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0816a098 { int m[10]; };
struct L0816a098 { int m_count; int m_capacity; E0816a098 *m_data; E0816a098 m_default; };
Strm *rint0816a098(Strm *s, int &v) __asm__("FUN_08062310");
void rel0816a098(Strm *s, E0816a098 &e) __asm__("FUN_08d317ec");
void rsz0816a098(L0816a098 *l, int n) __asm__("FUN_08169fc8");
Strm *f0816a098(L0816a098 *l, Strm *s) __asm__("FUN_0816a098");
Strm *f0816a098(L0816a098 *l, Strm *s)
{
    int n = 0;
    rel0816a098(rint0816a098(s, n), l->m_default);
    rsz0816a098(l, n);
    for (int i = 0; i < n; i++)
        rel0816a098(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0816a1ac { int m[3]; };
struct L0816a1ac { int m_count; int m_capacity; E0816a1ac *m_data; E0816a1ac m_default; };
Strm *rint0816a1ac(Strm *s, int &v) __asm__("FUN_08062310");
void rel0816a1ac(Strm *s, E0816a1ac &e) __asm__("FUN_08d67008");
void rsz0816a1ac(L0816a1ac *l, int n) __asm__("FUN_0816a10c");
Strm *f0816a1ac(L0816a1ac *l, Strm *s) __asm__("FUN_0816a1ac");
Strm *f0816a1ac(L0816a1ac *l, Strm *s)
{
    int n = 0;
    rel0816a1ac(rint0816a1ac(s, n), l->m_default);
    rsz0816a1ac(l, n);
    for (int i = 0; i < n; i++)
        rel0816a1ac(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0816badc { int m[3]; };
struct L0816badc { int m_count; int m_capacity; E0816badc *m_data; E0816badc m_default; };
Strm *rint0816badc(Strm *s, int &v) __asm__("FUN_08062310");
void rel0816badc(Strm *s, E0816badc &e) __asm__("FUN_08d66b2c");
void rsz0816badc(L0816badc *l, int n) __asm__("FUN_0816ba3c");
Strm *f0816badc(L0816badc *l, Strm *s) __asm__("FUN_0816badc");
Strm *f0816badc(L0816badc *l, Strm *s)
{
    int n = 0;
    rel0816badc(rint0816badc(s, n), l->m_default);
    rsz0816badc(l, n);
    for (int i = 0; i < n; i++)
        rel0816badc(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0816bb50 { int m[5]; };
struct L0816bb50 { int m_count; int m_capacity; E0816bb50 *m_data; E0816bb50 m_default; };
Strm *rint0816bb50(Strm *s, int &v) __asm__("FUN_08062310");
void rel0816bb50(Strm *s, E0816bb50 &e) __asm__("FUN_08d66dd0");
void rsz0816bb50(L0816bb50 *l, int n) __asm__("FUN_08119564");
Strm *f0816bb50(L0816bb50 *l, Strm *s) __asm__("FUN_0816bb50");
Strm *f0816bb50(L0816bb50 *l, Strm *s)
{
    int n = 0;
    rel0816bb50(rint0816bb50(s, n), l->m_default);
    rsz0816bb50(l, n);
    for (int i = 0; i < n; i++)
        rel0816bb50(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0816bd00 { int m[8]; };
struct L0816bd00 { int m_count; int m_capacity; E0816bd00 *m_data; E0816bd00 m_default; };
Strm *rint0816bd00(Strm *s, int &v) __asm__("FUN_08062310");
void rel0816bd00(Strm *s, E0816bd00 &e) __asm__("FUN_08d311e8");
void rsz0816bd00(L0816bd00 *l, int n) __asm__("FUN_0816bc40");
Strm *f0816bd00(L0816bd00 *l, Strm *s) __asm__("FUN_0816bd00");
Strm *f0816bd00(L0816bd00 *l, Strm *s)
{
    int n = 0;
    rel0816bd00(rint0816bd00(s, n), l->m_default);
    rsz0816bd00(l, n);
    for (int i = 0; i < n; i++)
        rel0816bd00(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0816bd74 { int m[7]; };
struct L0816bd74 { int m_count; int m_capacity; E0816bd74 *m_data; E0816bd74 m_default; };
Strm *rint0816bd74(Strm *s, int &v) __asm__("FUN_08062310");
void rel0816bd74(Strm *s, E0816bd74 &e) __asm__("FUN_08d67fe4");
void rsz0816bd74(L0816bd74 *l, int n) __asm__("FUN_08120db0");
Strm *f0816bd74(L0816bd74 *l, Strm *s) __asm__("FUN_0816bd74");
Strm *f0816bd74(L0816bd74 *l, Strm *s)
{
    int n = 0;
    rel0816bd74(rint0816bd74(s, n), l->m_default);
    rsz0816bd74(l, n);
    for (int i = 0; i < n; i++)
        rel0816bd74(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0816be88 { int m[3]; };
struct L0816be88 { int m_count; int m_capacity; E0816be88 *m_data; E0816be88 m_default; };
Strm *rint0816be88(Strm *s, int &v) __asm__("FUN_08062310");
void rel0816be88(Strm *s, E0816be88 &e) __asm__("FUN_08d66a74");
void rsz0816be88(L0816be88 *l, int n) __asm__("FUN_0816bde8");
Strm *f0816be88(L0816be88 *l, Strm *s) __asm__("FUN_0816be88");
Strm *f0816be88(L0816be88 *l, Strm *s)
{
    int n = 0;
    rel0816be88(rint0816be88(s, n), l->m_default);
    rsz0816be88(l, n);
    for (int i = 0; i < n; i++)
        rel0816be88(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0816c044 { int m[11]; };
struct L0816c044 { int m_count; int m_capacity; E0816c044 *m_data; E0816c044 m_default; };
Strm *rint0816c044(Strm *s, int &v) __asm__("FUN_08062310");
void rel0816c044(Strm *s, E0816c044 &e) __asm__("FUN_08d661e4");
void rsz0816c044(L0816c044 *l, int n) __asm__("FUN_0816bf78");
Strm *f0816c044(L0816c044 *l, Strm *s) __asm__("FUN_0816c044");
Strm *f0816c044(L0816c044 *l, Strm *s)
{
    int n = 0;
    rel0816c044(rint0816c044(s, n), l->m_default);
    rsz0816c044(l, n);
    for (int i = 0; i < n; i++)
        rel0816c044(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0817a048 { int m[3]; };
struct L0817a048 { int m_count; int m_capacity; E0817a048 *m_data; E0817a048 m_default; };
Strm *rint0817a048(Strm *s, int &v) __asm__("FUN_08062310");
void rel0817a048(Strm *s, E0817a048 &e) __asm__("FUN_0833a568");
void rsz0817a048(L0817a048 *l, int n) __asm__("FUN_08179f78");
Strm *f0817a048(L0817a048 *l, Strm *s) __asm__("FUN_0817a048");
Strm *f0817a048(L0817a048 *l, Strm *s)
{
    int n = 0;
    rel0817a048(rint0817a048(s, n), l->m_default);
    rsz0817a048(l, n);
    for (int i = 0; i < n; i++)
        rel0817a048(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0817a18c { int m[18]; };
struct L0817a18c { int m_count; int m_capacity; E0817a18c *m_data; E0817a18c m_default; };
Strm *rint0817a18c(Strm *s, int &v) __asm__("FUN_08062310");
void rel0817a18c(Strm *s, E0817a18c &e) __asm__("FUN_083364c8");
void rsz0817a18c(L0817a18c *l, int n) __asm__("FUN_0817a0bc");
Strm *f0817a18c(L0817a18c *l, Strm *s) __asm__("FUN_0817a18c");
Strm *f0817a18c(L0817a18c *l, Strm *s)
{
    int n = 0;
    rel0817a18c(rint0817a18c(s, n), l->m_default);
    rsz0817a18c(l, n);
    for (int i = 0; i < n; i++)
        rel0817a18c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0817e22c { int m[12]; };
struct L0817e22c { int m_count; int m_capacity; E0817e22c *m_data; E0817e22c m_default; };
Strm *rint0817e22c(Strm *s, int &v) __asm__("FUN_08062310");
void rel0817e22c(Strm *s, E0817e22c &e) __asm__("FUN_0817de18");
void rsz0817e22c(L0817e22c *l, int n) __asm__("FUN_0815c204");
Strm *f0817e22c(L0817e22c *l, Strm *s) __asm__("FUN_0817e22c");
Strm *f0817e22c(L0817e22c *l, Strm *s)
{
    int n = 0;
    rel0817e22c(rint0817e22c(s, n), l->m_default);
    rsz0817e22c(l, n);
    for (int i = 0; i < n; i++)
        rel0817e22c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0817e370 { int m[8]; };
struct L0817e370 { int m_count; int m_capacity; E0817e370 *m_data; E0817e370 m_default; };
Strm *rint0817e370(Strm *s, int &v) __asm__("FUN_08062310");
void rel0817e370(Strm *s, E0817e370 &e) __asm__("FUN_08339678");
void rsz0817e370(L0817e370 *l, int n) __asm__("FUN_0817e2a0");
Strm *f0817e370(L0817e370 *l, Strm *s) __asm__("FUN_0817e370");
Strm *f0817e370(L0817e370 *l, Strm *s)
{
    int n = 0;
    rel0817e370(rint0817e370(s, n), l->m_default);
    rsz0817e370(l, n);
    for (int i = 0; i < n; i++)
        rel0817e370(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08180740 { int m[20]; };
struct L08180740 { int m_count; int m_capacity; E08180740 *m_data; E08180740 m_default; };
Strm *rint08180740(Strm *s, int &v) __asm__("FUN_08062310");
void rel08180740(Strm *s, E08180740 &e) __asm__("FUN_08180264");
void rsz08180740(L08180740 *l, int n) __asm__("FUN_081632f0");
Strm *f08180740(L08180740 *l, Strm *s) __asm__("FUN_08180740");
Strm *f08180740(L08180740 *l, Strm *s)
{
    int n = 0;
    rel08180740(rint08180740(s, n), l->m_default);
    rsz08180740(l, n);
    for (int i = 0; i < n; i++)
        rel08180740(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E081b35f8 { int m[7]; };
struct L081b35f8 { int m_count; int m_capacity; E081b35f8 *m_data; E081b35f8 m_default; };
Strm *rint081b35f8(Strm *s, int &v) __asm__("FUN_08062310");
void rel081b35f8(Strm *s, E081b35f8 &e) __asm__("FUN_08e4a4b0");
void rsz081b35f8(L081b35f8 *l, int n) __asm__("FUN_081b352c");
Strm *f081b35f8(L081b35f8 *l, Strm *s) __asm__("FUN_081b35f8");
Strm *f081b35f8(L081b35f8 *l, Strm *s)
{
    int n = 0;
    rel081b35f8(rint081b35f8(s, n), l->m_default);
    rsz081b35f8(l, n);
    for (int i = 0; i < n; i++)
        rel081b35f8(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E081b3738 { int m[12]; };
struct L081b3738 { int m_count; int m_capacity; E081b3738 *m_data; E081b3738 m_default; };
Strm *rint081b3738(Strm *s, int &v) __asm__("FUN_08062310");
void rel081b3738(Strm *s, E081b3738 &e) __asm__("FUN_08e4a1b8");
void rsz081b3738(L081b3738 *l, int n) __asm__("FUN_081b366c");
Strm *f081b3738(L081b3738 *l, Strm *s) __asm__("FUN_081b3738");
Strm *f081b3738(L081b3738 *l, Strm *s)
{
    int n = 0;
    rel081b3738(rint081b3738(s, n), l->m_default);
    rsz081b3738(l, n);
    for (int i = 0; i < n; i++)
        rel081b3738(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E08315718 { int m[6]; };
struct L08315718 { int m_count; int m_capacity; E08315718 *m_data; E08315718 m_default; };
Strm *rint08315718(Strm *s, int &v) __asm__("FUN_08062310");
void rel08315718(Strm *s, E08315718 &e) __asm__("FUN_08332e3c");
void rsz08315718(L08315718 *l, int n) __asm__("FUN_083153b0");
Strm *f08315718(L08315718 *l, Strm *s) __asm__("FUN_08315718");
Strm *f08315718(L08315718 *l, Strm *s)
{
    int n = 0;
    rel08315718(rint08315718(s, n), l->m_default);
    rsz08315718(l, n);
    for (int i = 0; i < n; i++)
        rel08315718(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0831605c { int m[13]; };
struct L0831605c { int m_count; int m_capacity; E0831605c *m_data; E0831605c m_default; };
Strm *rint0831605c(Strm *s, int &v) __asm__("FUN_08062310");
void rel0831605c(Strm *s, E0831605c &e) __asm__("FUN_08318634");
void rsz0831605c(L0831605c *l, int n) __asm__("FUN_08309e1c");
Strm *f0831605c(L0831605c *l, Strm *s) __asm__("FUN_0831605c");
Strm *f0831605c(L0831605c *l, Strm *s)
{
    int n = 0;
    rel0831605c(rint0831605c(s, n), l->m_default);
    rsz0831605c(l, n);
    for (int i = 0; i < n; i++)
        rel0831605c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E083315b4 { int m[2]; };
struct L083315b4 { int m_count; int m_capacity; E083315b4 *m_data; E083315b4 m_default; };
Strm *rint083315b4(Strm *s, int &v) __asm__("FUN_08062310");
void rel083315b4(Strm *s, E083315b4 &e) __asm__("FUN_0832cf40");
void rsz083315b4(L083315b4 *l, int n) __asm__("FUN_083314e8");
Strm *f083315b4(L083315b4 *l, Strm *s) __asm__("FUN_083315b4");
Strm *f083315b4(L083315b4 *l, Strm *s)
{
    int n = 0;
    rel083315b4(rint083315b4(s, n), l->m_default);
    rsz083315b4(l, n);
    for (int i = 0; i < n; i++)
        rel083315b4(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0833598c { int m[8]; };
struct L0833598c { int m_count; int m_capacity; E0833598c *m_data; E0833598c m_default; };
Strm *rint0833598c(Strm *s, int &v) __asm__("FUN_08062310");
void rel0833598c(Strm *s, E0833598c &e) __asm__("FUN_08344a24");
void rsz0833598c(L0833598c *l, int n) __asm__("FUN_0814cf50");
Strm *f0833598c(L0833598c *l, Strm *s) __asm__("FUN_0833598c");
Strm *f0833598c(L0833598c *l, Strm *s)
{
    int n = 0;
    rel0833598c(rint0833598c(s, n), l->m_default);
    rsz0833598c(l, n);
    for (int i = 0; i < n; i++)
        rel0833598c(s, l->m_data[i]);
    l->m_count = n;
    return s;
}

struct E0833f1b8 { int m[29]; };
struct L0833f1b8 { int m_count; int m_capacity; E0833f1b8 *m_data; E0833f1b8 m_default; };
Strm *rint0833f1b8(Strm *s, int &v) __asm__("FUN_08062310");
void rel0833f1b8(Strm *s, E0833f1b8 &e) __asm__("FUN_0833f588");
void rsz0833f1b8(L0833f1b8 *l, int n) __asm__("FUN_081535a8");
Strm *f0833f1b8(L0833f1b8 *l, Strm *s) __asm__("FUN_0833f1b8");
Strm *f0833f1b8(L0833f1b8 *l, Strm *s)
{
    int n = 0;
    rel0833f1b8(rint0833f1b8(s, n), l->m_default);
    rsz0833f1b8(l, n);
    for (int i = 0; i < n; i++)
        rel0833f1b8(s, l->m_data[i]);
    l->m_count = n;
    return s;
}
