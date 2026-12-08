/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Tgt0837cd7c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void call();
};

class C0837cd7c {
public:
    void f() __asm__("FUN_0837cd7c");

private:
    char m_0[0x1fc];
    Tgt0837cd7c *m_t;
};

void C0837cd7c::f()
{
    m_t->call();
}

struct B0837d5a8 {
    unsigned code() __asm__("FUN_0837d498");
    int f() __asm__("FUN_0837d5a8");
    int g() __asm__("FUN_0837d5d4");
};

int B0837d5a8::f()
{
    unsigned c = code();
    switch (c) {
    case 0: case 1: case 2: case 3: case 10:
        return 1;
    default:
        return 0;
    }
}

int B0837d5a8::g()
{
    unsigned c = code();
    switch (c) {
    case 7: case 8: case 9: case 13:
        return 1;
    default:
        return 0;
    }
}
