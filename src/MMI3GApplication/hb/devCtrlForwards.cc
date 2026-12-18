/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9S08f8307cD1Ev=0x0807d524 */

int get08ff9278(void *p) __asm__("FUN_08ff9278");
int get08ff92b2(void *p) __asm__("FUN_08ff92b2");
int get08ff94ce(void *p) __asm__("FUN_08ff94ce");
void use08c5d65c(int v) __asm__("FUN_08c5d65c");

void f08f82aa0(char *self, int b) __asm__("FUN_08f82aa0");
void f08f82aa0(char *self, int b)
{
    if (b) {
        void (*u)(int) = use08c5d65c;
        u(get08ff9278(*(void **)(self + 4)));
        u(get08ff92b2(*(void **)(self + 4)));
        use08c5d65c(get08ff94ce(*(void **)(self + 4)));
    }
}

struct S08f8307c {
    ~S08f8307c();
    char m_d[24];
};

int get08ff9302(void *p) __asm__("FUN_08ff9302");
S08f8307c mk08f6ee84(void *b) __asm__("FUN_08f6ee84");
int use08f825c0(int h, const S08f8307c &s) __asm__("FUN_08f825c0");
int fin08c6d43a(int h) __asm__("FUN_08c6d43a");

void f08f8307c(char *self, void *b) __asm__("FUN_08f8307c");
void f08f8307c(char *self, void *b)
{
    int (*g)(void *) = get08ff9302;
    int h = g(*(void **)(self + 4));
    use08f825c0(h, mk08f6ee84(b));
    fin08c6d43a(g(*(void **)(self + 4)));
}

int get08ff9492(void *p) __asm__("FUN_08ff9492");
int set08f829e4(int h, int v) __asm__("FUN_08f829e4");
void fail0807eea8(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");
extern const char file08f82d2c[] __asm__("s_099371f8");
extern const char msg08f82d2c[] __asm__("s_09937238");

void f08f82d2c(char *self, int v) __asm__("FUN_08f82d2c");
void f08f82d2c(char *self, int v)
{
    switch (v) {
    case 0:
        set08f829e4(get08ff9492(*(void **)(self + 4)), 0);
        break;
    case 1:
        set08f829e4(get08ff9492(*(void **)(self + 4)), 1);
        break;
    case 2:
        set08f829e4(get08ff9492(*(void **)(self + 4)), 2);
        break;
    default:
        fail0807eea8(123, file08f82d2c, msg08f82d2c);
        return;
    }
    fin08c6d43a(get08ff9492(*(void **)(self + 4)));
}

int get08ff933e(void *p) __asm__("FUN_08ff933e");
int set08f82664(int h, int v) __asm__("FUN_08f82664");
extern const char msg08f82e80[] __asm__("s_0993725c");

void f08f82e80(char *self, int v) __asm__("FUN_08f82e80");
void f08f82e80(char *self, int v)
{
    switch (v) {
    case 0:
        set08f82664(get08ff933e(*(void **)(self + 4)), 0);
        break;
    case 1:
        set08f82664(get08ff933e(*(void **)(self + 4)), 1);
        break;
    case 2:
        set08f82664(get08ff933e(*(void **)(self + 4)), 2);
        break;
    default:
        fail0807eea8(0x9e, file08f82d2c, msg08f82e80);
        return;
    }
    fin08c6d43a(get08ff933e(*(void **)(self + 4)));
}
