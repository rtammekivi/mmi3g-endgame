/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E0871cb34 { char m[20]; };
class S0871cb34 {
public:
    S0871cb34 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0871cb34 &operator<<(const E0871cb34 &v) __asm__("FUN_0907a800");
};
struct L0871cb34 {
    int m_count;
    int m_capacity;
    E0871cb34 *m_data;
    E0871cb34 m_default;
};
S0871cb34 &fn0871cb34(const L0871cb34 &l, S0871cb34 &s) __asm__("FUN_0871cb34");
S0871cb34 &fn0871cb34(const L0871cb34 &l, S0871cb34 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0871cc6c { char m[20]; };
class S0871cc6c {
public:
    S0871cc6c &operator>>(int &v) __asm__("FUN_08062310");
    S0871cc6c &operator>>(E0871cc6c &v) __asm__("FUN_0907a7a0");
};
struct L0871cc6c {
    int m_count;
    int m_capacity;
    E0871cc6c *m_data;
    E0871cc6c m_default;
    void resize(int n) __asm__("FUN_0871cb9c");
};
S0871cc6c &fn0871cc6c(L0871cc6c &l, S0871cc6c &s) __asm__("FUN_0871cc6c");
S0871cc6c &fn0871cc6c(L0871cc6c &l, S0871cc6c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0871cce0 { char m[12]; };
class S0871cce0 {
public:
    S0871cce0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0871cce0 &operator<<(const E0871cce0 &v) __asm__("FUN_0907a968");
};
struct L0871cce0 {
    int m_count;
    int m_capacity;
    E0871cce0 *m_data;
    E0871cce0 m_default;
};
S0871cce0 &fn0871cce0(const L0871cce0 &l, S0871cce0 &s) __asm__("FUN_0871cce0");
S0871cce0 &fn0871cce0(const L0871cce0 &l, S0871cce0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0871cf28 { char m[12]; };
class S0871cf28 {
public:
    S0871cf28 &operator>>(int &v) __asm__("FUN_08062310");
    S0871cf28 &operator>>(E0871cf28 &v) __asm__("FUN_0907a928");
};
struct L0871cf28 {
    int m_count;
    int m_capacity;
    E0871cf28 *m_data;
    E0871cf28 m_default;
    void resize(int n) __asm__("FUN_0871ce58");
};
S0871cf28 &fn0871cf28(L0871cf28 &l, S0871cf28 &s) __asm__("FUN_0871cf28");
S0871cf28 &fn0871cf28(L0871cf28 &l, S0871cf28 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E087278a8 { char m[8]; };
class S087278a8 {
public:
    S087278a8 &operator>>(int &v) __asm__("FUN_08062310");
    S087278a8 &operator>>(E087278a8 &v) __asm__("FUN_0907b4e0");
};
struct L087278a8 {
    int m_count;
    int m_capacity;
    E087278a8 *m_data;
    E087278a8 m_default;
    void resize(int n) __asm__("FUN_087277dc");
};
S087278a8 &fn087278a8(L087278a8 &l, S087278a8 &s) __asm__("FUN_087278a8");
S087278a8 &fn087278a8(L087278a8 &l, S087278a8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0872d880 { char m[8]; };
class S0872d880 {
public:
    S0872d880 &operator>>(int &v) __asm__("FUN_08062310");
    S0872d880 &operator>>(E0872d880 &v) __asm__("FUN_0907b5fc");
};
struct L0872d880 {
    int m_count;
    int m_capacity;
    E0872d880 *m_data;
    E0872d880 m_default;
    void resize(int n) __asm__("FUN_0872d7b4");
};
S0872d880 &fn0872d880(L0872d880 &l, S0872d880 &s) __asm__("FUN_0872d880");
S0872d880 &fn0872d880(L0872d880 &l, S0872d880 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0872f6a4 { char m[24]; };
class S0872f6a4 {
public:
    S0872f6a4 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0872f6a4 &operator<<(const E0872f6a4 &v) __asm__("FUN_0872f574");
};
struct L0872f6a4 {
    int m_count;
    int m_capacity;
    E0872f6a4 *m_data;
    E0872f6a4 m_default;
};
S0872f6a4 &fn0872f6a4(const L0872f6a4 &l, S0872f6a4 &s) __asm__("FUN_0872f6a4");
S0872f6a4 &fn0872f6a4(const L0872f6a4 &l, S0872f6a4 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0872f94c { char m[56]; };
class S0872f94c {
public:
    S0872f94c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0872f94c &operator<<(const E0872f94c &v) __asm__("FUN_0872f70c");
};
struct L0872f94c {
    int m_count;
    int m_capacity;
    E0872f94c *m_data;
    E0872f94c m_default;
};
S0872f94c &fn0872f94c(const L0872f94c &l, S0872f94c &s) __asm__("FUN_0872f94c");
S0872f94c &fn0872f94c(const L0872f94c &l, S0872f94c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0872ff88 { char m[24]; };
class S0872ff88 {
public:
    S0872ff88 &operator>>(int &v) __asm__("FUN_08062310");
    S0872ff88 &operator>>(E0872ff88 &v) __asm__("FUN_0872f5d0");
};
struct L0872ff88 {
    int m_count;
    int m_capacity;
    E0872ff88 *m_data;
    E0872ff88 m_default;
    void resize(int n) __asm__("FUN_0872feb8");
};
S0872ff88 &fn0872ff88(L0872ff88 &l, S0872ff88 &s) __asm__("FUN_0872ff88");
S0872ff88 &fn0872ff88(L0872ff88 &l, S0872ff88 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08730060 { char m[56]; };
class S08730060 {
public:
    S08730060 &operator>>(int &v) __asm__("FUN_08062310");
    S08730060 &operator>>(E08730060 &v) __asm__("FUN_0872fffc");
};
struct L08730060 {
    int m_count;
    int m_capacity;
    E08730060 *m_data;
    E08730060 m_default;
    void resize(int n) __asm__("FUN_0872fc68");
};
S08730060 &fn08730060(L08730060 &l, S08730060 &s) __asm__("FUN_08730060");
S08730060 &fn08730060(L08730060 &l, S08730060 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08734554 { char m[32]; };
class S08734554 {
public:
    S08734554 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08734554 &operator<<(const E08734554 &v) __asm__("FUN_0907b9fc");
};
struct L08734554 {
    int m_count;
    int m_capacity;
    E08734554 *m_data;
    E08734554 m_default;
};
S08734554 &fn08734554(const L08734554 &l, S08734554 &s) __asm__("FUN_08734554");
S08734554 &fn08734554(const L08734554 &l, S08734554 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E087345bc { char m[8]; };
class S087345bc {
public:
    S087345bc &operator<<(const int &v) __asm__("FUN_0806232e");
    S087345bc &operator<<(const E087345bc &v) __asm__("FUN_0907bc70");
};
struct L087345bc {
    int m_count;
    int m_capacity;
    E087345bc *m_data;
    E087345bc m_default;
};
S087345bc &fn087345bc(const L087345bc &l, S087345bc &s) __asm__("FUN_087345bc");
S087345bc &fn087345bc(const L087345bc &l, S087345bc &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08734624 { char m[12]; };
class S08734624 {
public:
    S08734624 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08734624 &operator<<(const E08734624 &v) __asm__("FUN_0907bb7c");
};
struct L08734624 {
    int m_count;
    int m_capacity;
    E08734624 *m_data;
    E08734624 m_default;
};
S08734624 &fn08734624(const L08734624 &l, S08734624 &s) __asm__("FUN_08734624");
S08734624 &fn08734624(const L08734624 &l, S08734624 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0873468c { char m[8]; };
class S0873468c {
public:
    S0873468c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0873468c &operator<<(const E0873468c &v) __asm__("FUN_0907bd24");
};
struct L0873468c {
    int m_count;
    int m_capacity;
    E0873468c *m_data;
    E0873468c m_default;
};
S0873468c &fn0873468c(const L0873468c &l, S0873468c &s) __asm__("FUN_0873468c");
S0873468c &fn0873468c(const L0873468c &l, S0873468c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E087346f4 { char m[16]; };
class S087346f4 {
public:
    S087346f4 &operator<<(const int &v) __asm__("FUN_0806232e");
    S087346f4 &operator<<(const E087346f4 &v) __asm__("FUN_0907bf94");
};
struct L087346f4 {
    int m_count;
    int m_capacity;
    E087346f4 *m_data;
    E087346f4 m_default;
};
S087346f4 &fn087346f4(const L087346f4 &l, S087346f4 &s) __asm__("FUN_087346f4");
S087346f4 &fn087346f4(const L087346f4 &l, S087346f4 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0873475c { char m[12]; };
class S0873475c {
public:
    S0873475c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0873475c &operator<<(const E0873475c &v) __asm__("FUN_0907c1d0");
};
struct L0873475c {
    int m_count;
    int m_capacity;
    E0873475c *m_data;
    E0873475c m_default;
};
S0873475c &fn0873475c(const L0873475c &l, S0873475c &s) __asm__("FUN_0873475c");
S0873475c &fn0873475c(const L0873475c &l, S0873475c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08734ad8 { char m[32]; };
class S08734ad8 {
public:
    S08734ad8 &operator>>(int &v) __asm__("FUN_08062310");
    S08734ad8 &operator>>(E08734ad8 &v) __asm__("FUN_0907ba80");
};
struct L08734ad8 {
    int m_count;
    int m_capacity;
    E08734ad8 *m_data;
    E08734ad8 m_default;
    void resize(int n) __asm__("FUN_08734a0c");
};
S08734ad8 &fn08734ad8(L08734ad8 &l, S08734ad8 &s) __asm__("FUN_08734ad8");
S08734ad8 &fn08734ad8(L08734ad8 &l, S08734ad8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08734bf0 { char m[8]; };
class S08734bf0 {
public:
    S08734bf0 &operator>>(int &v) __asm__("FUN_08062310");
    S08734bf0 &operator>>(E08734bf0 &v) __asm__("FUN_0907bca4");
};
struct L08734bf0 {
    int m_count;
    int m_capacity;
    E08734bf0 *m_data;
    E08734bf0 m_default;
    void resize(int n) __asm__("FUN_08734b4c");
};
S08734bf0 &fn08734bf0(L08734bf0 &l, S08734bf0 &s) __asm__("FUN_08734bf0");
S08734bf0 &fn08734bf0(L08734bf0 &l, S08734bf0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08734d34 { char m[12]; };
class S08734d34 {
public:
    S08734d34 &operator>>(int &v) __asm__("FUN_08062310");
    S08734d34 &operator>>(E08734d34 &v) __asm__("FUN_0907bbbc");
};
struct L08734d34 {
    int m_count;
    int m_capacity;
    E08734d34 *m_data;
    E08734d34 m_default;
    void resize(int n) __asm__("FUN_08734c64");
};
S08734d34 &fn08734d34(L08734d34 &l, S08734d34 &s) __asm__("FUN_08734d34");
S08734d34 &fn08734d34(L08734d34 &l, S08734d34 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08734e4c { char m[8]; };
class S08734e4c {
public:
    S08734e4c &operator>>(int &v) __asm__("FUN_08062310");
    S08734e4c &operator>>(E08734e4c &v) __asm__("FUN_0907bd58");
};
struct L08734e4c {
    int m_count;
    int m_capacity;
    E08734e4c *m_data;
    E08734e4c m_default;
    void resize(int n) __asm__("FUN_08734da8");
};
S08734e4c &fn08734e4c(L08734e4c &l, S08734e4c &s) __asm__("FUN_08734e4c");
S08734e4c &fn08734e4c(L08734e4c &l, S08734e4c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08734f90 { char m[16]; };
class S08734f90 {
public:
    S08734f90 &operator>>(int &v) __asm__("FUN_08062310");
    S08734f90 &operator>>(E08734f90 &v) __asm__("FUN_0907bff8");
};
struct L08734f90 {
    int m_count;
    int m_capacity;
    E08734f90 *m_data;
    E08734f90 m_default;
    void resize(int n) __asm__("FUN_08734ec0");
};
S08734f90 &fn08734f90(L08734f90 &l, S08734f90 &s) __asm__("FUN_08734f90");
S08734f90 &fn08734f90(L08734f90 &l, S08734f90 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E087350a4 { char m[12]; };
class S087350a4 {
public:
    S087350a4 &operator>>(int &v) __asm__("FUN_08062310");
    S087350a4 &operator>>(E087350a4 &v) __asm__("FUN_0907c210");
};
struct L087350a4 {
    int m_count;
    int m_capacity;
    E087350a4 *m_data;
    E087350a4 m_default;
    void resize(int n) __asm__("FUN_08735004");
};
S087350a4 &fn087350a4(L087350a4 &l, S087350a4 &s) __asm__("FUN_087350a4");
S087350a4 &fn087350a4(L087350a4 &l, S087350a4 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08735bc4 { char m[16]; };
class S08735bc4 {
public:
    S08735bc4 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08735bc4 &operator<<(const E08735bc4 &v) __asm__("FUN_0907be2c");
};
struct L08735bc4 {
    int m_count;
    int m_capacity;
    E08735bc4 *m_data;
    E08735bc4 m_default;
};
S08735bc4 &fn08735bc4(const L08735bc4 &l, S08735bc4 &s) __asm__("FUN_08735bc4");
S08735bc4 &fn08735bc4(const L08735bc4 &l, S08735bc4 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08735c2c { char m[16]; };
class S08735c2c {
public:
    S08735c2c &operator<<(const int &v) __asm__("FUN_0806232e");
    S08735c2c &operator<<(const E08735c2c &v) __asm__("FUN_0907c0dc");
};
struct L08735c2c {
    int m_count;
    int m_capacity;
    E08735c2c *m_data;
    E08735c2c m_default;
};
S08735c2c &fn08735c2c(const L08735c2c &l, S08735c2c &s) __asm__("FUN_08735c2c");
S08735c2c &fn08735c2c(const L08735c2c &l, S08735c2c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08735ed0 { char m[16]; };
class S08735ed0 {
public:
    S08735ed0 &operator>>(int &v) __asm__("FUN_08062310");
    S08735ed0 &operator>>(E08735ed0 &v) __asm__("FUN_0907be90");
};
struct L08735ed0 {
    int m_count;
    int m_capacity;
    E08735ed0 *m_data;
    E08735ed0 m_default;
    void resize(int n) __asm__("FUN_08735e00");
};
S08735ed0 &fn08735ed0(L08735ed0 &l, S08735ed0 &s) __asm__("FUN_08735ed0");
S08735ed0 &fn08735ed0(L08735ed0 &l, S08735ed0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08736014 { char m[16]; };
class S08736014 {
public:
    S08736014 &operator>>(int &v) __asm__("FUN_08062310");
    S08736014 &operator>>(E08736014 &v) __asm__("FUN_0907c12c");
};
struct L08736014 {
    int m_count;
    int m_capacity;
    E08736014 *m_data;
    E08736014 m_default;
    void resize(int n) __asm__("FUN_08735f44");
};
S08736014 &fn08736014(L08736014 &l, S08736014 &s) __asm__("FUN_08736014");
S08736014 &fn08736014(L08736014 &l, S08736014 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

