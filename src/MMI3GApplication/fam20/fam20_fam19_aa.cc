/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E080e0528D1Ev=0x080f419c _ZN9L080e0528D1Ev=0x080e0528 _ZN9E0815d798D1Ev=0x08052b1c _ZN9L0815d798D1Ev=0x0815d798 _ZN9E0816454cD1Ev=0x083369b8 _ZN9L0816454cD1Ev=0x0816454c _ZN9E0816adc8D1Ev=0x08d6608c _ZN9L0816adc8D1Ev=0x0816adc8 _ZN9E081b1b2cD1Ev=0x08e4a04c _ZN9L081b1b2cD1Ev=0x081b1b2c _ZN9E081b1b88D1Ev=0x08e4a39c _ZN9L081b1b88D1Ev=0x081b1b88 _ZN9E081d0f84D1Ev=0x08e33e90 _ZN9L081d0f84D1Ev=0x081d0f84 _ZN9E083d0994D1Ev=0x08467b40 _ZN9L083d0994D1Ev=0x083d0994 _ZN9E08543414D1Ev=0x0804d7d4 _ZN9L08543414D1Ev=0x08543414 _ZN9E085bd638D1Ev=0x085bd210 _ZN9L085bd638D1Ev=0x085bd638 _ZN9E085bd694D1Ev=0x085bf4d0 _ZN9L085bd694D1Ev=0x085bd694 _ZN9E085bd750D1Ev=0x085c00f4 _ZN9L085bd750D1Ev=0x085bd750 _ZN9E08d28dccD1Ev=0x081b0388 _ZN9L08d28dccD1Ev=0x08d28dcc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */

struct E080e0528 {
    virtual ~E080e0528();
    char pad[52];
};
struct L080e0528 {
    int count;
    int cap;
    E080e0528 *data;
    E080e0528 dflt;
    ~L080e0528();
};
L080e0528::~L080e0528()
{
    delete[] data;
    data = 0;
}

struct E0815d798 {
    virtual ~E0815d798();
    char pad[76];
};
struct L0815d798 {
    int count;
    int cap;
    E0815d798 *data;
    E0815d798 dflt;
    ~L0815d798();
};
L0815d798::~L0815d798()
{
    delete[] data;
    data = 0;
}

struct E0816454c {
    virtual ~E0816454c();
    char pad[8];
};
struct L0816454c {
    int count;
    int cap;
    E0816454c *data;
    E0816454c dflt;
    ~L0816454c();
};
L0816454c::~L0816454c()
{
    delete[] data;
    data = 0;
}

struct E0816adc8 {
    virtual ~E0816adc8();
    char pad[40];
};
struct L0816adc8 {
    int count;
    int cap;
    E0816adc8 *data;
    E0816adc8 dflt;
    ~L0816adc8();
};
L0816adc8::~L0816adc8()
{
    delete[] data;
    data = 0;
}

struct E081b1b2c {
    virtual ~E081b1b2c();
    char pad[44];
};
struct L081b1b2c {
    int count;
    int cap;
    E081b1b2c *data;
    E081b1b2c dflt;
    ~L081b1b2c();
};
L081b1b2c::~L081b1b2c()
{
    delete[] data;
    data = 0;
}

struct E081b1b88 {
    virtual ~E081b1b88();
    char pad[24];
};
struct L081b1b88 {
    int count;
    int cap;
    E081b1b88 *data;
    E081b1b88 dflt;
    ~L081b1b88();
};
L081b1b88::~L081b1b88()
{
    delete[] data;
    data = 0;
}

struct E081d0f84 {
    virtual ~E081d0f84();
    char pad[32];
};
struct L081d0f84 {
    int count;
    int cap;
    E081d0f84 *data;
    E081d0f84 dflt;
    ~L081d0f84();
};
L081d0f84::~L081d0f84()
{
    delete[] data;
    data = 0;
}

struct E083d0994 {
    virtual ~E083d0994();
    char pad[16];
};
struct L083d0994 {
    int count;
    int cap;
    E083d0994 *data;
    E083d0994 dflt;
    ~L083d0994();
};
L083d0994::~L083d0994()
{
    delete[] data;
    data = 0;
}

struct E08543414 {
    virtual ~E08543414();
    char pad[36];
};
struct L08543414 {
    int count;
    int cap;
    E08543414 *data;
    E08543414 dflt;
    ~L08543414();
};
L08543414::~L08543414()
{
    delete[] data;
    data = 0;
}

struct E085bd638 {
    virtual ~E085bd638();
    char pad[16];
};
struct L085bd638 {
    int count;
    int cap;
    E085bd638 *data;
    E085bd638 dflt;
    ~L085bd638();
};
L085bd638::~L085bd638()
{
    delete[] data;
    data = 0;
}

struct E085bd694 {
    virtual ~E085bd694();
    char pad[44];
};
struct L085bd694 {
    int count;
    int cap;
    E085bd694 *data;
    E085bd694 dflt;
    ~L085bd694();
};
L085bd694::~L085bd694()
{
    delete[] data;
    data = 0;
}

struct E085bd750 {
    virtual ~E085bd750();
    char pad[20];
};
struct L085bd750 {
    int count;
    int cap;
    E085bd750 *data;
    E085bd750 dflt;
    ~L085bd750();
};
L085bd750::~L085bd750()
{
    delete[] data;
    data = 0;
}

struct E08d28dcc {
    virtual ~E08d28dcc();
    char pad[16];
};
struct L08d28dcc {
    int count;
    int cap;
    E08d28dcc *data;
    E08d28dcc dflt;
    ~L08d28dcc();
};
L08d28dcc::~L08d28dcc()
{
    delete[] data;
    data = 0;
}
