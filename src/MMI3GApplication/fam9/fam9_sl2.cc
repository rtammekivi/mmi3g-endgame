/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E08448210 { char m[48]; };
class S08448210 {
public:
    S08448210 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08448210 &operator<<(const E08448210 &v) __asm__("FUN_08f6cdf8");
};
struct L08448210 {
    int m_count;
    int m_capacity;
    E08448210 *m_data;
    E08448210 m_default;
};
S08448210 &fn08448210(const L08448210 &l, S08448210 &s) __asm__("FUN_08448210");
S08448210 &fn08448210(const L08448210 &l, S08448210 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08454e14 { char m[44]; };
class S08454e14 {
public:
    S08454e14 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08454e14 &operator<<(const E08454e14 &v) __asm__("FUN_08f761d4");
};
struct L08454e14 {
    int m_count;
    int m_capacity;
    E08454e14 *m_data;
    E08454e14 m_default;
};
S08454e14 &fn08454e14(const L08454e14 &l, S08454e14 &s) __asm__("FUN_08454e14");
S08454e14 &fn08454e14(const L08454e14 &l, S08454e14 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08459efc { char m[24]; };
class S08459efc {
public:
    S08459efc &operator<<(const int &v) __asm__("FUN_0806232e");
    S08459efc &operator<<(const E08459efc &v) __asm__("FUN_08459c3e");
};
struct L08459efc {
    int m_count;
    int m_capacity;
    E08459efc *m_data;
    E08459efc m_default;
};
S08459efc &fn08459efc(const L08459efc &l, S08459efc &s) __asm__("FUN_08459efc");
S08459efc &fn08459efc(const L08459efc &l, S08459efc &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08459f64 { char m[12]; };
class S08459f64 {
public:
    S08459f64 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08459f64 &operator<<(const E08459f64 &v) __asm__("FUN_08459c02");
};
struct L08459f64 {
    int m_count;
    int m_capacity;
    E08459f64 *m_data;
    E08459f64 m_default;
};
S08459f64 &fn08459f64(const L08459f64 &l, S08459f64 &s) __asm__("FUN_08459f64");
S08459f64 &fn08459f64(const L08459f64 &l, S08459f64 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0845d9cc { char m[16]; };
class S0845d9cc {
public:
    S0845d9cc &operator<<(const int &v) __asm__("FUN_0806232e");
    S0845d9cc &operator<<(const E0845d9cc &v) __asm__("FUN_08f74390");
};
struct L0845d9cc {
    int m_count;
    int m_capacity;
    E0845d9cc *m_data;
    E0845d9cc m_default;
};
S0845d9cc &fn0845d9cc(const L0845d9cc &l, S0845d9cc &s) __asm__("FUN_0845d9cc");
S0845d9cc &fn0845d9cc(const L0845d9cc &l, S0845d9cc &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0845da34 { char m[36]; };
class S0845da34 {
public:
    S0845da34 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0845da34 &operator<<(const E0845da34 &v) __asm__("FUN_08f74724");
};
struct L0845da34 {
    int m_count;
    int m_capacity;
    E0845da34 *m_data;
    E0845da34 m_default;
};
S0845da34 &fn0845da34(const L0845da34 &l, S0845da34 &s) __asm__("FUN_0845da34");
S0845da34 &fn0845da34(const L0845da34 &l, S0845da34 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E084635c4 { char m[8]; };
class S084635c4 {
public:
    S084635c4 &operator<<(const int &v) __asm__("FUN_0806232e");
    S084635c4 &operator<<(const E084635c4 &v) __asm__("FUN_0810f3f6");
};
struct L084635c4 {
    int m_count;
    int m_capacity;
    E084635c4 *m_data;
    E084635c4 m_default;
};
S084635c4 &fn084635c4(const L084635c4 &l, S084635c4 &s) __asm__("FUN_084635c4");
S084635c4 &fn084635c4(const L084635c4 &l, S084635c4 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08463854 { char m[36]; };
class S08463854 {
public:
    S08463854 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08463854 &operator<<(const E08463854 &v) __asm__("FUN_08f76224");
};
struct L08463854 {
    int m_count;
    int m_capacity;
    E08463854 *m_data;
    E08463854 m_default;
};
S08463854 &fn08463854(const L08463854 &l, S08463854 &s) __asm__("FUN_08463854");
S08463854 &fn08463854(const L08463854 &l, S08463854 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08466c20 { char m[24]; };
class S08466c20 {
public:
    S08466c20 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08466c20 &operator<<(const E08466c20 &v) __asm__("FUN_08466ada");
};
struct L08466c20 {
    int m_count;
    int m_capacity;
    E08466c20 *m_data;
    E08466c20 m_default;
};
S08466c20 &fn08466c20(const L08466c20 &l, S08466c20 &s) __asm__("FUN_08466c20");
S08466c20 &fn08466c20(const L08466c20 &l, S08466c20 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0846920c { char m[20]; };
class S0846920c {
public:
    S0846920c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0846920c &operator<<(const E0846920c &v) __asm__("FUN_08467bb8");
};
struct L0846920c {
    int m_count;
    int m_capacity;
    E0846920c *m_data;
    E0846920c m_default;
};
S0846920c &fn0846920c(const L0846920c &l, S0846920c &s) __asm__("FUN_0846920c");
S0846920c &fn0846920c(const L0846920c &l, S0846920c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08469274 { char m[12]; };
class S08469274 {
public:
    S08469274 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08469274 &operator<<(const E08469274 &v) __asm__("FUN_08469b90");
};
struct L08469274 {
    int m_count;
    int m_capacity;
    E08469274 *m_data;
    E08469274 m_default;
};
S08469274 &fn08469274(const L08469274 &l, S08469274 &s) __asm__("FUN_08469274");
S08469274 &fn08469274(const L08469274 &l, S08469274 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0846a484 { char m[12]; };
class S0846a484 {
public:
    S0846a484 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0846a484 &operator<<(const E0846a484 &v) __asm__("FUN_0846a366");
};
struct L0846a484 {
    int m_count;
    int m_capacity;
    E0846a484 *m_data;
    E0846a484 m_default;
};
S0846a484 &fn0846a484(const L0846a484 &l, S0846a484 &s) __asm__("FUN_0846a484");
S0846a484 &fn0846a484(const L0846a484 &l, S0846a484 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E084794b0 { char m[16]; };
class S084794b0 {
public:
    S084794b0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S084794b0 &operator<<(const E084794b0 &v) __asm__("FUN_08473f6c");
};
struct L084794b0 {
    int m_count;
    int m_capacity;
    E084794b0 *m_data;
    E084794b0 m_default;
};
S084794b0 &fn084794b0(const L084794b0 &l, S084794b0 &s) __asm__("FUN_084794b0");
S084794b0 &fn084794b0(const L084794b0 &l, S084794b0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08479518 { char m[36]; };
class S08479518 {
public:
    S08479518 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08479518 &operator<<(const E08479518 &v) __asm__("FUN_08474340");
};
struct L08479518 {
    int m_count;
    int m_capacity;
    E08479518 *m_data;
    E08479518 m_default;
};
S08479518 &fn08479518(const L08479518 &l, S08479518 &s) __asm__("FUN_08479518");
S08479518 &fn08479518(const L08479518 &l, S08479518 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08479580 { char m[32]; };
class S08479580 {
public:
    S08479580 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08479580 &operator<<(const E08479580 &v) __asm__("FUN_08474680");
};
struct L08479580 {
    int m_count;
    int m_capacity;
    E08479580 *m_data;
    E08479580 m_default;
};
S08479580 &fn08479580(const L08479580 &l, S08479580 &s) __asm__("FUN_08479580");
S08479580 &fn08479580(const L08479580 &l, S08479580 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0847b5d0 { char m[3]; };
class S0847b5d0 {
public:
    S0847b5d0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0847b5d0 &operator<<(const E0847b5d0 &v) __asm__("FUN_0847a85c");
};
struct L0847b5d0 {
    int m_count;
    int m_capacity;
    E0847b5d0 *m_data;
    E0847b5d0 m_default;
};
S0847b5d0 &fn0847b5d0(const L0847b5d0 &l, S0847b5d0 &s) __asm__("FUN_0847b5d0");
S0847b5d0 &fn0847b5d0(const L0847b5d0 &l, S0847b5d0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0848b704 { char m[24]; };
class S0848b704 {
public:
    S0848b704 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0848b704 &operator<<(const E0848b704 &v) __asm__("FUN_08489260");
};
struct L0848b704 {
    int m_count;
    int m_capacity;
    E0848b704 *m_data;
    E0848b704 m_default;
};
S0848b704 &fn0848b704(const L0848b704 &l, S0848b704 &s) __asm__("FUN_0848b704");
S0848b704 &fn0848b704(const L0848b704 &l, S0848b704 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0848b7d0 { char m[8]; };
class S0848b7d0 {
public:
    S0848b7d0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0848b7d0 &operator<<(const E0848b7d0 &v) __asm__("FUN_084892c8");
};
struct L0848b7d0 {
    int m_count;
    int m_capacity;
    E0848b7d0 *m_data;
    E0848b7d0 m_default;
};
S0848b7d0 &fn0848b7d0(const L0848b7d0 &l, S0848b7d0 &s) __asm__("FUN_0848b7d0");
S0848b7d0 &fn0848b7d0(const L0848b7d0 &l, S0848b7d0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E084cb938 { char m[24]; };
class S084cb938 {
public:
    S084cb938 &operator<<(const int &v) __asm__("FUN_0806232e");
    S084cb938 &operator<<(const E084cb938 &v) __asm__("FUN_08f7bd04");
};
struct L084cb938 {
    int m_count;
    int m_capacity;
    E084cb938 *m_data;
    E084cb938 m_default;
};
S084cb938 &fn084cb938(const L084cb938 &l, S084cb938 &s) __asm__("FUN_084cb938");
S084cb938 &fn084cb938(const L084cb938 &l, S084cb938 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E084d9c90 { char m[20]; };
class S084d9c90 {
public:
    S084d9c90 &operator<<(const int &v) __asm__("FUN_0806232e");
    S084d9c90 &operator<<(const E084d9c90 &v) __asm__("FUN_08f7c220");
};
struct L084d9c90 {
    int m_count;
    int m_capacity;
    E084d9c90 *m_data;
    E084d9c90 m_default;
};
S084d9c90 &fn084d9c90(const L084d9c90 &l, S084d9c90 &s) __asm__("FUN_084d9c90");
S084d9c90 &fn084d9c90(const L084d9c90 &l, S084d9c90 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

