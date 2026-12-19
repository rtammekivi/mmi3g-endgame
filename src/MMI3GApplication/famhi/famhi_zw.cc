/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void **get0925c668(char *, int) __asm__("FUN_0925c634");
typedef char *(*vf0925c668)(void *);
char *f0925c668(char *self) __asm__("FUN_0925c668");
char *f0925c668(char *self)
{
    char *p = self + 352;
    char *r = self + 600;
    if (*(int *)p) {
        void *o = *get0925c668(p, 0);
        r = (*(vf0925c668 *)(*(char **)o + 52))(o) + 84;
    }
    return r;
}

void **get0925c6a0(char *, int) __asm__("FUN_0925c634");
typedef char *(*vf0925c6a0)(void *);
char *f0925c6a0(char *self) __asm__("FUN_0925c6a0");
char *f0925c6a0(char *self)
{
    char *p = self + 352;
    char *r = self + 600;
    if (*(int *)p) {
        void *o = *get0925c6a0(p, 0);
        r = (*(vf0925c6a0 *)(*(char **)o + 52))(o) + 68;
    }
    return r;
}

void **get0925c6d8(char *, int) __asm__("FUN_0925c634");
typedef char *(*vf0925c6d8)(void *);
char *f0925c6d8(char *self) __asm__("FUN_0925c6d8");
char *f0925c6d8(char *self)
{
    char *p = self + 352;
    char *r = self + 600;
    if (*(int *)p) {
        void *o = *get0925c6d8(p, 0);
        r = (*(vf0925c6d8 *)(*(char **)o + 52))(o) + 52;
    }
    return r;
}

void **get0925c710(char *, int) __asm__("FUN_0925c634");
typedef char *(*vf0925c710)(void *);
char *f0925c710(char *self) __asm__("FUN_0925c710");
char *f0925c710(char *self)
{
    char *p = self + 352;
    char *r = self + 600;
    if (*(int *)p) {
        void *o = *get0925c710(p, 0);
        r = (*(vf0925c710 *)(*(char **)o + 52))(o) + 36;
    }
    return r;
}
