/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E080d8dbcD1Ev=0x080fa5f8 _ZN9L080d8dbcD1Ev=0x080d8dbc _ZN9E080e3054D1Ev=0x080d5334 _ZN9L080e3054D1Ev=0x080e3054 _ZN9E08111a68D1Ev=0x08d65ef4 _ZN9L08111a68D1Ev=0x08111a68 _ZN9E081cca58D1Ev=0x08e3c2ac _ZN9L081cca58D1Ev=0x081cca58 _ZN9E081d0528D1Ev=0x08e3c5b8 _ZN9L081d0528D1Ev=0x081d0528 _ZN9E081d88fcD1Ev=0x08e3b6a0 _ZN9L081d88fcD1Ev=0x081d88fc _ZN9E081df6c4D1Ev=0x08e310dc _ZN9L081df6c4D1Ev=0x081df6c4 _ZN9E08dc0bd0D1Ev=0x08dc0ba4 _ZN9L08dc0bd0D1Ev=0x08dc0bd0 _ZN9E08dc3658D1Ev=0x08dc362c _ZN9L08dc3658D1Ev=0x08dc3658 _ZN9E08dc6f40D1Ev=0x08dc6f14 _ZN9L08dc6f40D1Ev=0x08dc6f40 _ZN9E08dc70c0D1Ev=0x08dc7094 _ZN9L08dc70c0D1Ev=0x08dc70c0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */

struct E080d8dbc {
    virtual ~E080d8dbc();
    char pad[12];
};
struct L080d8dbc {
    int count;
    int cap;
    E080d8dbc *data;
    E080d8dbc dflt;
    ~L080d8dbc();
};
L080d8dbc::~L080d8dbc()
{
    delete[] data;
    data = 0;
}

struct E080e3054 {
    virtual ~E080e3054();
    char pad[124];
};
struct L080e3054 {
    int count;
    int cap;
    E080e3054 *data;
    E080e3054 dflt;
    ~L080e3054();
};
L080e3054::~L080e3054()
{
    delete[] data;
    data = 0;
}

struct E08111a68 {
    virtual ~E08111a68();
    char pad[60];
};
struct L08111a68 {
    int count;
    int cap;
    E08111a68 *data;
    E08111a68 dflt;
    ~L08111a68();
};
L08111a68::~L08111a68()
{
    delete[] data;
    data = 0;
}

struct E081cca58 {
    virtual ~E081cca58();
    char pad[12];
};
struct L081cca58 {
    int count;
    int cap;
    E081cca58 *data;
    E081cca58 dflt;
    ~L081cca58();
};
L081cca58::~L081cca58()
{
    delete[] data;
    data = 0;
}

struct E081d0528 {
    virtual ~E081d0528();
    char pad[28];
};
struct L081d0528 {
    int count;
    int cap;
    E081d0528 *data;
    E081d0528 dflt;
    ~L081d0528();
};
L081d0528::~L081d0528()
{
    delete[] data;
    data = 0;
}

struct E081d88fc {
    virtual ~E081d88fc();
    char pad[12];
};
struct L081d88fc {
    int count;
    int cap;
    E081d88fc *data;
    E081d88fc dflt;
    ~L081d88fc();
};
L081d88fc::~L081d88fc()
{
    delete[] data;
    data = 0;
}

struct E081df6c4 {
    virtual ~E081df6c4();
    char pad[28];
};
struct L081df6c4 {
    int count;
    int cap;
    E081df6c4 *data;
    E081df6c4 dflt;
    ~L081df6c4();
};
L081df6c4::~L081df6c4()
{
    delete[] data;
    data = 0;
}

struct E08dc0bd0 {
    virtual ~E08dc0bd0();
    char pad[28];
};
struct L08dc0bd0 {
    int count;
    int cap;
    E08dc0bd0 *data;
    E08dc0bd0 dflt;
    ~L08dc0bd0();
};
L08dc0bd0::~L08dc0bd0()
{
    delete[] data;
    data = 0;
}

struct E08dc3658 {
    virtual ~E08dc3658();
    char pad[28];
};
struct L08dc3658 {
    int count;
    int cap;
    E08dc3658 *data;
    E08dc3658 dflt;
    ~L08dc3658();
};
L08dc3658::~L08dc3658()
{
    delete[] data;
    data = 0;
}

struct E08dc6f40 {
    virtual ~E08dc6f40();
    char pad[28];
};
struct L08dc6f40 {
    int count;
    int cap;
    E08dc6f40 *data;
    E08dc6f40 dflt;
    ~L08dc6f40();
};
L08dc6f40::~L08dc6f40()
{
    delete[] data;
    data = 0;
}

struct E08dc70c0 {
    virtual ~E08dc70c0();
    char pad[28];
};
struct L08dc70c0 {
    int count;
    int cap;
    E08dc70c0 *data;
    E08dc70c0 dflt;
    ~L08dc70c0();
};
L08dc70c0::~L08dc70c0()
{
    delete[] data;
    data = 0;
}
