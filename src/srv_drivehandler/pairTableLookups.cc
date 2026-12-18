/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct P0806d160 {
    int key;
    int value;
};

extern const P0806d160 table0806d160[4] __asm__("d_0807d6b8");
int lookup0806d160(int key) __asm__("FUN_0806d160");

int lookup0806d160(int key)
{
    P0806d160 t[4];
    memcpy(t, table0806d160, sizeof(t));
    for (unsigned i = 0; i < 4; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}

struct P0806d1a8 {
    int key;
    int value;
};

extern const P0806d1a8 table0806d1a8[4] __asm__("d_0807d6b8");
int lookup0806d1a8(int key) __asm__("FUN_0806d1a8");

int lookup0806d1a8(int key)
{
    P0806d1a8 t[4];
    memcpy(t, table0806d1a8, sizeof(t));
    for (unsigned i = 0; i < 4; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}

struct P0806d238 {
    int key;
    int value;
};

extern const P0806d238 table0806d238[4] __asm__("d_0807d6b8");
int lookup0806d238(int key) __asm__("FUN_0806d238");

int lookup0806d238(int key)
{
    P0806d238 t[4];
    memcpy(t, table0806d238, sizeof(t));
    for (unsigned i = 0; i < 4; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}

struct P0806d3e8 {
    int key;
    int value;
};

extern const P0806d3e8 table0806d3e8[4] __asm__("d_0807d6b8");
int lookup0806d3e8(int key) __asm__("FUN_0806d3e8");

int lookup0806d3e8(int key)
{
    P0806d3e8 t[4];
    memcpy(t, table0806d3e8, sizeof(t));
    for (unsigned i = 0; i < 4; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}

struct P0806d1f0 {
    int key;
    int value;
};

extern const P0806d1f0 table0806d1f0[3] __asm__("d_0807d6d8");
int lookup0806d1f0(int key) __asm__("FUN_0806d1f0");

int lookup0806d1f0(int key)
{
    P0806d1f0 t[3];
    memcpy(t, table0806d1f0, sizeof(t));
    for (unsigned i = 0; i < 3; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}

struct P0806d280 {
    int key;
    int value;
};

extern const P0806d280 table0806d280[6] __asm__("d_0807d6f0");
int lookup0806d280(int key) __asm__("FUN_0806d280");

int lookup0806d280(int key)
{
    P0806d280 t[6];
    memcpy(t, table0806d280, sizeof(t));
    for (unsigned i = 0; i < 6; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}

struct P0806d2c8 {
    int key;
    int value;
};

extern const P0806d2c8 table0806d2c8[5] __asm__("d_0807d720");
int lookup0806d2c8(int key) __asm__("FUN_0806d2c8");

int lookup0806d2c8(int key)
{
    P0806d2c8 t[5];
    memcpy(t, table0806d2c8, sizeof(t));
    for (unsigned i = 0; i < 5; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}

struct P0806d310 {
    int key;
    int value;
};

extern const P0806d310 table0806d310[7] __asm__("d_0807d748");
int lookup0806d310(int key) __asm__("FUN_0806d310");

int lookup0806d310(int key)
{
    P0806d310 t[7];
    memcpy(t, table0806d310, sizeof(t));
    for (unsigned i = 0; i < 7; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}

struct P0806d358 {
    int key;
    int value;
};

extern const P0806d358 table0806d358[7] __asm__("d_0807d780");
int lookup0806d358(int key) __asm__("FUN_0806d358");

int lookup0806d358(int key)
{
    P0806d358 t[7];
    memcpy(t, table0806d358, sizeof(t));
    for (unsigned i = 0; i < 7; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}

struct P0806d3a0 {
    int key;
    int value;
};

extern const P0806d3a0 table0806d3a0[2] __asm__("d_0807d7b8");
int lookup0806d3a0(int key) __asm__("FUN_0806d3a0");

int lookup0806d3a0(int key)
{
    P0806d3a0 t[2];
    memcpy(t, table0806d3a0, sizeof(t));
    for (unsigned i = 0; i < 2; i++)
        if (t[i].key == key)
            return t[i].value;
    return 0;
}
