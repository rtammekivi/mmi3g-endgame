/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
int FUN_093c7a00(int, char *, int);

int FUN_093c7ae0(int h, char a, char b)
{
    char buf[4];
    buf[0] = 0;
    buf[1] = 0;
    buf[2] = a;
    buf[3] = b;
    return FUN_093c7a00(h, buf, 4);
}

extern char d_09a252e8[];
struct O {
    void *vt;
    int p;
    int w[4];
    char c24;
    char c[4];
    char c29;
    char pad[2];
    int z32;
};

void FUN_093ac838(O *o, int p)
{
    o->vt = d_09a252e8;
    o->c24 = 0;
    o->p = p;
    o->c29 = -1;
    o->z32 = 0;
    for (unsigned char i = 0; i < 4; i++) {
        o->w[i] = 0;
        o->c[i] = 0;
    }
}
}
