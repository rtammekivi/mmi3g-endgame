/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9L08329510C1Ev=0x0832c774 _ZN9L08329510D1Ev=0x0832ca78 _ZN9L08329584C1Ev=0x0832c774 _ZN9L08329584D1Ev=0x0832ca78 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L08329510 {
    L08329510();
    ~L08329510();
    int v;
};
void init08329510(char *r) __asm__("FUN_08328b84");
void fill08329510(void *a, void *b, L08329510 *t) __asm__("FUN_08331bb0");
void *get08329510(L08329510 *t) __asm__("FUN_0832c5e4");
int conv08329510(void *p) __asm__("FUN_08328d28");
void done08329510(char *r) __asm__("FUN_08328a90");
void f08329510(char *r, void *a, void *b) __asm__("FUN_08329510");
void f08329510(char *r0, void *a, void *b)
{
    register char *r __asm__("r10") = r0;
    init08329510(r);
    *r = 5;
    L08329510 t;
    fill08329510(a, b, &t);
    *(int *)(r + 4) = conv08329510(get08329510(&t));
    done08329510(r);
}

struct L08329584 {
    L08329584();
    ~L08329584();
    int v;
};
void init08329584(char *r) __asm__("FUN_08328b84");
void fill08329584(void *a, void *b, L08329584 *t) __asm__("FUN_08331c34");
void *get08329584(L08329584 *t) __asm__("FUN_0832c5e4");
int conv08329584(void *p) __asm__("FUN_08328d28");
void done08329584(char *r) __asm__("FUN_08328a90");
void f08329584(char *r, void *a, void *b) __asm__("FUN_08329584");
void f08329584(char *r0, void *a, void *b)
{
    register char *r __asm__("r10") = r0;
    init08329584(r);
    *r = 6;
    L08329584 t;
    fill08329584(a, b, &t);
    *(int *)(r + 4) = conv08329584(get08329584(&t));
    done08329584(r);
}
