/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CVMRect08435c04D1Ev=0x0842f0da */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08435c04 __asm__("d_09cdbfb4");
extern const char fmt1_08435c04[] __asm__("s_09517388");
extern const char fmt2_08435c04[] __asm__("s_095173c4");
extern const char fmt3_08435c04[] __asm__("s_09517408");
extern const char fmt4_08435c04[] __asm__("s_0951744c");
extern const char fmt5_08435c04[] __asm__("s_0951748c");
extern const char fmt6_08435c04[] __asm__("s_095174bc");
extern const char fmt7_08435c04[] __asm__("s_0951750c");

struct CVMRect08435c04 {
    short m_0;
    short m_2;
    short m_4;
    short m_6;
    ~CVMRect08435c04();
};

struct CVC08435c04 {
    CVMRect08435c04 getVideoRect() __asm__("FUN_08433564");
    char pad[4];
    unsigned char m_4;
    unsigned char m_5;
};

const char *nm08435c04(int *) __asm__("FUN_08426b00");
const char *ga08435c04(CVC08435c04 *, int *) __asm__("FUN_08433274");
int std08435c04(CVC08435c04 *) __asm__("FUN_084331e0");
int g08435c04(CVC08435c04 *) __asm__("FUN_0843352c");
const char *rn08435c04(const CVMRect08435c04 &) __asm__("FUN_08430c2c");
int h08435c04(char *, int *, int *, int) __asm__("FUN_08432ac0");
int h2_08435c04(char *, CVC08435c04 *, int) __asm__("FUN_08432920");
void h3_08435c04(CVC08435c04 *, int *, int *) __asm__("FUN_08433ee0");
void ap08435c04(CVC08435c04 *, int *) __asm__("FUN_08434618");

struct S08435c04 {
    unsigned char m_0;
    char pad[3];
    CVC08435c04 *m_4;
    char pad2[16];
    char *m_24;
};

int f08435c04(S08435c04 *self, int *key, int x) __asm__("FUN_08435c04");
int f08435c04(S08435c04 *self, int *key, int x)
{
    CHBTrace t(&ti08435c04);
    int ret = 0;
    if (self->m_4 && self->m_24) {
        unsigned char s = self->m_4->m_4;
        unsigned char k = self->m_0;
        t.info(fmt1_08435c04, s, k, nm08435c04(key), x);
        if (*key != 10)
            ret = h08435c04(self->m_24, (int *)self->m_4, key, x);
        else
            ret = h2_08435c04(self->m_24, self->m_4, x);
        if (ret) {
            switch (*key) {
            case 0:
            case 1:
            case 2:
            case 3: {
                t.info(fmt2_08435c04, self->m_4->m_4, self->m_0, nm08435c04(key), ga08435c04(self->m_4, key));
                break;
            }
            case 4: {
                t.info(fmt2_08435c04, self->m_4->m_4, self->m_0, nm08435c04(key), std08435c04(self->m_4));
                break;
            }
            case 10: {
                t.info(fmt2_08435c04, self->m_4->m_4, self->m_0, nm08435c04(key), g08435c04(self->m_4));
                break;
            }
            case 5: {
                t.info(fmt3_08435c04, self->m_4->m_4, self->m_0, nm08435c04(key), rn08435c04(self->m_4->getVideoRect()));
                break;
            }
            case 8: {
                t.info(fmt4_08435c04, self->m_4->m_4, self->m_0, nm08435c04(key));
                break;
            }
            default:
                t.error(fmt5_08435c04, nm08435c04(key));
            }
            ap08435c04(self->m_4, key);
        } else {
            t.error(fmt6_08435c04, self->m_4->m_4, self->m_0, nm08435c04(key), ga08435c04(self->m_4, key));
            int five = 5;
            h3_08435c04(self->m_4, key, &five);
        }
    } else {
        t.error(fmt7_08435c04, self->m_0, nm08435c04(key));
    }
    return ret;
}
