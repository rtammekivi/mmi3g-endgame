/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN6Msg848nwEj=0x0807e738 _ZN6Msg848C1EPiii=0x0848eba0 */

struct Msg848 {
    Msg848(int *p, int k, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_40;
    char m_44[68];
};

extern "C" {
int G806ee98(int, int) __asm__("FUN_0806ee98");
void G84893ec(int, int *) __asm__("FUN_084893ec");
void G848dbac(int, int *) __asm__("FUN_0848dbac");
void G806f254(int, int *, int, int) __asm__("FUN_0806f254");
void G806ebec(int, Msg848 *) __asm__("FUN_0806ebec");
}

void FUN_0848dbac(int a, int *b) __asm__("FUN_0848dbac");
void FUN_0848dbac(int a, int *b)
{
    Msg848 *m = new Msg848(b + 2, 0x205, b[0]);
    m->m_40 = b[1];
    G806ebec(a, m);
}

int FUN_08489440(int a, int *b, int c, int d) __asm__("FUN_08489440");
int FUN_08489440(int a, int *b, int c, int d)
{
    int r = 0;
    if (G806ee98(a, c)) {
        b[1] = d;
        G84893ec(a, b);
    } else {
        G806f254(a, b, d, c), r = 1;
    }
    return r;
}

int FUN_0848dbfc(int a, int *b, int c, int d) __asm__("FUN_0848dbfc");
int FUN_0848dbfc(int a, int *b, int c, int d)
{
    int r = 0;
    if (G806ee98(a, c)) {
        b[1] = d;
        G848dbac(a, b);
    } else {
        G806f254(a, b, d, c), r = 1;
    }
    return r;
}
