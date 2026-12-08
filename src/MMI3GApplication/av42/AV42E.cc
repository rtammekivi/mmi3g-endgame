/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08433ee0 __asm__("d_09cdbf9c");
extern const char fmt1_08433ee0[] __asm__("s_09516964");
extern const char fmt2_08433ee0[] __asm__("s_09516994");

struct E08433ee0 {
    int m_0;
    char *m_4;
};

const char *nm08433ee0(int *) __asm__("FUN_08426b00");
int val08433ee0(int *) __asm__("FUN_08429668");
E08433ee0 *at08433ee0(char *, int) __asm__("FUN_08433a58");
char *at2_08433ee0(char *, int) __asm__("FUN_08085ef4");
void a0_08433ee0(char *, char *, char *, int *) __asm__("FUN_0847bf2c");
void a1_08433ee0(char *, char *, char *, int *) __asm__("FUN_0847bf7c");
void a2_08433ee0(char *, char *, char *, int *) __asm__("FUN_0847bfcc");
void a4_08433ee0(char *, char *, char *, int *) __asm__("FUN_0847c01c");
void a5_08433ee0(char *, char *, char *, int *) __asm__("FUN_0847c06c");
void a8_08433ee0(char *, char *, char *, unsigned char, int *) __asm__("FUN_0847c0bc");
void clr08433ee0(char *, int, char *) __asm__("FUN_08066840");

struct S08433ee0 {
    char pad[4];
    unsigned char m_4;
    unsigned char m_5;
    char pad2[2];
    char m_8[20];
    int m_28;
};

void f08433ee0(S08433ee0 *self, int *key, int *x) __asm__("FUN_08433ee0");
void f08433ee0(S08433ee0 *self, int *key, int *x)
{
    CHBTrace t(&ti08433ee0);
    t.info(fmt1_08433ee0, self->m_4, self->m_5, nm08433ee0(key), val08433ee0(x));
    for (int i = 0; i < *(int *)self->m_8; i++) {
        switch (*key) {
        case 0:
            a0_08433ee0(at08433ee0(self->m_8, i)->m_4, (char *)self + 4, (char *)self + 5, x);
            break;
        case 1:
            a1_08433ee0(at08433ee0(self->m_8, i)->m_4, (char *)self + 4, (char *)self + 5, x);
            break;
        case 2:
            a2_08433ee0(at08433ee0(self->m_8, i)->m_4, (char *)self + 4, (char *)self + 5, x);
            break;
        case 3:
            a2_08433ee0(at08433ee0(self->m_8, i)->m_4, (char *)self + 4, (char *)self + 5, x);
            break;
        case 4:
            a4_08433ee0(at08433ee0(self->m_8, i)->m_4, (char *)self + 4, (char *)self + 5, x);
            break;
        case 5:
            a5_08433ee0(at08433ee0(self->m_8, i)->m_4, (char *)self + 4, (char *)self + 5, x);
            break;
        case 8:
            if (self->m_28) {
                for (int j = 0; j < self->m_28; j++) {
                    char *p = at08433ee0(self->m_8, i)->m_4;
                    unsigned char e = *at2_08433ee0((char *)&self->m_28, j);
                    a8_08433ee0(p, (char *)self + 4, (char *)self + 5, e, x);
                }
                char c = 0;
                clr08433ee0((char *)&self->m_28, 0, &c);
            } else
                t.info(fmt2_08433ee0);
            break;
        default:
            break;
        }
    }
}
