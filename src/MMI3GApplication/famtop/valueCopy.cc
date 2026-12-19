/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
unsigned len(const char *s) __asm__("FUN_08048f00");
char *cpy(char *d, const char *s) __asm__("FUN_08048cd0");
struct E;
int lookup(const char *s, int def, const E *t, int n, int *found) __asm__("FUN_0922951c");
extern const E tb8978[] __asm__("d_099e8978");
extern const E tb8938[] __asm__("d_099e8938");
extern const E tb8918[] __asm__("d_099e8918");
char *allocA(void *a, unsigned n) __asm__("FUN_0922c704");
char *allocB(void *a, unsigned n) __asm__("FUN_0922c5fc");
struct VA {
    char *s;
    int e;
    int a;
    int b;
    int c;
};
struct VB {
    char *s;
    char *t;
    int a;
    int e;
    int f;
};
char *alloc(void *a, unsigned n) __asm__("FUN_0922c4cc");
struct V {
    char *s;
    int i;
};
int f0922c50c(void *a, V *v, int kind, char **src) __asm__("FUN_0922c50c");
int f0922c50c(void *a, V *v, int kind, char **src)
{
    switch (kind) {
    case 0: {
        char *p = alloc(a, len(*src) + 1);
        cpy(p, *src);
        v->s = p;
        break;
    }
    case 1:
        v->i = (int)*src;
        break;
    default:
        return 0;
    }
    return 1;
}
int f0922c744(void *a, VA *v, int kind, char **src) __asm__("FUN_0922c744");
int f0922c744(void *a, VA *v, int kind, char **src)
{
    int ok = 1;
    switch (kind) {
    case 0: {
        char *p = allocA(a, len(*src) + 1);
        cpy(p, *src);
        v->s = p;
        break;
    }
    case 1:
        v->a = (int)*src;
        break;
    case 2:
        v->b = (int)*src;
        break;
    case 3:
        v->c = (int)*src;
        break;
    case 4:
        v->e = lookup(*src, 0, tb8978, 3, &ok);
        break;
    default:
        ok = 0;
        break;
    }
    return ok;
}
int f0922c63c(void *a, VB *v, int kind, char **src) __asm__("FUN_0922c63c");
int f0922c63c(void *a, VB *v, int kind, char **src)
{
    int ok = 1;
    switch (kind) {
    case 0: {
        char *p = allocB(a, len(*src) + 1);
        cpy(p, *src);
        v->s = p;
        break;
    }
    case 1: {
        char *p = allocB(a, len(*src) + 1);
        cpy(p, *src);
        v->t = p;
        break;
    }
    case 2:
        v->a = (int)*src;
        break;
    case 3:
        v->e = lookup(*src, 0, tb8938, 3, &ok);
        break;
    case 4:
        v->f = lookup(*src, 0, tb8918, 4, &ok);
        break;
    default:
        ok = 0;
        break;
    }
    return ok;
}
