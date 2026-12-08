/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CVMRect08436094D1Ev=0x0842f0da */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08436094 __asm__("d_09cdbfb4");
extern const char fmt1_08436094[] __asm__("s_095175a8");
extern const char fmt2_08436094[] __asm__("s_095175f8");
extern const char fmt3_08436094[] __asm__("s_09517644");
extern const char fmt4_08436094[] __asm__("s_09517690");
extern const char fmt5_08436094[] __asm__("s_095176dc");
extern const char fmt6_08436094[] __asm__("s_09517718");

struct CVMRect08436094 {
    short m_0;
    short m_2;
    short m_4;
    short m_6;
    ~CVMRect08436094();
};

struct CVC08436094 {
    CVMRect08436094 getVideoRect() __asm__("FUN_08433564");
    char pad[4];
    unsigned char m_4;
    unsigned char m_5;
};

const char *nm08436094(int *) __asm__("FUN_08426b00");
const char *ga08436094(CVC08436094 *, int *) __asm__("FUN_08433274");
int std08436094(CVC08436094 *) __asm__("FUN_084331e0");
int g08436094(CVC08436094 *) __asm__("FUN_0843352c");
const char *rn08436094(const CVMRect08436094 &) __asm__("FUN_08430c2c");
int h08436094(char *, int *, int *, int) __asm__("FUN_08432ac0");
int h2_08436094(char *, CVC08436094 *, int) __asm__("FUN_08432920");
void h3_08436094(CVC08436094 *, int *, int *) __asm__("FUN_08433ee0");

struct S08436094 {
    unsigned char m_0;
    char pad[3];
    CVC08436094 *m_4;
    char pad2[16];
    char *m_24;
};

int f08436094(S08436094 *self, CVC08436094 *a, int *key, int x) __asm__("FUN_08436094");
int f08436094(S08436094 *self, CVC08436094 *a, int *key, int x)
{
    CHBTrace t(&ti08436094);
    int ret = 0;
    if (self->m_4 && self->m_24) {
        unsigned char s = self->m_4->m_4;
        unsigned char k = self->m_4->m_5;
        t.info(fmt1_08436094, s, k, nm08436094(key), x);
        if (self->m_4 == a) {
            if (*key != 10)
                ret = h08436094(self->m_24, (int *)self->m_4, key, x);
            else
                ret = h2_08436094(self->m_24, self->m_4, x);
            if (ret) {
                switch (*key) {
                case 0:
                case 1:
                case 2:
                case 3: {
                    t.info(fmt2_08436094, self->m_4->m_4, self->m_0, nm08436094(key), ga08436094(self->m_4, key));
                    break;
                }
                case 4: {
                    t.info(fmt2_08436094, self->m_4->m_4, self->m_0, nm08436094(key), std08436094(self->m_4));
                    break;
                }
                case 10: {
                    t.info(fmt2_08436094, self->m_4->m_4, self->m_0, nm08436094(key), g08436094(self->m_4));
                    break;
                }
                case 5: {
                    t.info(fmt3_08436094, self->m_4->m_4, self->m_0, nm08436094(key), rn08436094(self->m_4->getVideoRect()));
                    break;
                }
                case 8: {
                    t.info(fmt4_08436094, self->m_4->m_4, self->m_0, nm08436094(key));
                    break;
                }
                default:
                    t.error(fmt5_08436094, nm08436094(key));
                }
            } else {
                t.error(fmt6_08436094, self->m_4->m_4, self->m_0, nm08436094(key), ga08436094(self->m_4, key));
                int five = 5;
                h3_08436094(self->m_4, key, &five);
            }
        }
    }
    return ret;
}
