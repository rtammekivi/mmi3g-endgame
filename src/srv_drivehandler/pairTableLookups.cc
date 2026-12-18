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
