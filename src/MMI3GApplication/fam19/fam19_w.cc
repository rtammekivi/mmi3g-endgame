/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9E08688608C1Ei=0x086878f4 _ZN9B08688608C2Ev=0x0808489c _ZN9S08688608C1Ev=0x08688608 _ZN9E0868dd24C1Ei=0x0868d958 _ZN9B0868dd24C2Ev=0x0808489c _ZN9S0868dd24C1Ev=0x0868dd24 _ZN9E0868de14C1Ei=0x0868d968 _ZN9B0868de14C2Ev=0x0808489c _ZN9S0868de14C1Ev=0x0868de14 _ZN9E0868f828C1Ei=0x0868f45c _ZN9B0868f828C2Ev=0x0808489c _ZN9S0868f828C1Ev=0x0868f828 _ZN9E0868f918C1Ei=0x0868f46c _ZN9B0868f918C2Ev=0x0808489c _ZN9S0868f918C1Ev=0x0868f918 _ZN9E08692efcC1Ei=0x086928d8 _ZN9B08692efcC2Ev=0x0808489c _ZN9S08692efcC1Ev=0x08692efc _ZN9E08692f8cC1Ei=0x0869280a _ZN9B08692f8cC2Ev=0x0808489c _ZN9S08692f8cC1Ev=0x08692f8c _ZN9E08693098C1Ei=0x08692884 _ZN9B08693098C2Ev=0x0808489c _ZN9S08693098C1Ev=0x08693098 _ZN9E08693128C1Ei=0x08692848 _ZN9B08693128C2Ev=0x0808489c _ZN9S08693128C1Ev=0x08693128 _ZN9E08695cd4C1Ei=0x086956b0 _ZN9B08695cd4C2Ev=0x0808489c _ZN9S08695cd4C1Ev=0x08695cd4 _ZN9E08695d64C1Ei=0x086955e2 _ZN9B08695d64C2Ev=0x0808489c _ZN9S08695d64C1Ev=0x08695d64 _ZN9E08695e70C1Ei=0x0869565c _ZN9B08695e70C2Ev=0x0808489c _ZN9S08695e70C1Ev=0x08695e70 _ZN9E08695f00C1Ei=0x08695620 _ZN9B08695f00C2Ev=0x0808489c _ZN9S08695f00C1Ev=0x08695f00 _ZN9E086df980C1Ei=0x086df714 _ZN9B086df980C2Ev=0x0808489c _ZN9S086df980C1Ev=0x086df980 _ZN9E086e1cb0C1Ei=0x086e1c40 _ZN9B086e1cb0C2Ev=0x0808489c _ZN9S086e1cb0C1Ev=0x086e1cb0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 */

struct E08688608 {
    int v;
    E08688608(int x = 0);
    ~E08688608();
};
struct B08688608 {
    int count;
    int cap;
    B08688608();
};
struct S08688608 : B08688608 {
    E08688608 *data;
    E08688608 dflt;
    S08688608();
};
S08688608::S08688608() : data(new E08688608[cap])
{
}

struct E0868dd24 {
    int v;
    E0868dd24(int x = 0);
    ~E0868dd24();
};
struct B0868dd24 {
    int count;
    int cap;
    B0868dd24();
};
struct S0868dd24 : B0868dd24 {
    E0868dd24 *data;
    E0868dd24 dflt;
    S0868dd24();
};
S0868dd24::S0868dd24() : data(new E0868dd24[cap])
{
}

struct E0868de14 {
    int v;
    E0868de14(int x = 0);
    ~E0868de14();
};
struct B0868de14 {
    int count;
    int cap;
    B0868de14();
};
struct S0868de14 : B0868de14 {
    E0868de14 *data;
    E0868de14 dflt;
    S0868de14();
};
S0868de14::S0868de14() : data(new E0868de14[cap])
{
}

struct E0868f828 {
    int v;
    E0868f828(int x = 0);
    ~E0868f828();
};
struct B0868f828 {
    int count;
    int cap;
    B0868f828();
};
struct S0868f828 : B0868f828 {
    E0868f828 *data;
    E0868f828 dflt;
    S0868f828();
};
S0868f828::S0868f828() : data(new E0868f828[cap])
{
}

struct E0868f918 {
    int v;
    E0868f918(int x = 0);
    ~E0868f918();
};
struct B0868f918 {
    int count;
    int cap;
    B0868f918();
};
struct S0868f918 : B0868f918 {
    E0868f918 *data;
    E0868f918 dflt;
    S0868f918();
};
S0868f918::S0868f918() : data(new E0868f918[cap])
{
}

struct E08692efc {
    int v;
    E08692efc(int x = 0);
    ~E08692efc();
};
struct B08692efc {
    int count;
    int cap;
    B08692efc();
};
struct S08692efc : B08692efc {
    E08692efc *data;
    E08692efc dflt;
    S08692efc();
};
S08692efc::S08692efc() : data(new E08692efc[cap])
{
}

struct E08692f8c {
    int v;
    E08692f8c(int x = 0);
    ~E08692f8c();
};
struct B08692f8c {
    int count;
    int cap;
    B08692f8c();
};
struct S08692f8c : B08692f8c {
    E08692f8c *data;
    E08692f8c dflt;
    S08692f8c();
};
S08692f8c::S08692f8c() : data(new E08692f8c[cap])
{
}

struct E08693098 {
    int v;
    E08693098(int x = 0);
    ~E08693098();
};
struct B08693098 {
    int count;
    int cap;
    B08693098();
};
struct S08693098 : B08693098 {
    E08693098 *data;
    E08693098 dflt;
    S08693098();
};
S08693098::S08693098() : data(new E08693098[cap])
{
}

struct E08693128 {
    int v;
    E08693128(int x = 0);
    ~E08693128();
};
struct B08693128 {
    int count;
    int cap;
    B08693128();
};
struct S08693128 : B08693128 {
    E08693128 *data;
    E08693128 dflt;
    S08693128();
};
S08693128::S08693128() : data(new E08693128[cap])
{
}

struct E08695cd4 {
    int v;
    E08695cd4(int x = 0);
    ~E08695cd4();
};
struct B08695cd4 {
    int count;
    int cap;
    B08695cd4();
};
struct S08695cd4 : B08695cd4 {
    E08695cd4 *data;
    E08695cd4 dflt;
    S08695cd4();
};
S08695cd4::S08695cd4() : data(new E08695cd4[cap])
{
}

struct E08695d64 {
    int v;
    E08695d64(int x = 0);
    ~E08695d64();
};
struct B08695d64 {
    int count;
    int cap;
    B08695d64();
};
struct S08695d64 : B08695d64 {
    E08695d64 *data;
    E08695d64 dflt;
    S08695d64();
};
S08695d64::S08695d64() : data(new E08695d64[cap])
{
}

struct E08695e70 {
    int v;
    E08695e70(int x = 0);
    ~E08695e70();
};
struct B08695e70 {
    int count;
    int cap;
    B08695e70();
};
struct S08695e70 : B08695e70 {
    E08695e70 *data;
    E08695e70 dflt;
    S08695e70();
};
S08695e70::S08695e70() : data(new E08695e70[cap])
{
}

struct E08695f00 {
    int v;
    E08695f00(int x = 0);
    ~E08695f00();
};
struct B08695f00 {
    int count;
    int cap;
    B08695f00();
};
struct S08695f00 : B08695f00 {
    E08695f00 *data;
    E08695f00 dflt;
    S08695f00();
};
S08695f00::S08695f00() : data(new E08695f00[cap])
{
}

struct E086df980 {
    int v;
    E086df980(int x = 0);
    ~E086df980();
};
struct B086df980 {
    int count;
    int cap;
    B086df980();
};
struct S086df980 : B086df980 {
    E086df980 *data;
    E086df980 dflt;
    S086df980();
};
S086df980::S086df980() : data(new E086df980[cap])
{
}

struct E086e1cb0 {
    int v;
    E086e1cb0(int x = 0);
    ~E086e1cb0();
};
struct B086e1cb0 {
    int count;
    int cap;
    B086e1cb0();
};
struct S086e1cb0 : B086e1cb0 {
    E086e1cb0 *data;
    E086e1cb0 dflt;
    S086e1cb0();
};
S086e1cb0::S086e1cb0() : data(new E086e1cb0[cap])
{
}
