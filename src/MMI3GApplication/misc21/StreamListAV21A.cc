/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E08433768 { char m[12]; };
class S08433768 {
public:
    S08433768 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08433768 &operator<<(const E08433768 &v) __asm__("FUN_0847a968");
};
struct L08433768 {
    int m_count;
    int m_capacity;
    E08433768 *m_data;
    E08433768 m_default;
};
S08433768 &fn08433768(const L08433768 &l, S08433768 &s) __asm__("FUN_08433768");
S08433768 &fn08433768(const L08433768 &l, S08433768 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

