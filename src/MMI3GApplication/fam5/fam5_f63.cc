/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int find08709334(char *, int) __asm__("FUN_0806ee98");
void upd08709334(char *, int *) __asm__("FUN_087092e0");
void ins08709334(char *, int *, int, int) __asm__("FUN_0806f254");
int f08709334(char *self, int *x, int a, int b) __asm__("FUN_08709334");
int f08709334(char *self, int *x, int a, int b)
{
    int r = 0;
    if (find08709334(self, a)) {
        x[4 / 4] = b;
        upd08709334(self, x);
    } else {
        ins08709334(self, x, b, a);
        r = 1;
    }
    return r;
}

int find0871fa20(char *, int) __asm__("FUN_0806ee98");
void upd0871fa20(char *, int *) __asm__("FUN_0871f9cc");
void ins0871fa20(char *, int *, int, int) __asm__("FUN_0806f254");
int f0871fa20(char *self, int *x, int a, int b) __asm__("FUN_0871fa20");
int f0871fa20(char *self, int *x, int a, int b)
{
    int r = 0;
    if (find0871fa20(self, a)) {
        x[4 / 4] = b;
        upd0871fa20(self, x);
    } else {
        ins0871fa20(self, x, b, a);
        r = 1;
    }
    return r;
}

int find08723130(char *, int) __asm__("FUN_0806ee98");
void upd08723130(char *, int *) __asm__("FUN_087230dc");
void ins08723130(char *, int *, int, int) __asm__("FUN_0806f254");
int f08723130(char *self, int *x, int a, int b) __asm__("FUN_08723130");
int f08723130(char *self, int *x, int a, int b)
{
    int r = 0;
    if (find08723130(self, a)) {
        x[4 / 4] = b;
        upd08723130(self, x);
    } else {
        ins08723130(self, x, b, a);
        r = 1;
    }
    return r;
}

int find0872935c(char *, int) __asm__("FUN_0806ee98");
void upd0872935c(char *, int *) __asm__("FUN_08729308");
void ins0872935c(char *, int *, int, int) __asm__("FUN_0806f254");
int f0872935c(char *self, int *x, int a, int b) __asm__("FUN_0872935c");
int f0872935c(char *self, int *x, int a, int b)
{
    int r = 0;
    if (find0872935c(self, a)) {
        x[4 / 4] = b;
        upd0872935c(self, x);
    } else {
        ins0872935c(self, x, b, a);
        r = 1;
    }
    return r;
}
