/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E08783994 { char m[104]; };
class S08783994 {
public:
    S08783994 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08783994 &operator<<(const E08783994 &v) __asm__("FUN_0879e828");
};
struct L08783994 {
    int m_count;
    int m_capacity;
    E08783994 *m_data;
    E08783994 m_default;
};
S08783994 &fn08783994(const L08783994 &l, S08783994 &s) __asm__("FUN_08783994");
S08783994 &fn08783994(const L08783994 &l, S08783994 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0879e7c0 { char m[28]; };
class S0879e7c0 {
public:
    S0879e7c0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0879e7c0 &operator<<(const E0879e7c0 &v) __asm__("FUN_09077978");
};
struct L0879e7c0 {
    int m_count;
    int m_capacity;
    E0879e7c0 *m_data;
    E0879e7c0 m_default;
};
S0879e7c0 &fn0879e7c0(const L0879e7c0 &l, S0879e7c0 &s) __asm__("FUN_0879e7c0");
S0879e7c0 &fn0879e7c0(const L0879e7c0 &l, S0879e7c0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08783e64 { char m[104]; };
class S08783e64 {
public:
    S08783e64 &operator>>(int &v) __asm__("FUN_08062310");
    S08783e64 &operator>>(E08783e64 &v) __asm__("FUN_0879e940");
};
struct L08783e64 {
    int m_count;
    int m_capacity;
    E08783e64 *m_data;
    E08783e64 m_default;
    void resize(int n) __asm__("FUN_08783d94");
};
S08783e64 &fn08783e64(L08783e64 &l, S08783e64 &s) __asm__("FUN_08783e64");
S08783e64 &fn08783e64(L08783e64 &l, S08783e64 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0879e8cc { char m[28]; };
class S0879e8cc {
public:
    S0879e8cc &operator>>(int &v) __asm__("FUN_08062310");
    S0879e8cc &operator>>(E0879e8cc &v) __asm__("FUN_090779dc");
};
struct L0879e8cc {
    int m_count;
    int m_capacity;
    E0879e8cc *m_data;
    E0879e8cc m_default;
    void resize(int n) __asm__("FUN_08778090");
};
S0879e8cc &fn0879e8cc(L0879e8cc &l, S0879e8cc &s) __asm__("FUN_0879e8cc");
S0879e8cc &fn0879e8cc(L0879e8cc &l, S0879e8cc &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

