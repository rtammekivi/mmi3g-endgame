/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E08434320 { char m[12]; };
class S08434320 {
public:
    S08434320 &operator>>(int &v) __asm__("FUN_08062310");
    S08434320 &operator>>(E08434320 &v) __asm__("FUN_0847a91c");
};
struct L08434320 {
    int m_count;
    int m_capacity;
    E08434320 *m_data;
    E08434320 m_default;
    void resize(int n) __asm__("FUN_08434250");
};
S08434320 &fn08434320(L08434320 &l, S08434320 &s) __asm__("FUN_08434320");
S08434320 &fn08434320(L08434320 &l, S08434320 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08448648 { char m[48]; };
class S08448648 {
public:
    S08448648 &operator>>(int &v) __asm__("FUN_08062310");
    S08448648 &operator>>(E08448648 &v) __asm__("FUN_08f6cd64");
};
struct L08448648 {
    int m_count;
    int m_capacity;
    E08448648 *m_data;
    E08448648 m_default;
    void resize(int n) __asm__("FUN_083607d8");
};
S08448648 &fn08448648(L08448648 &l, S08448648 &s) __asm__("FUN_08448648");
S08448648 &fn08448648(L08448648 &l, S08448648 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08454f20 { char m[44]; };
class S08454f20 {
public:
    S08454f20 &operator>>(int &v) __asm__("FUN_08062310");
    S08454f20 &operator>>(E08454f20 &v) __asm__("FUN_08f7638c");
};
struct L08454f20 {
    int m_count;
    int m_capacity;
    E08454f20 *m_data;
    E08454f20 m_default;
    void resize(int n) __asm__("FUN_083f156c");
};
S08454f20 &fn08454f20(L08454f20 &l, S08454f20 &s) __asm__("FUN_08454f20");
S08454f20 &fn08454f20(L08454f20 &l, S08454f20 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0845a3a0 { char m[24]; };
class S0845a3a0 {
public:
    S0845a3a0 &operator>>(int &v) __asm__("FUN_08062310");
    S0845a3a0 &operator>>(E0845a3a0 &v) __asm__("FUN_08459c20");
};
struct L0845a3a0 {
    int m_count;
    int m_capacity;
    E0845a3a0 *m_data;
    E0845a3a0 m_default;
    void resize(int n) __asm__("FUN_0845a2fc");
};
S0845a3a0 &fn0845a3a0(L0845a3a0 &l, S0845a3a0 &s) __asm__("FUN_0845a3a0");
S0845a3a0 &fn0845a3a0(L0845a3a0 &l, S0845a3a0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0845a4b8 { char m[12]; };
class S0845a4b8 {
public:
    S0845a4b8 &operator>>(int &v) __asm__("FUN_08062310");
    S0845a4b8 &operator>>(E0845a4b8 &v) __asm__("FUN_08459be4");
};
struct L0845a4b8 {
    int m_count;
    int m_capacity;
    E0845a4b8 *m_data;
    E0845a4b8 m_default;
    void resize(int n) __asm__("FUN_0845a414");
};
S0845a4b8 &fn0845a4b8(L0845a4b8 &l, S0845a4b8 &s) __asm__("FUN_0845a4b8");
S0845a4b8 &fn0845a4b8(L0845a4b8 &l, S0845a4b8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0845dcb4 { char m[16]; };
class S0845dcb4 {
public:
    S0845dcb4 &operator>>(int &v) __asm__("FUN_08062310");
    S0845dcb4 &operator>>(E0845dcb4 &v) __asm__("FUN_08f743d0");
};
struct L0845dcb4 {
    int m_count;
    int m_capacity;
    E0845dcb4 *m_data;
    E0845dcb4 m_default;
    void resize(int n) __asm__("FUN_0845dbe4");
};
S0845dcb4 &fn0845dcb4(L0845dcb4 &l, S0845dcb4 &s) __asm__("FUN_0845dcb4");
S0845dcb4 &fn0845dcb4(L0845dcb4 &l, S0845dcb4 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0845ddf8 { char m[36]; };
class S0845ddf8 {
public:
    S0845ddf8 &operator>>(int &v) __asm__("FUN_08062310");
    S0845ddf8 &operator>>(E0845ddf8 &v) __asm__("FUN_08f74758");
};
struct L0845ddf8 {
    int m_count;
    int m_capacity;
    E0845ddf8 *m_data;
    E0845ddf8 m_default;
    void resize(int n) __asm__("FUN_0845dd28");
};
S0845ddf8 &fn0845ddf8(L0845ddf8 &l, S0845ddf8 &s) __asm__("FUN_0845ddf8");
S0845ddf8 &fn0845ddf8(L0845ddf8 &l, S0845ddf8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E084637e0 { char m[8]; };
class S084637e0 {
public:
    S084637e0 &operator>>(int &v) __asm__("FUN_08062310");
    S084637e0 &operator>>(E084637e0 &v) __asm__("FUN_0810f3d8");
};
struct L084637e0 {
    int m_count;
    int m_capacity;
    E084637e0 *m_data;
    E084637e0 m_default;
    void resize(int n) __asm__("FUN_083faa1c");
};
S084637e0 &fn084637e0(L084637e0 &l, S084637e0 &s) __asm__("FUN_084637e0");
S084637e0 &fn084637e0(L084637e0 &l, S084637e0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08463b68 { char m[36]; };
class S08463b68 {
public:
    S08463b68 &operator>>(int &v) __asm__("FUN_08062310");
    S08463b68 &operator>>(E08463b68 &v) __asm__("FUN_08f763dc");
};
struct L08463b68 {
    int m_count;
    int m_capacity;
    E08463b68 *m_data;
    E08463b68 m_default;
    void resize(int n) __asm__("FUN_08463a98");
};
S08463b68 &fn08463b68(L08463b68 &l, S08463b68 &s) __asm__("FUN_08463b68");
S08463b68 &fn08463b68(L08463b68 &l, S08463b68 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08466f94 { char m[24]; };
class S08466f94 {
public:
    S08466f94 &operator>>(int &v) __asm__("FUN_08062310");
    S08466f94 &operator>>(E08466f94 &v) __asm__("FUN_08466abc");
};
struct L08466f94 {
    int m_count;
    int m_capacity;
    E08466f94 *m_data;
    E08466f94 m_default;
    void resize(int n) __asm__("FUN_08466f20");
};
S08466f94 &fn08466f94(L08466f94 &l, S08466f94 &s) __asm__("FUN_08466f94");
S08466f94 &fn08466f94(L08466f94 &l, S08466f94 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08469434 { char m[20]; };
class S08469434 {
public:
    S08469434 &operator>>(int &v) __asm__("FUN_08062310");
    S08469434 &operator>>(E08469434 &v) __asm__("FUN_08467c00");
};
struct L08469434 {
    int m_count;
    int m_capacity;
    E08469434 *m_data;
    E08469434 m_default;
    void resize(int n) __asm__("FUN_08469368");
};
S08469434 &fn08469434(L08469434 &l, S08469434 &s) __asm__("FUN_08469434");
S08469434 &fn08469434(L08469434 &l, S08469434 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08469578 { char m[12]; };
class S08469578 {
public:
    S08469578 &operator>>(int &v) __asm__("FUN_08062310");
    S08469578 &operator>>(E08469578 &v) __asm__("FUN_08469b58");
};
struct L08469578 {
    int m_count;
    int m_capacity;
    E08469578 *m_data;
    E08469578 m_default;
    void resize(int n) __asm__("FUN_084694a8");
};
S08469578 &fn08469578(L08469578 &l, S08469578 &s) __asm__("FUN_08469578");
S08469578 &fn08469578(L08469578 &l, S08469578 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0846a664 { char m[12]; };
class S0846a664 {
public:
    S0846a664 &operator>>(int &v) __asm__("FUN_08062310");
    S0846a664 &operator>>(E0846a664 &v) __asm__("FUN_0846a348");
};
struct L0846a664 {
    int m_count;
    int m_capacity;
    E0846a664 *m_data;
    E0846a664 m_default;
    void resize(int n) __asm__("FUN_0846a5f0");
};
S0846a664 &fn0846a664(L0846a664 &l, S0846a664 &s) __asm__("FUN_0846a664");
S0846a664 &fn0846a664(L0846a664 &l, S0846a664 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08479888 { char m[16]; };
class S08479888 {
public:
    S08479888 &operator>>(int &v) __asm__("FUN_08062310");
    S08479888 &operator>>(E08479888 &v) __asm__("FUN_08473f0c");
};
struct L08479888 {
    int m_count;
    int m_capacity;
    E08479888 *m_data;
    E08479888 m_default;
    void resize(int n) __asm__("FUN_084797b8");
};
S08479888 &fn08479888(L08479888 &l, S08479888 &s) __asm__("FUN_08479888");
S08479888 &fn08479888(L08479888 &l, S08479888 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E084799cc { char m[36]; };
class S084799cc {
public:
    S084799cc &operator>>(int &v) __asm__("FUN_08062310");
    S084799cc &operator>>(E084799cc &v) __asm__("FUN_084742d4");
};
struct L084799cc {
    int m_count;
    int m_capacity;
    E084799cc *m_data;
    E084799cc m_default;
    void resize(int n) __asm__("FUN_084798fc");
};
S084799cc &fn084799cc(L084799cc &l, S084799cc &s) __asm__("FUN_084799cc");
S084799cc &fn084799cc(L084799cc &l, S084799cc &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08479b10 { char m[32]; };
class S08479b10 {
public:
    S08479b10 &operator>>(int &v) __asm__("FUN_08062310");
    S08479b10 &operator>>(E08479b10 &v) __asm__("FUN_084746dc");
};
struct L08479b10 {
    int m_count;
    int m_capacity;
    E08479b10 *m_data;
    E08479b10 m_default;
    void resize(int n) __asm__("FUN_08479a40");
};
S08479b10 &fn08479b10(L08479b10 &l, S08479b10 &s) __asm__("FUN_08479b10");
S08479b10 &fn08479b10(L08479b10 &l, S08479b10 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0847b444 { char m[3]; };
class S0847b444 {
public:
    S0847b444 &operator>>(int &v) __asm__("FUN_08062310");
    S0847b444 &operator>>(E0847b444 &v) __asm__("FUN_0847a81c");
};
struct L0847b444 {
    int m_count;
    int m_capacity;
    E0847b444 *m_data;
    E0847b444 m_default;
    void resize(int n) __asm__("FUN_0847b374");
};
S0847b444 &fn0847b444(L0847b444 &l, S0847b444 &s) __asm__("FUN_0847b444");
S0847b444 &fn0847b444(L0847b444 &l, S0847b444 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0848b9dc { char m[24]; };
class S0848b9dc {
public:
    S0848b9dc &operator>>(int &v) __asm__("FUN_08062310");
    S0848b9dc &operator>>(E0848b9dc &v) __asm__("FUN_08489294");
};
struct L0848b9dc {
    int m_count;
    int m_capacity;
    E0848b9dc *m_data;
    E0848b9dc m_default;
    void resize(int n) __asm__("FUN_0848b90c");
};
S0848b9dc &fn0848b9dc(L0848b9dc &l, S0848b9dc &s) __asm__("FUN_0848b9dc");
S0848b9dc &fn0848b9dc(L0848b9dc &l, S0848b9dc &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0848bb1c { char m[8]; };
class S0848bb1c {
public:
    S0848bb1c &operator>>(int &v) __asm__("FUN_08062310");
    S0848bb1c &operator>>(E0848bb1c &v) __asm__("FUN_084892fc");
};
struct L0848bb1c {
    int m_count;
    int m_capacity;
    E0848bb1c *m_data;
    E0848bb1c m_default;
    void resize(int n) __asm__("FUN_0848ba50");
};
S0848bb1c &fn0848bb1c(L0848bb1c &l, S0848bb1c &s) __asm__("FUN_0848bb1c");
S0848bb1c &fn0848bb1c(L0848bb1c &l, S0848bb1c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E084cbae4 { char m[24]; };
class S084cbae4 {
public:
    S084cbae4 &operator>>(int &v) __asm__("FUN_08062310");
    S084cbae4 &operator>>(E084cbae4 &v) __asm__("FUN_08f7bd60");
};
struct L084cbae4 {
    int m_count;
    int m_capacity;
    E084cbae4 *m_data;
    E084cbae4 m_default;
    void resize(int n) __asm__("FUN_084cba14");
};
S084cbae4 &fn084cbae4(L084cbae4 &l, S084cbae4 &s) __asm__("FUN_084cbae4");
S084cbae4 &fn084cbae4(L084cbae4 &l, S084cbae4 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E084da3a8 { char m[20]; };
class S084da3a8 {
public:
    S084da3a8 &operator>>(int &v) __asm__("FUN_08062310");
    S084da3a8 &operator>>(E084da3a8 &v) __asm__("FUN_08f7c274");
};
struct L084da3a8 {
    int m_count;
    int m_capacity;
    E084da3a8 *m_data;
    E084da3a8 m_default;
    void resize(int n) __asm__("FUN_084ab470");
};
S084da3a8 &fn084da3a8(L084da3a8 &l, S084da3a8 &s) __asm__("FUN_084da3a8");
S084da3a8 &fn084da3a8(L084da3a8 &l, S084da3a8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

