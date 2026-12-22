/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9C0873e054C1ERKS_=0x0873e044 _ZN9C0873f354C1ERKS_=0x0873f344 _ZN9C08745008C1ERKS_=0x08744ff8 _ZN9C0874506cC1ERKS_=0x0874505c _ZN9C08745474C1ERKS_=0x08745464 _ZN9C0874a8a8C1ERKS_=0x0874a898 _ZN9C0874b510C1ERKS_=0x0874b500 _ZN9C0874bd3cC1ERKS_=0x0874bd2c */

struct E0873e054;
struct C0873e054 {
    C0873e054(const C0873e054 &compare);
};
struct S0873e054 {
    const E0873e054 &at(int i) const __asm__("FUN_0873db0c");
    int find(const E0873e054 &value) const __asm__("FUN_0873e054");
    int m_count;
    char m_list[20];
    C0873e054 m_compare;
};
int lowerBound0873e054(const E0873e054 *first, int n, const E0873e054 &value, const C0873e054 &compare) __asm__("FUN_0873df40");

int S0873e054::find(const E0873e054 &value) const
{
    C0873e054 compare(m_compare);
    int n = m_count;
    return lowerBound0873e054(n > 0 ? &at(0) : 0, n, value, compare);
}

struct E0873f354;
struct C0873f354 {
    C0873f354(const C0873f354 &compare);
};
struct S0873f354 {
    const E0873f354 &at(int i) const __asm__("FUN_0873dbcc");
    int find(const E0873f354 &value) const __asm__("FUN_0873f354");
    int m_count;
    char m_list[20];
    C0873f354 m_compare;
};
int lowerBound0873f354(const E0873f354 *first, int n, const E0873f354 &value, const C0873f354 &compare) __asm__("FUN_0873dfd0");

int S0873f354::find(const E0873f354 &value) const
{
    C0873f354 compare(m_compare);
    int n = m_count;
    return lowerBound0873f354(n > 0 ? &at(0) : 0, n, value, compare);
}

struct E08745008;
struct C08745008 {
    C08745008(const C08745008 &compare);
};
struct S08745008 {
    const E08745008 &at(int i) const __asm__("FUN_08744fc0");
    int find(const E08745008 &value) const __asm__("FUN_08745008");
    int m_count;
    char m_list[20];
    C08745008 m_compare;
};
int lowerBound08745008(const E08745008 *first, int n, const E08745008 &value, const C08745008 &compare) __asm__("FUN_08744e2c");

int S08745008::find(const E08745008 &value) const
{
    C08745008 compare(m_compare);
    int n = m_count;
    return lowerBound08745008(n > 0 ? &at(0) : 0, n, value, compare);
}

struct E0874506c;
struct C0874506c {
    C0874506c(const C0874506c &compare);
};
struct S0874506c {
    const E0874506c &at(int i) const __asm__("FUN_08744b18");
    int find(const E0874506c &value) const __asm__("FUN_0874506c");
    int m_count;
    char m_list[32];
    C0874506c m_compare;
};
int lowerBound0874506c(const E0874506c *first, int n, const E0874506c &value, const C0874506c &compare) __asm__("FUN_08744f48");

int S0874506c::find(const E0874506c &value) const
{
    C0874506c compare(m_compare);
    int n = m_count;
    return lowerBound0874506c(n > 0 ? &at(0) : 0, n, value, compare);
}

struct E08745474;
struct C08745474 {
    C08745474(const C08745474 &compare);
};
struct S08745474 {
    const E08745474 &at(int i) const __asm__("FUN_0874542c");
    int find(const E08745474 &value) const __asm__("FUN_08745474");
    int m_count;
    char m_list[20];
    C08745474 m_compare;
};
int lowerBound08745474(const E08745474 *first, int n, const E08745474 &value, const C08745474 &compare) __asm__("FUN_08744eb4");

int S08745474::find(const E08745474 &value) const
{
    C08745474 compare(m_compare);
    int n = m_count;
    return lowerBound08745474(n > 0 ? &at(0) : 0, n, value, compare);
}

struct E0874a8a8;
struct C0874a8a8 {
    C0874a8a8(const C0874a8a8 &compare);
};
struct S0874a8a8 {
    const E0874a8a8 &at(int i) const __asm__("FUN_0874a860");
    int find(const E0874a8a8 &value) const __asm__("FUN_0874a8a8");
    int m_count;
    char m_list[20];
    C0874a8a8 m_compare;
};
int lowerBound0874a8a8(const E0874a8a8 *first, int n, const E0874a8a8 &value, const C0874a8a8 &compare) __asm__("FUN_0874a7ec");

int S0874a8a8::find(const E0874a8a8 &value) const
{
    C0874a8a8 compare(m_compare);
    int n = m_count;
    return lowerBound0874a8a8(n > 0 ? &at(0) : 0, n, value, compare);
}

struct E0874b510;
struct C0874b510 {
    C0874b510(const C0874b510 &compare);
};
struct S0874b510 {
    const E0874b510 &at(int i) const __asm__("FUN_0874b424");
    int find(const E0874b510 &value) const __asm__("FUN_0874b510");
    int m_count;
    char m_list[24];
    C0874b510 m_compare;
};
int lowerBound0874b510(const E0874b510 *first, int n, const E0874b510 &value, const C0874b510 &compare) __asm__("FUN_0874b488");

int S0874b510::find(const E0874b510 &value) const
{
    C0874b510 compare(m_compare);
    int n = m_count;
    return lowerBound0874b510(n > 0 ? &at(0) : 0, n, value, compare);
}

struct E0874bd3c;
struct C0874bd3c {
    C0874bd3c(const C0874bd3c &compare);
};
struct S0874bd3c {
    const E0874bd3c &at(int i) const __asm__("FUN_0874bc14");
    int find(const E0874bd3c &value) const __asm__("FUN_0874bd3c");
    int m_count;
    char m_list[20];
    C0874bd3c m_compare;
};
int lowerBound0874bd3c(const E0874bd3c *first, int n, const E0874bd3c &value, const C0874bd3c &compare) __asm__("FUN_0874bcb8");

int S0874bd3c::find(const E0874bd3c &value) const
{
    C0874bd3c compare(m_compare);
    int n = m_count;
    return lowerBound0874bd3c(n > 0 ? &at(0) : 0, n, value, compare);
}
