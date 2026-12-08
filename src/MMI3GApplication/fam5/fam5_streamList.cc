/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E08714c04 { char m[52]; };
class S08714c04 {
public:
    S08714c04 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08714c04 &operator<<(const E08714c04 &v) __asm__("FUN_087148da");
};
struct L08714c04 {
    int m_count;
    int m_capacity;
    E08714c04 *m_data;
    E08714c04 m_default;
};
S08714c04 &fn08714c04(const L08714c04 &l, S08714c04 &s) __asm__("FUN_08714c04");
S08714c04 &fn08714c04(const L08714c04 &l, S08714c04 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E087152c4 { char m[72]; };
class S087152c4 {
public:
    S087152c4 &operator>>(int &v) __asm__("FUN_08062310");
    S087152c4 &operator>>(E087152c4 &v) __asm__("FUN_085ccc18");
};
struct L087152c4 {
    int m_count;
    int m_capacity;
    E087152c4 *m_data;
    E087152c4 m_default;
    void resize(int n) __asm__("FUN_087151f4");
};
S087152c4 &fn087152c4(L087152c4 &l, S087152c4 &s) __asm__("FUN_087152c4");
S087152c4 &fn087152c4(L087152c4 &l, S087152c4 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08715338 { char m[20]; };
class S08715338 {
public:
    S08715338 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08715338 &operator<<(const E08715338 &v) __asm__("FUN_090781d8");
};
struct L08715338 {
    int m_count;
    int m_capacity;
    E08715338 *m_data;
    E08715338 m_default;
};
S08715338 &fn08715338(const L08715338 &l, S08715338 &s) __asm__("FUN_08715338");
S08715338 &fn08715338(const L08715338 &l, S08715338 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E087153a0 { char m[124]; };
class S087153a0 {
public:
    S087153a0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S087153a0 &operator<<(const E087153a0 &v) __asm__("FUN_090783c8");
};
struct L087153a0 {
    int m_count;
    int m_capacity;
    E087153a0 *m_data;
    E087153a0 m_default;
};
S087153a0 &fn087153a0(const L087153a0 &l, S087153a0 &s) __asm__("FUN_087153a0");
S087153a0 &fn087153a0(const L087153a0 &l, S087153a0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08715408 { char m[72]; };
class S08715408 {
public:
    S08715408 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08715408 &operator<<(const E08715408 &v) __asm__("FUN_085cc914");
};
struct L08715408 {
    int m_count;
    int m_capacity;
    E08715408 *m_data;
    E08715408 m_default;
};
S08715408 &fn08715408(const L08715408 &l, S08715408 &s) __asm__("FUN_08715408");
S08715408 &fn08715408(const L08715408 &l, S08715408 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08715470 { char m[8]; };
class S08715470 {
public:
    S08715470 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08715470 &operator<<(const E08715470 &v) __asm__("FUN_09078118");
};
struct L08715470 {
    int m_count;
    int m_capacity;
    E08715470 *m_data;
    E08715470 m_default;
};
S08715470 &fn08715470(const L08715470 &l, S08715470 &s) __asm__("FUN_08715470");
S08715470 &fn08715470(const L08715470 &l, S08715470 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E087154d8 { char m[24]; };
class S087154d8 {
public:
    S087154d8 &operator<<(const int &v) __asm__("FUN_0806232e");
    S087154d8 &operator<<(const E087154d8 &v) __asm__("FUN_09077f3c");
};
struct L087154d8 {
    int m_count;
    int m_capacity;
    E087154d8 *m_data;
    E087154d8 m_default;
};
S087154d8 &fn087154d8(const L087154d8 &l, S087154d8 &s) __asm__("FUN_087154d8");
S087154d8 &fn087154d8(const L087154d8 &l, S087154d8 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08715540 { char m[44]; };
class S08715540 {
public:
    S08715540 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08715540 &operator<<(const E08715540 &v) __asm__("FUN_085ce56c");
};
struct L08715540 {
    int m_count;
    int m_capacity;
    E08715540 *m_data;
    E08715540 m_default;
};
S08715540 &fn08715540(const L08715540 &l, S08715540 &s) __asm__("FUN_08715540");
S08715540 &fn08715540(const L08715540 &l, S08715540 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08715d0c { char m[52]; };
class S08715d0c {
public:
    S08715d0c &operator>>(int &v) __asm__("FUN_08062310");
    S08715d0c &operator>>(E08715d0c &v) __asm__("FUN_087148bc");
};
struct L08715d0c {
    int m_count;
    int m_capacity;
    E08715d0c *m_data;
    E08715d0c m_default;
    void resize(int n) __asm__("FUN_085cd800");
};
S08715d0c &fn08715d0c(L08715d0c &l, S08715d0c &s) __asm__("FUN_08715d0c");
S08715d0c &fn08715d0c(L08715d0c &l, S08715d0c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08715e50 { char m[20]; };
class S08715e50 {
public:
    S08715e50 &operator>>(int &v) __asm__("FUN_08062310");
    S08715e50 &operator>>(E08715e50 &v) __asm__("FUN_0907822c");
};
struct L08715e50 {
    int m_count;
    int m_capacity;
    E08715e50 *m_data;
    E08715e50 m_default;
    void resize(int n) __asm__("FUN_08715d80");
};
S08715e50 &fn08715e50(L08715e50 &l, S08715e50 &s) __asm__("FUN_08715e50");
S08715e50 &fn08715e50(L08715e50 &l, S08715e50 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08715f94 { char m[8]; };
class S08715f94 {
public:
    S08715f94 &operator>>(int &v) __asm__("FUN_08062310");
    S08715f94 &operator>>(E08715f94 &v) __asm__("FUN_0907814c");
};
struct L08715f94 {
    int m_count;
    int m_capacity;
    E08715f94 *m_data;
    E08715f94 m_default;
    void resize(int n) __asm__("FUN_08715ec4");
};
S08715f94 &fn08715f94(L08715f94 &l, S08715f94 &s) __asm__("FUN_08715f94");
S08715f94 &fn08715f94(L08715f94 &l, S08715f94 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E087160d8 { char m[44]; };
class S087160d8 {
public:
    S087160d8 &operator>>(int &v) __asm__("FUN_08062310");
    S087160d8 &operator>>(E087160d8 &v) __asm__("FUN_085ce8ec");
};
struct L087160d8 {
    int m_count;
    int m_capacity;
    E087160d8 *m_data;
    E087160d8 m_default;
    void resize(int n) __asm__("FUN_08716008");
};
S087160d8 &fn087160d8(L087160d8 &l, S087160d8 &s) __asm__("FUN_087160d8");
S087160d8 &fn087160d8(L087160d8 &l, S087160d8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0871621c { char m[124]; };
class S0871621c {
public:
    S0871621c &operator>>(int &v) __asm__("FUN_08062310");
    S0871621c &operator>>(E0871621c &v) __asm__("FUN_0907847c");
};
struct L0871621c {
    int m_count;
    int m_capacity;
    E0871621c *m_data;
    E0871621c m_default;
    void resize(int n) __asm__("FUN_0871614c");
};
S0871621c &fn0871621c(L0871621c &l, S0871621c &s) __asm__("FUN_0871621c");
S0871621c &fn0871621c(L0871621c &l, S0871621c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08716360 { char m[24]; };
class S08716360 {
public:
    S08716360 &operator>>(int &v) __asm__("FUN_08062310");
    S08716360 &operator>>(E08716360 &v) __asm__("FUN_090780b4");
};
struct L08716360 {
    int m_count;
    int m_capacity;
    E08716360 *m_data;
    E08716360 m_default;
    void resize(int n) __asm__("FUN_08716290");
};
S08716360 &fn08716360(L08716360 &l, S08716360 &s) __asm__("FUN_08716360");
S08716360 &fn08716360(L08716360 &l, S08716360 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

