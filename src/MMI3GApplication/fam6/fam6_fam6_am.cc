/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct H08953252 { char pad[4]; int **t; };
typedef void (*F08953252)(int **, int *, int, int *);
void f08953252(H08953252 *h, int x) __asm__("FUN_08953252");
void f08953252(H08953252 *h, int x)
{
    int **t = h->t;
    int *vt = *t;
    int k[2];
    k[0] = 1;
    k[1] = 2;
    ((F08953252)vt[(64 + 24) / 4])(t, &k[0], x, &k[1]);
}

struct H089532b4 { char pad[4]; int **t; };
typedef void (*F089532b4)(int **, int *, int, int *);
void f089532b4(H089532b4 *h, int x) __asm__("FUN_089532b4");
void f089532b4(H089532b4 *h, int x)
{
    int **t = h->t;
    int *vt = *t;
    int k[2];
    k[0] = 1;
    k[1] = 2;
    ((F089532b4)vt[(64 + 32) / 4])(t, &k[0], x, &k[1]);
}

struct H089532e0 { char pad[4]; int **t; };
typedef void (*F089532e0)(int **, int *, int, int *);
void f089532e0(H089532e0 *h, int x) __asm__("FUN_089532e0");
void f089532e0(H089532e0 *h, int x)
{
    int **t = h->t;
    int *vt = *t;
    int k[2];
    k[0] = 1;
    k[1] = 2;
    ((F089532e0)vt[(64 + 40) / 4])(t, &k[0], x, &k[1]);
}

struct H08953340 { char pad[4]; int **t; };
typedef void (*F08953340)(int **, int *, int, int *);
void f08953340(H08953340 *h, int x) __asm__("FUN_08953340");
void f08953340(H08953340 *h, int x)
{
    int **t = h->t;
    int *vt = *t;
    int k[2];
    k[0] = 1;
    k[1] = 2;
    ((F08953340)vt[(64 + 48) / 4])(t, &k[0], x, &k[1]);
}
