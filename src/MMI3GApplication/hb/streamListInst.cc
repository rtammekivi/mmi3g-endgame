/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E08344a48 { char m[20]; };
class S08344a48 {
public:
    S08344a48 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08344a48 &operator<<(const E08344a48 &v) __asm__("FUN_08340ac0");
};
struct L08344a48 {
    int m_count;
    int m_capacity;
    E08344a48 *m_data;
    E08344a48 m_default;
};
S08344a48 &fn08344a48(const L08344a48 &l, S08344a48 &s) __asm__("FUN_08344a48");
S08344a48 &fn08344a48(const L08344a48 &l, S08344a48 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08340040 { char m[8]; };
class S08340040 {
public:
    S08340040 &operator>>(int &v) __asm__("FUN_08062310");
    S08340040 &operator>>(E08340040 &v) __asm__("FUN_0833fa84");
};
struct L08340040 {
    int m_count;
    int m_capacity;
    E08340040 *m_data;
    E08340040 m_default;
    void resize(int n) __asm__("FUN_0833ff74");
};
S08340040 &fn08340040(L08340040 &l, S08340040 &s) __asm__("FUN_08340040");
S08340040 &fn08340040(L08340040 &l, S08340040 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08341558 { char m[8]; };
class S08341558 {
public:
    S08341558 &operator>>(int &v) __asm__("FUN_08062310");
    S08341558 &operator>>(E08341558 &v) __asm__("FUN_08340db8");
};
struct L08341558 {
    int m_count;
    int m_capacity;
    E08341558 *m_data;
    E08341558 m_default;
    void resize(int n) __asm__("FUN_08341488");
};
S08341558 &fn08341558(L08341558 &l, S08341558 &s) __asm__("FUN_08341558");
S08341558 &fn08341558(L08341558 &l, S08341558 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08341254 { char m[8]; };
class S08341254 {
public:
    S08341254 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08341254 &operator<<(const E08341254 &v) __asm__("FUN_08340df4");
};
struct L08341254 {
    int m_count;
    int m_capacity;
    E08341254 *m_data;
    E08341254 m_default;
};
S08341254 &fn08341254(const L08341254 &l, S08341254 &s) __asm__("FUN_08341254");
S08341254 &fn08341254(const L08341254 &l, S08341254 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E083449b0 { char m[20]; };
class S083449b0 {
public:
    S083449b0 &operator>>(int &v) __asm__("FUN_08062310");
    S083449b0 &operator>>(E083449b0 &v) __asm__("FUN_08340a68");
};
struct L083449b0 {
    int m_count;
    int m_capacity;
    E083449b0 *m_data;
    E083449b0 m_default;
    void resize(int n) __asm__("FUN_08343d38");
};
S083449b0 &fn083449b0(L083449b0 &l, S083449b0 &s) __asm__("FUN_083449b0");
S083449b0 &fn083449b0(L083449b0 &l, S083449b0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E08391eb0 { char m[16]; };
class S08391eb0 {
public:
    S08391eb0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S08391eb0 &operator<<(const E08391eb0 &v) __asm__("FUN_08391cd6");
};
struct L08391eb0 {
    int m_count;
    int m_capacity;
    E08391eb0 *m_data;
    E08391eb0 m_default;
};
S08391eb0 &fn08391eb0(const L08391eb0 &l, S08391eb0 &s) __asm__("FUN_08391eb0");
S08391eb0 &fn08391eb0(const L08391eb0 &l, S08391eb0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E08392280 { char m[16]; };
class S08392280 {
public:
    S08392280 &operator>>(int &v) __asm__("FUN_08062310");
    S08392280 &operator>>(E08392280 &v) __asm__("FUN_08391cb8");
};
struct L08392280 {
    int m_count;
    int m_capacity;
    E08392280 *m_data;
    E08392280 m_default;
    void resize(int n) __asm__("FUN_0839220c");
};
S08392280 &fn08392280(L08392280 &l, S08392280 &s) __asm__("FUN_08392280");
S08392280 &fn08392280(L08392280 &l, S08392280 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E089bed2c { char m[8]; };
class S089bed2c {
public:
    S089bed2c &operator<<(const int &v) __asm__("FUN_0806232e");
    S089bed2c &operator<<(const E089bed2c &v) __asm__("FUN_089c1980");
};
struct L089bed2c {
    int m_count;
    int m_capacity;
    E089bed2c *m_data;
    E089bed2c m_default;
};
S089bed2c &fn089bed2c(const L089bed2c &l, S089bed2c &s) __asm__("FUN_089bed2c");
S089bed2c &fn089bed2c(const L089bed2c &l, S089bed2c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E089bed94 { char m[60]; };
class S089bed94 {
public:
    S089bed94 &operator<<(const int &v) __asm__("FUN_0806232e");
    S089bed94 &operator<<(const E089bed94 &v) __asm__("FUN_089c1d9c");
};
struct L089bed94 {
    int m_count;
    int m_capacity;
    E089bed94 *m_data;
    E089bed94 m_default;
};
S089bed94 &fn089bed94(const L089bed94 &l, S089bed94 &s) __asm__("FUN_089bed94");
S089bed94 &fn089bed94(const L089bed94 &l, S089bed94 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E089beffc { char m[8]; };
class S089beffc {
public:
    S089beffc &operator>>(int &v) __asm__("FUN_08062310");
    S089beffc &operator>>(E089beffc &v) __asm__("FUN_089c194c");
};
struct L089beffc {
    int m_count;
    int m_capacity;
    E089beffc *m_data;
    E089beffc m_default;
    void resize(int n) __asm__("FUN_089bef30");
};
S089beffc &fn089beffc(L089beffc &l, S089beffc &s) __asm__("FUN_089beffc");
S089beffc &fn089beffc(L089beffc &l, S089beffc &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E089bf140 { char m[60]; };
class S089bf140 {
public:
    S089bf140 &operator>>(int &v) __asm__("FUN_08062310");
    S089bf140 &operator>>(E089bf140 &v) __asm__("FUN_089c1cbc");
};
struct L089bf140 {
    int m_count;
    int m_capacity;
    E089bf140 *m_data;
    E089bf140 m_default;
    void resize(int n) __asm__("FUN_089bf070");
};
S089bf140 &fn089bf140(L089bf140 &l, S089bf140 &s) __asm__("FUN_089bf140");
S089bf140 &fn089bf140(L089bf140 &l, S089bf140 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E09077ed4 { char m[8]; };
class S09077ed4 {
public:
    S09077ed4 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09077ed4 &operator<<(const E09077ed4 &v) __asm__("FUN_09077d98");
};
struct L09077ed4 {
    int m_count;
    int m_capacity;
    E09077ed4 *m_data;
    E09077ed4 m_default;
};
S09077ed4 &fn09077ed4(const L09077ed4 &l, S09077ed4 &s) __asm__("FUN_09077ed4");
S09077ed4 &fn09077ed4(const L09077ed4 &l, S09077ed4 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E09078408 { char m[104]; };
class S09078408 {
public:
    S09078408 &operator>>(int &v) __asm__("FUN_08062310");
    S09078408 &operator>>(E09078408 &v) __asm__("FUN_085d01d0");
};
struct L09078408 {
    int m_count;
    int m_capacity;
    E09078408 *m_data;
    E09078408 m_default;
    void resize(int n) __asm__("FUN_0856afc0");
};
S09078408 &fn09078408(L09078408 &l, S09078408 &s) __asm__("FUN_09078408");
S09078408 &fn09078408(L09078408 &l, S09078408 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E09078040 { char m[8]; };
class S09078040 {
public:
    S09078040 &operator>>(int &v) __asm__("FUN_08062310");
    S09078040 &operator>>(E09078040 &v) __asm__("FUN_09077dcc");
};
struct L09078040 {
    int m_count;
    int m_capacity;
    E09078040 *m_data;
    E09078040 m_default;
    void resize(int n) __asm__("FUN_09077f70");
};
S09078040 &fn09078040(L09078040 &l, S09078040 &s) __asm__("FUN_09078040");
S09078040 &fn09078040(L09078040 &l, S09078040 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E090784f8 { char m[60]; };
class S090784f8 {
public:
    S090784f8 &operator<<(const int &v) __asm__("FUN_0806232e");
    S090784f8 &operator<<(const E090784f8 &v) __asm__("FUN_085cec98");
};
struct L090784f8 {
    int m_count;
    int m_capacity;
    E090784f8 *m_data;
    E090784f8 m_default;
};
S090784f8 &fn090784f8(const L090784f8 &l, S090784f8 &s) __asm__("FUN_090784f8");
S090784f8 &fn090784f8(const L090784f8 &l, S090784f8 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E09078360 { char m[104]; };
class S09078360 {
public:
    S09078360 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09078360 &operator<<(const E09078360 &v) __asm__("FUN_085d010c");
};
struct L09078360 {
    int m_count;
    int m_capacity;
    E09078360 *m_data;
    E09078360 m_default;
};
S09078360 &fn09078360(const L09078360 &l, S09078360 &s) __asm__("FUN_09078360");
S09078360 &fn09078360(const L09078360 &l, S09078360 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E090785a4 { char m[60]; };
class S090785a4 {
public:
    S090785a4 &operator>>(int &v) __asm__("FUN_08062310");
    S090785a4 &operator>>(E090785a4 &v) __asm__("FUN_085ced4c");
};
struct L090785a4 {
    int m_count;
    int m_capacity;
    E090785a4 *m_data;
    E090785a4 m_default;
    void resize(int n) __asm__("FUN_085ce150");
};
S090785a4 &fn090785a4(L090785a4 &l, S090785a4 &s) __asm__("FUN_090785a4");
S090785a4 &fn090785a4(L090785a4 &l, S090785a4 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E09127338 { char m[8]; };
class S09127338 {
public:
    S09127338 &operator>>(int &v) __asm__("FUN_08062310");
    S09127338 &operator>>(E09127338 &v) __asm__("FUN_08158a54");
};
struct L09127338 {
    int m_count;
    int m_capacity;
    E09127338 *m_data;
    E09127338 m_default;
    void resize(int n) __asm__("FUN_087d1c38");
};
S09127338 &fn09127338(L09127338 &l, S09127338 &s) __asm__("FUN_09127338");
S09127338 &fn09127338(L09127338 &l, S09127338 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E09127268 { char m[8]; };
class S09127268 {
public:
    S09127268 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09127268 &operator<<(const E09127268 &v) __asm__("FUN_08158a72");
};
struct L09127268 {
    int m_count;
    int m_capacity;
    E09127268 *m_data;
    E09127268 m_default;
};
S09127268 &fn09127268(const L09127268 &l, S09127268 &s) __asm__("FUN_09127268");
S09127268 &fn09127268(const L09127268 &l, S09127268 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E09127424 { char m[36]; };
class S09127424 {
public:
    S09127424 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09127424 &operator<<(const E09127424 &v) __asm__("FUN_090731d8");
};
struct L09127424 {
    int m_count;
    int m_capacity;
    E09127424 *m_data;
    E09127424 m_default;
};
S09127424 &fn09127424(const L09127424 &l, S09127424 &s) __asm__("FUN_09127424");
S09127424 &fn09127424(const L09127424 &l, S09127424 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0912748c { char m[28]; };
class S0912748c {
public:
    S0912748c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0912748c &operator<<(const E0912748c &v) __asm__("FUN_09072fe8");
};
struct L0912748c {
    int m_count;
    int m_capacity;
    E0912748c *m_data;
    E0912748c m_default;
};
S0912748c &fn0912748c(const L0912748c &l, S0912748c &s) __asm__("FUN_0912748c");
S0912748c &fn0912748c(const L0912748c &l, S0912748c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0912765c { char m[36]; };
class S0912765c {
public:
    S0912765c &operator>>(int &v) __asm__("FUN_08062310");
    S0912765c &operator>>(E0912765c &v) __asm__("FUN_0907324c");
};
struct L0912765c {
    int m_count;
    int m_capacity;
    E0912765c *m_data;
    E0912765c m_default;
    void resize(int n) __asm__("FUN_0887fad8");
};
S0912765c &fn0912765c(L0912765c &l, S0912765c &s) __asm__("FUN_0912765c");
S0912765c &fn0912765c(L0912765c &l, S0912765c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091276d0 { char m[28]; };
class S091276d0 {
public:
    S091276d0 &operator>>(int &v) __asm__("FUN_08062310");
    S091276d0 &operator>>(E091276d0 &v) __asm__("FUN_09073050");
};
struct L091276d0 {
    int m_count;
    int m_capacity;
    E091276d0 *m_data;
    E091276d0 m_default;
    void resize(int n) __asm__("FUN_08887a14");
};
S091276d0 &fn091276d0(L091276d0 &l, S091276d0 &s) __asm__("FUN_091276d0");
S091276d0 &fn091276d0(L091276d0 &l, S091276d0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0912cdf4 { char m[20]; };
class S0912cdf4 {
public:
    S0912cdf4 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0912cdf4 &operator<<(const E0912cdf4 &v) __asm__("FUN_0912cc0e");
};
struct L0912cdf4 {
    int m_count;
    int m_capacity;
    E0912cdf4 *m_data;
    E0912cdf4 m_default;
};
S0912cdf4 &fn0912cdf4(const L0912cdf4 &l, S0912cdf4 &s) __asm__("FUN_0912cdf4");
S0912cdf4 &fn0912cdf4(const L0912cdf4 &l, S0912cdf4 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0912cfc4 { char m[20]; };
class S0912cfc4 {
public:
    S0912cfc4 &operator>>(int &v) __asm__("FUN_08062310");
    S0912cfc4 &operator>>(E0912cfc4 &v) __asm__("FUN_0912cbf0");
};
struct L0912cfc4 {
    int m_count;
    int m_capacity;
    E0912cfc4 *m_data;
    E0912cfc4 m_default;
    void resize(int n) __asm__("FUN_087e2f3c");
};
S0912cfc4 &fn0912cfc4(L0912cfc4 &l, S0912cfc4 &s) __asm__("FUN_0912cfc4");
S0912cfc4 &fn0912cfc4(L0912cfc4 &l, S0912cfc4 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091373fc { char m[24]; };
class S091373fc {
public:
    S091373fc &operator<<(const int &v) __asm__("FUN_0806232e");
    S091373fc &operator<<(const E091373fc &v) __asm__("FUN_090754f0");
};
struct L091373fc {
    int m_count;
    int m_capacity;
    E091373fc *m_data;
    E091373fc m_default;
};
S091373fc &fn091373fc(const L091373fc &l, S091373fc &s) __asm__("FUN_091373fc");
S091373fc &fn091373fc(const L091373fc &l, S091373fc &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E09137394 { char m[20]; };
class S09137394 {
public:
    S09137394 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09137394 &operator<<(const E09137394 &v) __asm__("FUN_090753b0");
};
struct L09137394 {
    int m_count;
    int m_capacity;
    E09137394 *m_data;
    E09137394 m_default;
};
S09137394 &fn09137394(const L09137394 &l, S09137394 &s) __asm__("FUN_09137394");
S09137394 &fn09137394(const L09137394 &l, S09137394 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0913771c { char m[24]; };
class S0913771c {
public:
    S0913771c &operator>>(int &v) __asm__("FUN_08062310");
    S0913771c &operator>>(E0913771c &v) __asm__("FUN_09075554");
};
struct L0913771c {
    int m_count;
    int m_capacity;
    E0913771c *m_data;
    E0913771c m_default;
    void resize(int n) __asm__("FUN_087fce78");
};
S0913771c &fn0913771c(L0913771c &l, S0913771c &s) __asm__("FUN_0913771c");
S0913771c &fn0913771c(L0913771c &l, S0913771c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091376a8 { char m[20]; };
class S091376a8 {
public:
    S091376a8 &operator>>(int &v) __asm__("FUN_08062310");
    S091376a8 &operator>>(E091376a8 &v) __asm__("FUN_09075404");
};
struct L091376a8 {
    int m_count;
    int m_capacity;
    E091376a8 *m_data;
    E091376a8 m_default;
    void resize(int n) __asm__("FUN_091375d8");
};
S091376a8 &fn091376a8(L091376a8 &l, S091376a8 &s) __asm__("FUN_091376a8");
S091376a8 &fn091376a8(L091376a8 &l, S091376a8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0913efe8 { char m[20]; };
class S0913efe8 {
public:
    S0913efe8 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0913efe8 &operator<<(const E0913efe8 &v) __asm__("FUN_09075840");
};
struct L0913efe8 {
    int m_count;
    int m_capacity;
    E0913efe8 *m_data;
    E0913efe8 m_default;
};
S0913efe8 &fn0913efe8(const L0913efe8 &l, S0913efe8 &s) __asm__("FUN_0913efe8");
S0913efe8 &fn0913efe8(const L0913efe8 &l, S0913efe8 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0913f140 { char m[20]; };
class S0913f140 {
public:
    S0913f140 &operator>>(int &v) __asm__("FUN_08062310");
    S0913f140 &operator>>(E0913f140 &v) __asm__("FUN_0907589c");
};
struct L0913f140 {
    int m_count;
    int m_capacity;
    E0913f140 *m_data;
    E0913f140 m_default;
    void resize(int n) __asm__("FUN_0882269c");
};
S0913f140 &fn0913f140(L0913f140 &l, S0913f140 &s) __asm__("FUN_0913f140");
S0913f140 &fn0913f140(L0913f140 &l, S0913f140 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E09143804 { char m[24]; };
class S09143804 {
public:
    S09143804 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09143804 &operator<<(const E09143804 &v) __asm__("FUN_09075a54");
};
struct L09143804 {
    int m_count;
    int m_capacity;
    E09143804 *m_data;
    E09143804 m_default;
};
S09143804 &fn09143804(const L09143804 &l, S09143804 &s) __asm__("FUN_09143804");
S09143804 &fn09143804(const L09143804 &l, S09143804 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0914392c { char m[24]; };
class S0914392c {
public:
    S0914392c &operator>>(int &v) __asm__("FUN_08062310");
    S0914392c &operator>>(E0914392c &v) __asm__("FUN_09075adc");
};
struct L0914392c {
    int m_count;
    int m_capacity;
    E0914392c *m_data;
    E0914392c m_default;
    void resize(int n) __asm__("FUN_089899d8");
};
S0914392c &fn0914392c(L0914392c &l, S0914392c &s) __asm__("FUN_0914392c");
S0914392c &fn0914392c(L0914392c &l, S0914392c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0916b934 { char m[16]; };
class S0916b934 {
public:
    S0916b934 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0916b934 &operator<<(const E0916b934 &v) __asm__("FUN_090760f4");
};
struct L0916b934 {
    int m_count;
    int m_capacity;
    E0916b934 *m_data;
    E0916b934 m_default;
};
S0916b934 &fn0916b934(const L0916b934 &l, S0916b934 &s) __asm__("FUN_0916b934");
S0916b934 &fn0916b934(const L0916b934 &l, S0916b934 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0916ba04 { char m[28]; };
class S0916ba04 {
public:
    S0916ba04 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0916ba04 &operator<<(const E0916ba04 &v) __asm__("FUN_0907627c");
};
struct L0916ba04 {
    int m_count;
    int m_capacity;
    E0916ba04 *m_data;
    E0916ba04 m_default;
};
S0916ba04 &fn0916ba04(const L0916ba04 &l, S0916ba04 &s) __asm__("FUN_0916ba04");
S0916ba04 &fn0916ba04(const L0916ba04 &l, S0916ba04 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0916ba6c { char m[8]; };
class S0916ba6c {
public:
    S0916ba6c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0916ba6c &operator<<(const E0916ba6c &v) __asm__("FUN_090767a4");
};
struct L0916ba6c {
    int m_count;
    int m_capacity;
    E0916ba6c *m_data;
    E0916ba6c m_default;
};
S0916ba6c &fn0916ba6c(const L0916ba6c &l, S0916ba6c &s) __asm__("FUN_0916ba6c");
S0916ba6c &fn0916ba6c(const L0916ba6c &l, S0916ba6c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0916b99c { char m[36]; };
class S0916b99c {
public:
    S0916b99c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0916b99c &operator<<(const E0916b99c &v) __asm__("FUN_09076c20");
};
struct L0916b99c {
    int m_count;
    int m_capacity;
    E0916b99c *m_data;
    E0916b99c m_default;
};
S0916b99c &fn0916b99c(const L0916b99c &l, S0916b99c &s) __asm__("FUN_0916b99c");
S0916b99c &fn0916b99c(const L0916b99c &l, S0916b99c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0916bb48 { char m[36]; };
class S0916bb48 {
public:
    S0916bb48 &operator>>(int &v) __asm__("FUN_08062310");
    S0916bb48 &operator>>(E0916bb48 &v) __asm__("FUN_09076ce8");
};
struct L0916bb48 {
    int m_count;
    int m_capacity;
    E0916bb48 *m_data;
    E0916bb48 m_default;
    void resize(int n) __asm__("FUN_088b5560");
};
S0916bb48 &fn0916bb48(L0916bb48 &l, S0916bb48 &s) __asm__("FUN_0916bb48");
S0916bb48 &fn0916bb48(L0916bb48 &l, S0916bb48 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0916bbbc { char m[28]; };
class S0916bbbc {
public:
    S0916bbbc &operator>>(int &v) __asm__("FUN_08062310");
    S0916bbbc &operator>>(E0916bbbc &v) __asm__("FUN_09076228");
};
struct L0916bbbc {
    int m_count;
    int m_capacity;
    E0916bbbc *m_data;
    E0916bbbc m_default;
    void resize(int n) __asm__("FUN_088b5fb4");
};
S0916bbbc &fn0916bbbc(L0916bbbc &l, S0916bbbc &s) __asm__("FUN_0916bbbc");
S0916bbbc &fn0916bbbc(L0916bbbc &l, S0916bbbc &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0916bad4 { char m[16]; };
class S0916bad4 {
public:
    S0916bad4 &operator>>(int &v) __asm__("FUN_08062310");
    S0916bad4 &operator>>(E0916bad4 &v) __asm__("FUN_090760d0");
};
struct L0916bad4 {
    int m_count;
    int m_capacity;
    E0916bad4 *m_data;
    E0916bad4 m_default;
    void resize(int n) __asm__("FUN_088b4c9c");
};
S0916bad4 &fn0916bad4(L0916bad4 &l, S0916bad4 &s) __asm__("FUN_0916bad4");
S0916bad4 &fn0916bad4(L0916bad4 &l, S0916bad4 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0916bf10 { char m[48]; };
class S0916bf10 {
public:
    S0916bf10 &operator>>(int &v) __asm__("FUN_08062310");
    S0916bf10 &operator>>(E0916bf10 &v) __asm__("FUN_090764b8");
};
struct L0916bf10 {
    int m_count;
    int m_capacity;
    E0916bf10 *m_data;
    E0916bf10 m_default;
    void resize(int n) __asm__("FUN_088b7258");
};
S0916bf10 &fn0916bf10(L0916bf10 &l, S0916bf10 &s) __asm__("FUN_0916bf10");
S0916bf10 &fn0916bf10(L0916bf10 &l, S0916bf10 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0916bca4 { char m[48]; };
class S0916bca4 {
public:
    S0916bca4 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0916bca4 &operator<<(const E0916bca4 &v) __asm__("FUN_09076544");
};
struct L0916bca4 {
    int m_count;
    int m_capacity;
    E0916bca4 *m_data;
    E0916bca4 m_default;
};
S0916bca4 &fn0916bca4(const L0916bca4 &l, S0916bca4 &s) __asm__("FUN_0916bca4");
S0916bca4 &fn0916bca4(const L0916bca4 &l, S0916bca4 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0916bc30 { char m[8]; };
class S0916bc30 {
public:
    S0916bc30 &operator>>(int &v) __asm__("FUN_08062310");
    S0916bc30 &operator>>(E0916bc30 &v) __asm__("FUN_09076770");
};
struct L0916bc30 {
    int m_count;
    int m_capacity;
    E0916bc30 *m_data;
    E0916bc30 m_default;
    void resize(int n) __asm__("FUN_088b96b4");
};
S0916bc30 &fn0916bc30(L0916bc30 &l, S0916bc30 &s) __asm__("FUN_0916bc30");
S0916bc30 &fn0916bc30(L0916bc30 &l, S0916bc30 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0916fed0 { char m[8]; };
class S0916fed0 {
public:
    S0916fed0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0916fed0 &operator<<(const E0916fed0 &v) __asm__("FUN_0916fc2e");
};
struct L0916fed0 {
    int m_count;
    int m_capacity;
    E0916fed0 *m_data;
    E0916fed0 m_default;
};
S0916fed0 &fn0916fed0(const L0916fed0 &l, S0916fed0 &s) __asm__("FUN_0916fed0");
S0916fed0 &fn0916fed0(const L0916fed0 &l, S0916fed0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0916ffa0 { char m[48]; };
class S0916ffa0 {
public:
    S0916ffa0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0916ffa0 &operator<<(const E0916ffa0 &v) __asm__("FUN_0916fca6");
};
struct L0916ffa0 {
    int m_count;
    int m_capacity;
    E0916ffa0 *m_data;
    E0916ffa0 m_default;
};
S0916ffa0 &fn0916ffa0(const L0916ffa0 &l, S0916ffa0 &s) __asm__("FUN_0916ffa0");
S0916ffa0 &fn0916ffa0(const L0916ffa0 &l, S0916ffa0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0916ff38 { char m[12]; };
class S0916ff38 {
public:
    S0916ff38 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0916ff38 &operator<<(const E0916ff38 &v) __asm__("FUN_0916fc6a");
};
struct L0916ff38 {
    int m_count;
    int m_capacity;
    E0916ff38 *m_data;
    E0916ff38 m_default;
};
S0916ff38 &fn0916ff38(const L0916ff38 &l, S0916ff38 &s) __asm__("FUN_0916ff38");
S0916ff38 &fn0916ff38(const L0916ff38 &l, S0916ff38 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E09170008 { char m[8]; };
class S09170008 {
public:
    S09170008 &operator>>(int &v) __asm__("FUN_08062310");
    S09170008 &operator>>(E09170008 &v) __asm__("FUN_0916fc10");
};
struct L09170008 {
    int m_count;
    int m_capacity;
    E09170008 *m_data;
    E09170008 m_default;
    void resize(int n) __asm__("FUN_088b8e94");
};
S09170008 &fn09170008(L09170008 &l, S09170008 &s) __asm__("FUN_09170008");
S09170008 &fn09170008(L09170008 &l, S09170008 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0917007c { char m[12]; };
class S0917007c {
public:
    S0917007c &operator>>(int &v) __asm__("FUN_08062310");
    S0917007c &operator>>(E0917007c &v) __asm__("FUN_0916fc4c");
};
struct L0917007c {
    int m_count;
    int m_capacity;
    E0917007c *m_data;
    E0917007c m_default;
    void resize(int n) __asm__("FUN_088b9288");
};
S0917007c &fn0917007c(L0917007c &l, S0917007c &s) __asm__("FUN_0917007c");
S0917007c &fn0917007c(L0917007c &l, S0917007c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091700f0 { char m[48]; };
class S091700f0 {
public:
    S091700f0 &operator>>(int &v) __asm__("FUN_08062310");
    S091700f0 &operator>>(E091700f0 &v) __asm__("FUN_0916fc88");
};
struct L091700f0 {
    int m_count;
    int m_capacity;
    E091700f0 *m_data;
    E091700f0 m_default;
    void resize(int n) __asm__("FUN_088b6da0");
};
S091700f0 &fn091700f0(L091700f0 &l, S091700f0 &s) __asm__("FUN_091700f0");
S091700f0 &fn091700f0(L091700f0 &l, S091700f0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0917036c { char m[12]; };
class S0917036c {
public:
    S0917036c &operator>>(int &v) __asm__("FUN_08062310");
    S0917036c &operator>>(E0917036c &v) __asm__("FUN_09076fdc");
};
struct L0917036c {
    int m_count;
    int m_capacity;
    E0917036c *m_data;
    E0917036c m_default;
    void resize(int n) __asm__("FUN_088b6808");
};
S0917036c &fn0917036c(L0917036c &l, S0917036c &s) __asm__("FUN_0917036c");
S0917036c &fn0917036c(L0917036c &l, S0917036c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E09170164 { char m[12]; };
class S09170164 {
public:
    S09170164 &operator<<(const int &v) __asm__("FUN_0806232e");
    S09170164 &operator<<(const E09170164 &v) __asm__("FUN_0907702c");
};
struct L09170164 {
    int m_count;
    int m_capacity;
    E09170164 *m_data;
    E09170164 m_default;
};
S09170164 &fn09170164(const L09170164 &l, S09170164 &s) __asm__("FUN_09170164");
S09170164 &fn09170164(const L09170164 &l, S09170164 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0917c7d0 { char m[20]; };
class S0917c7d0 {
public:
    S0917c7d0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0917c7d0 &operator<<(const E0917c7d0 &v) __asm__("FUN_093bc998");
};
struct L0917c7d0 {
    int m_count;
    int m_capacity;
    E0917c7d0 *m_data;
    E0917c7d0 m_default;
};
S0917c7d0 &fn0917c7d0(const L0917c7d0 &l, S0917c7d0 &s) __asm__("FUN_0917c7d0");
S0917c7d0 &fn0917c7d0(const L0917c7d0 &l, S0917c7d0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0917c9d8 { char m[20]; };
class S0917c9d8 {
public:
    S0917c9d8 &operator>>(int &v) __asm__("FUN_08062310");
    S0917c9d8 &operator>>(E0917c9d8 &v) __asm__("FUN_093bc9cc");
};
struct L0917c9d8 {
    int m_count;
    int m_capacity;
    E0917c9d8 *m_data;
    E0917c9d8 m_default;
    void resize(int n) __asm__("FUN_0917c908");
};
S0917c9d8 &fn0917c9d8(L0917c9d8 &l, S0917c9d8 &s) __asm__("FUN_0917c9d8");
S0917c9d8 &fn0917c9d8(L0917c9d8 &l, S0917c9d8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0918715c { char m[24]; };
class S0918715c {
public:
    S0918715c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0918715c &operator<<(const E0918715c &v) __asm__("FUN_09186bb6");
};
struct L0918715c {
    int m_count;
    int m_capacity;
    E0918715c *m_data;
    E0918715c m_default;
};
S0918715c &fn0918715c(const L0918715c &l, S0918715c &s) __asm__("FUN_0918715c");
S0918715c &fn0918715c(const L0918715c &l, S0918715c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091871c4 { char m[16]; };
class S091871c4 {
public:
    S091871c4 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091871c4 &operator<<(const E091871c4 &v) __asm__("FUN_09186c2e");
};
struct L091871c4 {
    int m_count;
    int m_capacity;
    E091871c4 *m_data;
    E091871c4 m_default;
};
S091871c4 &fn091871c4(const L091871c4 &l, S091871c4 &s) __asm__("FUN_091871c4");
S091871c4 &fn091871c4(const L091871c4 &l, S091871c4 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0918722c { char m[20]; };
class S0918722c {
public:
    S0918722c &operator<<(const int &v) __asm__("FUN_0806232e");
    S0918722c &operator<<(const E0918722c &v) __asm__("FUN_09186bf2");
};
struct L0918722c {
    int m_count;
    int m_capacity;
    E0918722c *m_data;
    E0918722c m_default;
};
S0918722c &fn0918722c(const L0918722c &l, S0918722c &s) __asm__("FUN_0918722c");
S0918722c &fn0918722c(const L0918722c &l, S0918722c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E09187294 { char m[24]; };
class S09187294 {
public:
    S09187294 &operator>>(int &v) __asm__("FUN_08062310");
    S09187294 &operator>>(E09187294 &v) __asm__("FUN_09186b98");
};
struct L09187294 {
    int m_count;
    int m_capacity;
    E09187294 *m_data;
    E09187294 m_default;
    void resize(int n) __asm__("FUN_08928498");
};
S09187294 &fn09187294(L09187294 &l, S09187294 &s) __asm__("FUN_09187294");
S09187294 &fn09187294(L09187294 &l, S09187294 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E09187308 { char m[16]; };
class S09187308 {
public:
    S09187308 &operator>>(int &v) __asm__("FUN_08062310");
    S09187308 &operator>>(E09187308 &v) __asm__("FUN_09186c10");
};
struct L09187308 {
    int m_count;
    int m_capacity;
    E09187308 *m_data;
    E09187308 m_default;
    void resize(int n) __asm__("FUN_0878b4b0");
};
S09187308 &fn09187308(L09187308 &l, S09187308 &s) __asm__("FUN_09187308");
S09187308 &fn09187308(L09187308 &l, S09187308 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0918737c { char m[20]; };
class S0918737c {
public:
    S0918737c &operator>>(int &v) __asm__("FUN_08062310");
    S0918737c &operator>>(E0918737c &v) __asm__("FUN_09186bd4");
};
struct L0918737c {
    int m_count;
    int m_capacity;
    E0918737c *m_data;
    E0918737c m_default;
    void resize(int n) __asm__("FUN_087921c8");
};
S0918737c &fn0918737c(L0918737c &l, S0918737c &s) __asm__("FUN_0918737c");
S0918737c &fn0918737c(L0918737c &l, S0918737c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091876d8 { char m[32]; };
class S091876d8 {
public:
    S091876d8 &operator>>(int &v) __asm__("FUN_08062310");
    S091876d8 &operator>>(E091876d8 &v) __asm__("FUN_0907771c");
};
struct L091876d8 {
    int m_count;
    int m_capacity;
    E091876d8 *m_data;
    E091876d8 m_default;
    void resize(int n) __asm__("FUN_089285c4");
};
S091876d8 &fn091876d8(L091876d8 &l, S091876d8 &s) __asm__("FUN_091876d8");
S091876d8 &fn091876d8(L091876d8 &l, S091876d8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091873f0 { char m[32]; };
class S091873f0 {
public:
    S091873f0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091873f0 &operator<<(const E091873f0 &v) __asm__("FUN_090776b8");
};
struct L091873f0 {
    int m_count;
    int m_capacity;
    E091873f0 *m_data;
    E091873f0 m_default;
};
S091873f0 &fn091873f0(const L091873f0 &l, S091873f0 &s) __asm__("FUN_091873f0");
S091873f0 &fn091873f0(const L091873f0 &l, S091873f0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0918e188 { char m[56]; };
class S0918e188 {
public:
    S0918e188 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0918e188 &operator<<(const E0918e188 &v) __asm__("FUN_0918c6b0");
};
struct L0918e188 {
    int m_count;
    int m_capacity;
    E0918e188 *m_data;
    E0918e188 m_default;
};
S0918e188 &fn0918e188(const L0918e188 &l, S0918e188 &s) __asm__("FUN_0918e188");
S0918e188 &fn0918e188(const L0918e188 &l, S0918e188 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0918e1f0 { char m[28]; };
class S0918e1f0 {
public:
    S0918e1f0 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0918e1f0 &operator<<(const E0918e1f0 &v) __asm__("FUN_0918c7a0");
};
struct L0918e1f0 {
    int m_count;
    int m_capacity;
    E0918e1f0 *m_data;
    E0918e1f0 m_default;
};
S0918e1f0 &fn0918e1f0(const L0918e1f0 &l, S0918e1f0 &s) __asm__("FUN_0918e1f0");
S0918e1f0 &fn0918e1f0(const L0918e1f0 &l, S0918e1f0 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0918e258 { char m[20]; };
class S0918e258 {
public:
    S0918e258 &operator<<(const int &v) __asm__("FUN_0806232e");
    S0918e258 &operator<<(const E0918e258 &v) __asm__("FUN_0918c808");
};
struct L0918e258 {
    int m_count;
    int m_capacity;
    E0918e258 *m_data;
    E0918e258 m_default;
};
S0918e258 &fn0918e258(const L0918e258 &l, S0918e258 &s) __asm__("FUN_0918e258");
S0918e258 &fn0918e258(const L0918e258 &l, S0918e258 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E0918e354 { char m[56]; };
class S0918e354 {
public:
    S0918e354 &operator>>(int &v) __asm__("FUN_08062310");
    S0918e354 &operator>>(E0918e354 &v) __asm__("FUN_0918c728");
};
struct L0918e354 {
    int m_count;
    int m_capacity;
    E0918e354 *m_data;
    E0918e354 m_default;
    void resize(int n) __asm__("FUN_0876f6b8");
};
S0918e354 &fn0918e354(L0918e354 &l, S0918e354 &s) __asm__("FUN_0918e354");
S0918e354 &fn0918e354(L0918e354 &l, S0918e354 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0918e3c8 { char m[28]; };
class S0918e3c8 {
public:
    S0918e3c8 &operator>>(int &v) __asm__("FUN_08062310");
    S0918e3c8 &operator>>(E0918e3c8 &v) __asm__("FUN_0918c7d4");
};
struct L0918e3c8 {
    int m_count;
    int m_capacity;
    E0918e3c8 *m_data;
    E0918e3c8 m_default;
    void resize(int n) __asm__("FUN_0876fc70");
};
S0918e3c8 &fn0918e3c8(L0918e3c8 &l, S0918e3c8 &s) __asm__("FUN_0918e3c8");
S0918e3c8 &fn0918e3c8(L0918e3c8 &l, S0918e3c8 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E0918e43c { char m[20]; };
class S0918e43c {
public:
    S0918e43c &operator>>(int &v) __asm__("FUN_08062310");
    S0918e43c &operator>>(E0918e43c &v) __asm__("FUN_0918c848");
};
struct L0918e43c {
    int m_count;
    int m_capacity;
    E0918e43c *m_data;
    E0918e43c m_default;
    void resize(int n) __asm__("FUN_0876fa68");
};
S0918e43c &fn0918e43c(L0918e43c &l, S0918e43c &s) __asm__("FUN_0918e43c");
S0918e43c &fn0918e43c(L0918e43c &l, S0918e43c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091a1114 { char m[28]; };
class S091a1114 {
public:
    S091a1114 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091a1114 &operator<<(const E091a1114 &v) __asm__("FUN_0907a3dc");
};
struct L091a1114 {
    int m_count;
    int m_capacity;
    E091a1114 *m_data;
    E091a1114 m_default;
};
S091a1114 &fn091a1114(const L091a1114 &l, S091a1114 &s) __asm__("FUN_091a1114");
S091a1114 &fn091a1114(const L091a1114 &l, S091a1114 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091a1294 { char m[28]; };
class S091a1294 {
public:
    S091a1294 &operator>>(int &v) __asm__("FUN_08062310");
    S091a1294 &operator>>(E091a1294 &v) __asm__("FUN_0907a548");
};
struct L091a1294 {
    int m_count;
    int m_capacity;
    E091a1294 *m_data;
    E091a1294 m_default;
    void resize(int n) __asm__("FUN_088960f0");
};
S091a1294 &fn091a1294(L091a1294 &l, S091a1294 &s) __asm__("FUN_091a1294");
S091a1294 &fn091a1294(L091a1294 &l, S091a1294 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091a402c { char m[12]; };
class S091a402c {
public:
    S091a402c &operator<<(const int &v) __asm__("FUN_0806232e");
    S091a402c &operator<<(const E091a402c &v) __asm__("FUN_0907af78");
};
struct L091a402c {
    int m_count;
    int m_capacity;
    E091a402c *m_data;
    E091a402c m_default;
};
S091a402c &fn091a402c(const L091a402c &l, S091a402c &s) __asm__("FUN_091a402c");
S091a402c &fn091a402c(const L091a402c &l, S091a402c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091a4118 { char m[12]; };
class S091a4118 {
public:
    S091a4118 &operator>>(int &v) __asm__("FUN_08062310");
    S091a4118 &operator>>(E091a4118 &v) __asm__("FUN_0907af20");
};
struct L091a4118 {
    int m_count;
    int m_capacity;
    E091a4118 *m_data;
    E091a4118 m_default;
    void resize(int n) __asm__("FUN_0895aeac");
};
S091a4118 &fn091a4118(L091a4118 &l, S091a4118 &s) __asm__("FUN_091a4118");
S091a4118 &fn091a4118(L091a4118 &l, S091a4118 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091a929c { char m[8]; };
class S091a929c {
public:
    S091a929c &operator>>(int &v) __asm__("FUN_08062310");
    S091a929c &operator>>(E091a929c &v) __asm__("FUN_0907b250");
};
struct L091a929c {
    int m_count;
    int m_capacity;
    E091a929c *m_data;
    E091a929c m_default;
    void resize(int n) __asm__("FUN_091a91f8");
};
S091a929c &fn091a929c(L091a929c &l, S091a929c &s) __asm__("FUN_091a929c");
S091a929c &fn091a929c(L091a929c &l, S091a929c &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091a9310 { char m[8]; };
class S091a9310 {
public:
    S091a9310 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091a9310 &operator<<(const E091a9310 &v) __asm__("FUN_0907b290");
};
struct L091a9310 {
    int m_count;
    int m_capacity;
    E091a9310 *m_data;
    E091a9310 m_default;
};
S091a9310 &fn091a9310(const L091a9310 &l, S091a9310 &s) __asm__("FUN_091a9310");
S091a9310 &fn091a9310(const L091a9310 &l, S091a9310 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091a9378 { char m[36]; };
class S091a9378 {
public:
    S091a9378 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091a9378 &operator<<(const E091a9378 &v) __asm__("FUN_0907b364");
};
struct L091a9378 {
    int m_count;
    int m_capacity;
    E091a9378 *m_data;
    E091a9378 m_default;
};
S091a9378 &fn091a9378(const L091a9378 &l, S091a9378 &s) __asm__("FUN_091a9378");
S091a9378 &fn091a9378(const L091a9378 &l, S091a9378 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091a9588 { char m[36]; };
class S091a9588 {
public:
    S091a9588 &operator>>(int &v) __asm__("FUN_08062310");
    S091a9588 &operator>>(E091a9588 &v) __asm__("FUN_0907b2d0");
};
struct L091a9588 {
    int m_count;
    int m_capacity;
    E091a9588 *m_data;
    E091a9588 m_default;
    void resize(int n) __asm__("FUN_091a94b8");
};
S091a9588 &fn091a9588(L091a9588 &l, S091a9588 &s) __asm__("FUN_091a9588");
S091a9588 &fn091a9588(L091a9588 &l, S091a9588 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091b9a64 { char m[8]; };
class S091b9a64 {
public:
    S091b9a64 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091b9a64 &operator<<(const E091b9a64 &v) __asm__("FUN_091b984a");
};
struct L091b9a64 {
    int m_count;
    int m_capacity;
    E091b9a64 *m_data;
    E091b9a64 m_default;
};
S091b9a64 &fn091b9a64(const L091b9a64 &l, S091b9a64 &s) __asm__("FUN_091b9a64");
S091b9a64 &fn091b9a64(const L091b9a64 &l, S091b9a64 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091b9acc { char m[8]; };
class S091b9acc {
public:
    S091b9acc &operator>>(int &v) __asm__("FUN_08062310");
    S091b9acc &operator>>(E091b9acc &v) __asm__("FUN_091b982c");
};
struct L091b9acc {
    int m_count;
    int m_capacity;
    E091b9acc *m_data;
    E091b9acc m_default;
    void resize(int n) __asm__("FUN_089a6338");
};
S091b9acc &fn091b9acc(L091b9acc &l, S091b9acc &s) __asm__("FUN_091b9acc");
S091b9acc &fn091b9acc(L091b9acc &l, S091b9acc &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091b9b40 { char m[16]; };
class S091b9b40 {
public:
    S091b9b40 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091b9b40 &operator<<(const E091b9b40 &v) __asm__("FUN_0907c43c");
};
struct L091b9b40 {
    int m_count;
    int m_capacity;
    E091b9b40 *m_data;
    E091b9b40 m_default;
};
S091b9b40 &fn091b9b40(const L091b9b40 &l, S091b9b40 &s) __asm__("FUN_091b9b40");
S091b9b40 &fn091b9b40(const L091b9b40 &l, S091b9b40 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091b9c58 { char m[16]; };
class S091b9c58 {
public:
    S091b9c58 &operator>>(int &v) __asm__("FUN_08062310");
    S091b9c58 &operator>>(E091b9c58 &v) __asm__("FUN_0907c3c0");
};
struct L091b9c58 {
    int m_count;
    int m_capacity;
    E091b9c58 *m_data;
    E091b9c58 m_default;
    void resize(int n) __asm__("FUN_089a5cf4");
};
S091b9c58 &fn091b9c58(L091b9c58 &l, S091b9c58 &s) __asm__("FUN_091b9c58");
S091b9c58 &fn091b9c58(L091b9c58 &l, S091b9c58 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091bb5b4 { char m[8]; };
class S091bb5b4 {
public:
    S091bb5b4 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091bb5b4 &operator<<(const E091bb5b4 &v) __asm__("FUN_091bb496");
};
struct L091bb5b4 {
    int m_count;
    int m_capacity;
    E091bb5b4 *m_data;
    E091bb5b4 m_default;
};
S091bb5b4 &fn091bb5b4(const L091bb5b4 &l, S091bb5b4 &s) __asm__("FUN_091bb5b4");
S091bb5b4 &fn091bb5b4(const L091bb5b4 &l, S091bb5b4 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091bb738 { char m[8]; };
class S091bb738 {
public:
    S091bb738 &operator>>(int &v) __asm__("FUN_08062310");
    S091bb738 &operator>>(E091bb738 &v) __asm__("FUN_091bb478");
};
struct L091bb738 {
    int m_count;
    int m_capacity;
    E091bb738 *m_data;
    E091bb738 m_default;
    void resize(int n) __asm__("FUN_089a68d4");
};
S091bb738 &fn091bb738(L091bb738 &l, S091bb738 &s) __asm__("FUN_091bb738");
S091bb738 &fn091bb738(L091bb738 &l, S091bb738 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091c24f0 { char m[16]; };
class S091c24f0 {
public:
    S091c24f0 &operator>>(int &v) __asm__("FUN_08062310");
    S091c24f0 &operator>>(E091c24f0 &v) __asm__("FUN_0907caa0");
};
struct L091c24f0 {
    int m_count;
    int m_capacity;
    E091c24f0 *m_data;
    E091c24f0 m_default;
    void resize(int n) __asm__("FUN_091c2424");
};
S091c24f0 &fn091c24f0(L091c24f0 &l, S091c24f0 &s) __asm__("FUN_091c24f0");
S091c24f0 &fn091c24f0(L091c24f0 &l, S091c24f0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091c2564 { char m[16]; };
class S091c2564 {
public:
    S091c2564 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091c2564 &operator<<(const E091c2564 &v) __asm__("FUN_0907ca50");
};
struct L091c2564 {
    int m_count;
    int m_capacity;
    E091c2564 *m_data;
    E091c2564 m_default;
};
S091c2564 &fn091c2564(const L091c2564 &l, S091c2564 &s) __asm__("FUN_091c2564");
S091c2564 &fn091c2564(const L091c2564 &l, S091c2564 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091c25cc { char m[28]; };
class S091c25cc {
public:
    S091c25cc &operator<<(const int &v) __asm__("FUN_0806232e");
    S091c25cc &operator<<(const E091c25cc &v) __asm__("FUN_0907d140");
};
struct L091c25cc {
    int m_count;
    int m_capacity;
    E091c25cc *m_data;
    E091c25cc m_default;
};
S091c25cc &fn091c25cc(const L091c25cc &l, S091c25cc &s) __asm__("FUN_091c25cc");
S091c25cc &fn091c25cc(const L091c25cc &l, S091c25cc &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091c2634 { char m[32]; };
class S091c2634 {
public:
    S091c2634 &operator<<(const int &v) __asm__("FUN_0806232e");
    S091c2634 &operator<<(const E091c2634 &v) __asm__("FUN_0907d5b0");
};
struct L091c2634 {
    int m_count;
    int m_capacity;
    E091c2634 *m_data;
    E091c2634 m_default;
};
S091c2634 &fn091c2634(const L091c2634 &l, S091c2634 &s) __asm__("FUN_091c2634");
S091c2634 &fn091c2634(const L091c2634 &l, S091c2634 &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091c2970 { char m[28]; };
class S091c2970 {
public:
    S091c2970 &operator>>(int &v) __asm__("FUN_08062310");
    S091c2970 &operator>>(E091c2970 &v) __asm__("FUN_0907d19c");
};
struct L091c2970 {
    int m_count;
    int m_capacity;
    E091c2970 *m_data;
    E091c2970 m_default;
    void resize(int n) __asm__("FUN_091c28a0");
};
S091c2970 &fn091c2970(L091c2970 &l, S091c2970 &s) __asm__("FUN_091c2970");
S091c2970 &fn091c2970(L091c2970 &l, S091c2970 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091c2ab0 { char m[32]; };
class S091c2ab0 {
public:
    S091c2ab0 &operator>>(int &v) __asm__("FUN_08062310");
    S091c2ab0 &operator>>(E091c2ab0 &v) __asm__("FUN_0907d664");
};
struct L091c2ab0 {
    int m_count;
    int m_capacity;
    E091c2ab0 *m_data;
    E091c2ab0 m_default;
    void resize(int n) __asm__("FUN_091c29e4");
};
S091c2ab0 &fn091c2ab0(L091c2ab0 &l, S091c2ab0 &s) __asm__("FUN_091c2ab0");
S091c2ab0 &fn091c2ab0(L091c2ab0 &l, S091c2ab0 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

struct E091ce17c { char m[12]; };
class S091ce17c {
public:
    S091ce17c &operator<<(const int &v) __asm__("FUN_0806232e");
    S091ce17c &operator<<(const E091ce17c &v) __asm__("FUN_09078698");
};
struct L091ce17c {
    int m_count;
    int m_capacity;
    E091ce17c *m_data;
    E091ce17c m_default;
};
S091ce17c &fn091ce17c(const L091ce17c &l, S091ce17c &s) __asm__("FUN_091ce17c");
S091ce17c &fn091ce17c(const L091ce17c &l, S091ce17c &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

struct E091ce284 { char m[12]; };
class S091ce284 {
public:
    S091ce284 &operator>>(int &v) __asm__("FUN_08062310");
    S091ce284 &operator>>(E091ce284 &v) __asm__("FUN_090786d8");
};
struct L091ce284 {
    int m_count;
    int m_capacity;
    E091ce284 *m_data;
    E091ce284 m_default;
    void resize(int n) __asm__("FUN_0883e494");
};
S091ce284 &fn091ce284(L091ce284 &l, S091ce284 &s) __asm__("FUN_091ce284");
S091ce284 &fn091ce284(L091ce284 &l, S091ce284 &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

