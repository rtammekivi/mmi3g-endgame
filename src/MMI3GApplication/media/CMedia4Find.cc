/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct T12 {
    char d[12];
};
struct T20 {
    char d[20];
};
struct T8 {
    char d[8];
};

int i5ac(void *l, int key) __asm__("FUN_087cb5ac");
void *ix4b0(void *l, int i) __asm__("FUN_087cb4b0");
int cm520(void *l, void *e, const T12 *key) __asm__("FUN_087cb520");
int f087cb600(int *l, const T12 *key) __asm__("FUN_087cb600");

int f087cb600(int *l, const T12 *key)
{
    int i = i5ac(l, (int)key);
    if (i >= l[0] || cm520(l + 7, ix4b0(l, i), key) != 0)
        i = -1;
    return i;
}

int i1cc(void *l, int key) __asm__("FUN_087d01cc");
void *ix98(void *l, int i) __asm__("FUN_087cff98");
int cm128(void *l, void *e, const T20 *key) __asm__("FUN_087d0128");
int f087d16ac(int *l, const T20 *key) __asm__("FUN_087d16ac");

int f087d16ac(int *l, const T20 *key)
{
    int i = i1cc(l, (int)key);
    if (i >= l[0] || cm128(l + 9, ix98(l, i), key) != 0)
        i = -1;
    return i;
}

int i5b8(void *l, int key) __asm__("FUN_087b45b8");
void *ix358(void *l, int i) __asm__("FUN_087b4358");
int cm4e8(void *l, void *e, const T20 *key) __asm__("FUN_087b44e8");
int f087b578c(int *l, const T20 *key) __asm__("FUN_087b578c");

int f087b578c(int *l, const T20 *key)
{
    int i = i5b8(l, (int)key);
    if (i >= l[0] || cm4e8(l + 9, ix358(l, i), key) != 0)
        i = -1;
    return i;
}

void sc087cb658(T8 *s) __asm__("FUN_08327dec");
void sd087cb658(T8 *s) __asm__("FUN_08327d48");
void kc087cb658(T12 *k, int key, T8 *s) __asm__("FUN_087cb2f8");
void kd087cb658(T12 *k) __asm__("FUN_087cb2c0");
int f087cb658(int *l, int key) __asm__("FUN_087cb658");

struct Tmp20 {
    T12 k;
    T8 s;
};

int f087cb658(int *l, int key)
{
    Tmp20 t;
    sc087cb658(&t.s);
    kc087cb658(&t.k, key, &t.s);
    int r = f087cb600(l, &t.k);
    kd087cb658(&t.k);
    sd087cb658(&t.s);
    return r;
}

void *ms36(void *p, int v, unsigned n) __asm__("FUN_0804b7cc");
void kc087d1704(T20 *k, int key, void *z) __asm__("FUN_087cff10");
void kd087d1704(T20 *k) __asm__("FUN_087cff30");
int f087d1704(int *l, int key) __asm__("FUN_087d1704");

struct Tmp36 {
    T20 k;
    char z[16];
};

int f087d1704(int *l, int key)
{
    Tmp36 t;
    ms36(t.z, 0, 16);
    kc087d1704(&t.k, key, t.z);
    int r = f087d16ac(l, &t.k);
    kd087d1704(&t.k);
    return r;
}

void kc087b57e4(T20 *k, int key, void *z) __asm__("FUN_087b3728");
void kd087b57e4(T20 *k) __asm__("FUN_087b3748");
int f087b57e4(int *l, int key) __asm__("FUN_087b57e4");

int f087b57e4(int *l, int key)
{
    Tmp36 t;
    ms36(t.z, 0, 16);
    kc087b57e4(&t.k, key, t.z);
    int r = f087b578c(l, &t.k);
    kd087b57e4(&t.k);
    return r;
}
