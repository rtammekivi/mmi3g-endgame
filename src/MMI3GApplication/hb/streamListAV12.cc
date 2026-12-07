/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E0842d4f0 { char m[28]; };
class S0842d4f0 {
public:
    S0842d4f0 &operator>>(int &v) __asm__("FUN_08062310");
    S0842d4f0 &operator>>(E0842d4f0 &v) __asm__("FUN_0842dfe4");
};
struct L0842d4f0 {
    int m_count;
    int m_capacity;
    E0842d4f0 *m_data;
    E0842d4f0 m_default;
    void resize(int n) __asm__("FUN_0842d420");
};
S0842d4f0 &fn0842d4f0(L0842d4f0 &l, S0842d4f0 &s) __asm__("FUN_0842d4f0");
S0842d4f0 &fn0842d4f0(L0842d4f0 &l, S0842d4f0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0842db50 { char m[28]; };
class S0842db50 {
public:
    S0842db50 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0842db50 &operator<<(const E0842db50 &v) __asm__("FUN_0842e024");
};
struct L0842db50 {
    int m_count;
    int m_capacity;
    E0842db50 *m_data;
    E0842db50 m_default;
};
S0842db50 &fn0842db50(const L0842db50 &l, S0842db50 &s) __asm__("FUN_0842db50");
S0842db50 &fn0842db50(const L0842db50 &l, S0842db50 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E09066ff0 { char m[16]; };
class S09066ff0 {
public:
    S09066ff0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09066ff0 &operator<<(const E09066ff0 &v) __asm__("FUN_090617aa");
};
struct L09066ff0 {
    int m_count;
    int m_capacity;
    E09066ff0 *m_data;
    E09066ff0 m_default;
};
S09066ff0 &fn09066ff0(const L09066ff0 &l, S09066ff0 &s) __asm__("FUN_09066ff0");
S09066ff0 &fn09066ff0(const L09066ff0 &l, S09066ff0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E09067058 { char m[8]; };
class S09067058 {
public:
    S09067058 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09067058 &operator<<(const E09067058 &v) __asm__("FUN_09066bc6");
};
struct L09067058 {
    int m_count;
    int m_capacity;
    E09067058 *m_data;
    E09067058 m_default;
};
S09067058 &fn09067058(const L09067058 &l, S09067058 &s) __asm__("FUN_09067058");
S09067058 &fn09067058(const L09067058 &l, S09067058 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E090671cc { char m[16]; };
class S090671cc {
public:
    S090671cc &operator>>(int &v) __asm__("FUN_08062310");
    S090671cc &operator>>(E090671cc &v) __asm__("FUN_0906178c");
};
struct L090671cc {
    int m_count;
    int m_capacity;
    E090671cc *m_data;
    E090671cc m_default;
    void resize(int n) __asm__("FUN_09067128");
};
S090671cc &fn090671cc(L090671cc &l, S090671cc &s) __asm__("FUN_090671cc");
S090671cc &fn090671cc(L090671cc &l, S090671cc &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0906738c { char m[24]; };
class S0906738c {
public:
    S0906738c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0906738c &operator<<(const E0906738c &v) __asm__("FUN_09061aa4");
};
struct L0906738c {
    int m_count;
    int m_capacity;
    E0906738c *m_data;
    E0906738c m_default;
};
S0906738c &fn0906738c(const L0906738c &l, S0906738c &s) __asm__("FUN_0906738c");
S0906738c &fn0906738c(const L0906738c &l, S0906738c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E090676c4 { char m[8]; };
class S090676c4 {
public:
    S090676c4 &operator>>(int &v) __asm__("FUN_08062310");
    S090676c4 &operator>>(E090676c4 &v) __asm__("FUN_09066ba8");
};
struct L090676c4 {
    int m_count;
    int m_capacity;
    E090676c4 *m_data;
    E090676c4 m_default;
    void resize(int n) __asm__("FUN_09067650");
};
S090676c4 &fn090676c4(L090676c4 &l, S090676c4 &s) __asm__("FUN_090676c4");
S090676c4 &fn090676c4(L090676c4 &l, S090676c4 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E090677d8 { char m[24]; };
class S090677d8 {
public:
    S090677d8 &operator>>(int &v) __asm__("FUN_08062310");
    S090677d8 &operator>>(E090677d8 &v) __asm__("FUN_09061a64");
};
struct L090677d8 {
    int m_count;
    int m_capacity;
    E090677d8 *m_data;
    E090677d8 m_default;
    void resize(int n) __asm__("FUN_09067738");
};
S090677d8 &fn090677d8(L090677d8 &l, S090677d8 &s) __asm__("FUN_090677d8");
S090677d8 &fn090677d8(L090677d8 &l, S090677d8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E09068324 { char m[16]; };
class S09068324 {
public:
    S09068324 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09068324 &operator<<(const E09068324 &v) __asm__("FUN_09068026");
};
struct L09068324 {
    int m_count;
    int m_capacity;
    E09068324 *m_data;
    E09068324 m_default;
};
S09068324 &fn09068324(const L09068324 &l, S09068324 &s) __asm__("FUN_09068324");
S09068324 &fn09068324(const L09068324 &l, S09068324 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E09068704 { char m[16]; };
class S09068704 {
public:
    S09068704 &operator>>(int &v) __asm__("FUN_08062310");
    S09068704 &operator>>(E09068704 &v) __asm__("FUN_09068008");
};
struct L09068704 {
    int m_count;
    int m_capacity;
    E09068704 *m_data;
    E09068704 m_default;
    void resize(int n) __asm__("FUN_09068660");
};
S09068704 &fn09068704(L09068704 &l, S09068704 &s) __asm__("FUN_09068704");
S09068704 &fn09068704(L09068704 &l, S09068704 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

