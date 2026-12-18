/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E0808c4d8 { char m[1]; };
class S0808c4d8 {
public:
    S0808c4d8 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0808c4d8 &operator<<(const E0808c4d8 &v) __asm__("FUN_0805e97e");
};
struct L0808c4d8 {
    int m_count;
    int m_capacity;
    E0808c4d8 *m_data;
    E0808c4d8 m_default;
};
S0808c4d8 &fn0808c4d8(const L0808c4d8 &l, S0808c4d8 &s) __asm__("FUN_0808c4d8");
S0808c4d8 &fn0808c4d8(const L0808c4d8 &l, S0808c4d8 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0808c5b4 { char m[1]; };
class S0808c5b4 {
public:
    S0808c5b4 &operator>>(int &v) __asm__("FUN_08062310");
    S0808c5b4 &operator>>(E0808c5b4 &v) __asm__("FUN_0805e960");
};
struct L0808c5b4 {
    int m_count;
    int m_capacity;
    E0808c5b4 *m_data;
    E0808c5b4 m_default;
    void resize(int n) __asm__("FUN_080667d0");
};
S0808c5b4 &fn0808c5b4(L0808c5b4 &l, S0808c5b4 &s) __asm__("FUN_0808c5b4");
S0808c5b4 &fn0808c5b4(L0808c5b4 &l, S0808c5b4 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

