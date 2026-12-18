/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9E080ec1a8C1Ev=0x080f454c _ZN9E080ec1a8C1ERKS_=0x080ec134 _ZN9L080ec1a8C1ERKS_=0x080ec1a8 _ZN9E08100a54C1Ev=0x0833b408 _ZN9E08100a54C1ERKS_=0x0833ba6c _ZN9L08100a54C1ERKS_=0x08100a54 _ZN9E0810e004C1Ev=0x080f6bd0 _ZN9E0810e004C1ERKS_=0x0810df24 _ZN9L0810e004C1ERKS_=0x0810e004 _ZN9E0813d89cC1Ev=0x08335d48 _ZN9E0813d89cC1ERKS_=0x0813d71c _ZN9L0813d89cC1ERKS_=0x0813d89c _ZN9E08163cf4C1Ev=0x08162f10 _ZN9E08163cf4C1ERKS_=0x08163ac0 _ZN9L08163cf4C1ERKS_=0x08163cf4 _ZN9E08166864C1Ev=0x08d67868 _ZN9E08166864C1ERKS_=0x08d68034 _ZN9L08166864C1ERKS_=0x08166864 _ZN9E0816ff30C1Ev=0x08132e34 _ZN9E0816ff30C1ERKS_=0x0816fc38 _ZN9L0816ff30C1ERKS_=0x0816ff30 _ZN9E0817dbf4C1Ev=0x08156ef4 _ZN9E0817dbf4C1ERKS_=0x0817db40 _ZN9L0817dbf4C1ERKS_=0x0817dbf4 _ZN9E081d3960C1Ev=0x08e31aa0 _ZN9E081d3960C1ERKS_=0x081d3838 _ZN9L081d3960C1ERKS_=0x081d3960 _ZN9E085bdb20C1Ev=0x085bfd98 _ZN9E085bdb20C1ERKS_=0x085bfe04 _ZN9L085bdb20C1ERKS_=0x085bdb20 _ZN9E0863d53cC1Ev=0x08640b4c _ZN9E0863d53cC1ERKS_=0x0861f9c4 _ZN9L0863d53cC1ERKS_=0x0863d53c _ZN9E09123f94C1Ev=0x085bf2b0 _ZN9E09123f94C1ERKS_=0x085bdcc8 _ZN9L09123f94C1ERKS_=0x09123f94 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 */

struct E080ec1a8 {
    E080ec1a8();
    E080ec1a8(const E080ec1a8 &);
    ~E080ec1a8();
    char pad[184];
};
struct L080ec1a8 {
    int count;
    int cap;
    E080ec1a8 *data;
    E080ec1a8 dflt;
    L080ec1a8(const L080ec1a8 &o);
};
static inline E080ec1a8 *alloc080ec1a8(int n)
{
    return n ? new E080ec1a8[n] : 0;
}
void copyN080ec1a8(E080ec1a8 *, const E080ec1a8 *, int) __asm__("FUN_080ddfac");
L080ec1a8::L080ec1a8(const L080ec1a8 &o) : count(o.count), cap(o.cap), data(alloc080ec1a8(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN080ec1a8(data, o.data, count);
}

struct E08100a54 {
    E08100a54();
    E08100a54(const E08100a54 &);
    ~E08100a54();
    char pad[368];
};
struct L08100a54 {
    int count;
    int cap;
    E08100a54 *data;
    E08100a54 dflt;
    L08100a54(const L08100a54 &o);
};
static inline E08100a54 *alloc08100a54(int n)
{
    return n ? new E08100a54[n] : 0;
}
void copyN08100a54(E08100a54 *, const E08100a54 *, int) __asm__("FUN_081009e0");
L08100a54::L08100a54(const L08100a54 &o) : count(o.count), cap(o.cap), data(alloc08100a54(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN08100a54(data, o.data, count);
}

struct E0810e004 {
    E0810e004();
    E0810e004(const E0810e004 &);
    ~E0810e004();
    char pad[152];
};
struct L0810e004 {
    int count;
    int cap;
    E0810e004 *data;
    E0810e004 dflt;
    L0810e004(const L0810e004 &o);
};
static inline E0810e004 *alloc0810e004(int n)
{
    return n ? new E0810e004[n] : 0;
}
void copyN0810e004(E0810e004 *, const E0810e004 *, int) __asm__("FUN_080d77d8");
L0810e004::L0810e004(const L0810e004 &o) : count(o.count), cap(o.cap), data(alloc0810e004(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN0810e004(data, o.data, count);
}

struct E0813d89c {
    E0813d89c();
    E0813d89c(const E0813d89c &);
    ~E0813d89c();
    char pad[536];
};
struct L0813d89c {
    int count;
    int cap;
    E0813d89c *data;
    E0813d89c dflt;
    L0813d89c(const L0813d89c &o);
};
static inline E0813d89c *alloc0813d89c(int n)
{
    return n ? new E0813d89c[n] : 0;
}
void copyN0813d89c(E0813d89c *, const E0813d89c *, int) __asm__("FUN_0813d828");
L0813d89c::L0813d89c(const L0813d89c &o) : count(o.count), cap(o.cap), data(alloc0813d89c(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN0813d89c(data, o.data, count);
}

struct E08163cf4 {
    E08163cf4();
    E08163cf4(const E08163cf4 &);
    ~E08163cf4();
    char pad[172];
};
struct L08163cf4 {
    int count;
    int cap;
    E08163cf4 *data;
    E08163cf4 dflt;
    L08163cf4(const L08163cf4 &o);
};
static inline E08163cf4 *alloc08163cf4(int n)
{
    return n ? new E08163cf4[n] : 0;
}
void copyN08163cf4(E08163cf4 *, const E08163cf4 *, int) __asm__("FUN_081633bc");
L08163cf4::L08163cf4(const L08163cf4 &o) : count(o.count), cap(o.cap), data(alloc08163cf4(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN08163cf4(data, o.data, count);
}

struct E08166864 {
    E08166864();
    E08166864(const E08166864 &);
    ~E08166864();
    char pad[168];
};
struct L08166864 {
    int count;
    int cap;
    E08166864 *data;
    E08166864 dflt;
    L08166864(const L08166864 &o);
};
static inline E08166864 *alloc08166864(int n)
{
    return n ? new E08166864[n] : 0;
}
void copyN08166864(E08166864 *, const E08166864 *, int) __asm__("FUN_0811d988");
L08166864::L08166864(const L08166864 &o) : count(o.count), cap(o.cap), data(alloc08166864(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN08166864(data, o.data, count);
}

struct E0816ff30 {
    E0816ff30();
    E0816ff30(const E0816ff30 &);
    ~E0816ff30();
    char pad[140];
};
struct L0816ff30 {
    int count;
    int cap;
    E0816ff30 *data;
    E0816ff30 dflt;
    L0816ff30(const L0816ff30 &o);
};
static inline E0816ff30 *alloc0816ff30(int n)
{
    return n ? new E0816ff30[n] : 0;
}
void copyN0816ff30(E0816ff30 *, const E0816ff30 *, int) __asm__("FUN_08133548");
L0816ff30::L0816ff30(const L0816ff30 &o) : count(o.count), cap(o.cap), data(alloc0816ff30(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN0816ff30(data, o.data, count);
}

struct E0817dbf4 {
    E0817dbf4();
    E0817dbf4(const E0817dbf4 &);
    ~E0817dbf4();
    char pad[252];
};
struct L0817dbf4 {
    int count;
    int cap;
    E0817dbf4 *data;
    E0817dbf4 dflt;
    L0817dbf4(const L0817dbf4 &o);
};
static inline E0817dbf4 *alloc0817dbf4(int n)
{
    return n ? new E0817dbf4[n] : 0;
}
void copyN0817dbf4(E0817dbf4 *, const E0817dbf4 *, int) __asm__("FUN_08157708");
L0817dbf4::L0817dbf4(const L0817dbf4 &o) : count(o.count), cap(o.cap), data(alloc0817dbf4(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN0817dbf4(data, o.data, count);
}

struct E081d3960 {
    E081d3960();
    E081d3960(const E081d3960 &);
    ~E081d3960();
    char pad[1092];
};
struct L081d3960 {
    int count;
    int cap;
    E081d3960 *data;
    E081d3960 dflt;
    L081d3960(const L081d3960 &o);
};
static inline E081d3960 *alloc081d3960(int n)
{
    return n ? new E081d3960[n] : 0;
}
void copyN081d3960(E081d3960 *, const E081d3960 *, int) __asm__("FUN_081d38ec");
L081d3960::L081d3960(const L081d3960 &o) : count(o.count), cap(o.cap), data(alloc081d3960(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN081d3960(data, o.data, count);
}

struct E085bdb20 {
    E085bdb20();
    E085bdb20(const E085bdb20 &);
    ~E085bdb20();
    char pad[140];
};
struct L085bdb20 {
    int count;
    int cap;
    E085bdb20 *data;
    E085bdb20 dflt;
    L085bdb20(const L085bdb20 &o);
};
static inline E085bdb20 *alloc085bdb20(int n)
{
    return n ? new E085bdb20[n] : 0;
}
void copyN085bdb20(E085bdb20 *, const E085bdb20 *, int) __asm__("FUN_085bdaac");
L085bdb20::L085bdb20(const L085bdb20 &o) : count(o.count), cap(o.cap), data(alloc085bdb20(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN085bdb20(data, o.data, count);
}

struct E0863d53c {
    E0863d53c();
    E0863d53c(const E0863d53c &);
    ~E0863d53c();
    char pad[444];
};
struct L0863d53c {
    int count;
    int cap;
    E0863d53c *data;
    E0863d53c dflt;
    L0863d53c(const L0863d53c &o);
};
static inline E0863d53c *alloc0863d53c(int n)
{
    return n ? new E0863d53c[n] : 0;
}
void copyN0863d53c(E0863d53c *, const E0863d53c *, int) __asm__("FUN_0863d4c8");
L0863d53c::L0863d53c(const L0863d53c &o) : count(o.count), cap(o.cap), data(alloc0863d53c(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN0863d53c(data, o.data, count);
}

struct E09123f94 {
    E09123f94();
    E09123f94(const E09123f94 &);
    ~E09123f94();
    char pad[336];
};
struct L09123f94 {
    int count;
    int cap;
    E09123f94 *data;
    E09123f94 dflt;
    L09123f94(const L09123f94 &o);
};
static inline E09123f94 *alloc09123f94(int n)
{
    return n ? new E09123f94[n] : 0;
}
void copyN09123f94(E09123f94 *, const E09123f94 *, int) __asm__("FUN_08880564");
L09123f94::L09123f94(const L09123f94 &o) : count(o.count), cap(o.cap), data(alloc09123f94(o.cap)), dflt(o.dflt)
{
    if (count)
        copyN09123f94(data, o.data, count);
}
