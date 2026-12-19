/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN1PD1Ev=0x08094ab4 */
void operator delete(void *);
struct P {
    ~P();
};
struct O {
    virtual ~O();
};
struct E1 {
    int a;
    P *p;
};
struct E2 {
    int a;
    O *o;
};
extern int vt[] __asm__("d_09984b00");
E1 *at1(char *, int) __asm__("FUN_0843f930");
E2 *at2(char *, int) __asm__("FUN_0904b06c");
void l1(char *) __asm__("FUN_0843f790");
void l2(char *) __asm__("FUN_0904af54");
void f0904b080(char *self) __asm__("FUN_0904b080");

void f0904b080(char *self)
{
    *(int *)self = (int)vt;
    int i;
    for (i = 0; i < *(int *)(self + 4); i++) {
        P *p = at1(self + 4, i)->p;
        if (p)
            delete p;
    }
    for (i = 0; i < *(int *)(self + 32); i++) {
        O *o = at2(self + 32, i)->o;
        if (o)
            delete o;
    }
    l2(self + 32);
    l1(self + 4);
    operator delete(self);
}

