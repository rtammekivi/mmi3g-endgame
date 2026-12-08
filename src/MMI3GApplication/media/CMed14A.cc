/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
typedef void (*Fn)(void *);

void g08774dac(void *) __asm__("FUN_087a4b3c");
void h08774dac(void *) __asm__("FUN_087a4bac");

struct F08774dac {
    char pad[8];
    unsigned short a;
    unsigned short b;
};

void f08774dac(char *self, int *a) __asm__("FUN_08774dac");

void f08774dac(char *self, int *a)
{
    int vt = *(int *)(self + 20);
    (*(Fn *)(vt + 160))(self + 20);
    F08774dac *x = (F08774dac *)(self + 0x1adc);
    if (x->a & 2) {
        int b = (x->a >> 2) & 1;
        g08774dac(x);
        if (*a == 0) {
            if (b) {
                int v = *(int *)self;
                (*(Fn *)(v + 44))(self);
            }
        }
    } else if (x->b & 2) {
        int b = (x->b >> 2) & 1;
        h08774dac(x);
        if (*a == 0) {
            if (b) {
                int v = *(int *)self;
                (*(Fn *)(v + 52))(self);
            }
        }
    }
}
