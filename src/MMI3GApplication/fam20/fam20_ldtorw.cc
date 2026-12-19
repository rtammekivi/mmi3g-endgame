/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E080dd230D1Ev=0x080d5454 _ZN9L080dd230D1Ev=0x080dd230 _ZN9E08162eb0D1Ev=0x08052bb4 _ZN9L08162eb0D1Ev=0x08162eb0 _ZN9E081d388cD1Ev=0x08e31ae4 _ZN9L081d388cD1Ev=0x081d388c _ZN9E085ad970D1Ev=0x09051064 _ZN9L085ad970D1Ev=0x085ad970 _ZN9E085bd6f0D1Ev=0x085bfd48 _ZN9L085bd6f0D1Ev=0x085bd6f0 _ZN9E08657eccD1Ev=0x0865af10 _ZN9L08657eccD1Ev=0x08657ecc _ZN9E0887d5ccD1Ev=0x085bd820 _ZN9L0887d5ccD1Ev=0x0887d5cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */

struct E080dd230 {
    virtual ~E080dd230();
    char pad[180];
};
struct L080dd230 {
    int count;
    int cap;
    E080dd230 *data;
    E080dd230 dflt;
    ~L080dd230();
};
L080dd230::~L080dd230()
{
    delete[] data;
    data = 0;
}

struct E08162eb0 {
    virtual ~E08162eb0();
    char pad[168];
};
struct L08162eb0 {
    int count;
    int cap;
    E08162eb0 *data;
    E08162eb0 dflt;
    ~L08162eb0();
};
L08162eb0::~L08162eb0()
{
    delete[] data;
    data = 0;
}

struct E081d388c {
    virtual ~E081d388c();
    char pad[1088];
};
struct L081d388c {
    int count;
    int cap;
    E081d388c *data;
    E081d388c dflt;
    ~L081d388c();
};
L081d388c::~L081d388c()
{
    delete[] data;
    data = 0;
}

struct E085ad970 {
    virtual ~E085ad970();
    char pad[180];
};
struct L085ad970 {
    int count;
    int cap;
    E085ad970 *data;
    E085ad970 dflt;
    ~L085ad970();
};
L085ad970::~L085ad970()
{
    delete[] data;
    data = 0;
}

struct E085bd6f0 {
    virtual ~E085bd6f0();
    char pad[136];
};
struct L085bd6f0 {
    int count;
    int cap;
    E085bd6f0 *data;
    E085bd6f0 dflt;
    ~L085bd6f0();
};
L085bd6f0::~L085bd6f0()
{
    delete[] data;
    data = 0;
}

struct E08657ecc {
    virtual ~E08657ecc();
    char pad[220];
};
struct L08657ecc {
    int count;
    int cap;
    E08657ecc *data;
    E08657ecc dflt;
    ~L08657ecc();
};
L08657ecc::~L08657ecc()
{
    delete[] data;
    data = 0;
}

struct E0887d5cc {
    virtual ~E0887d5cc();
    char pad[332];
};
struct L0887d5cc {
    int count;
    int cap;
    E0887d5cc *data;
    E0887d5cc dflt;
    ~L0887d5cc();
};
L0887d5cc::~L0887d5cc()
{
    delete[] data;
    data = 0;
}
