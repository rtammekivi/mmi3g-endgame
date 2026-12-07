/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9T087cb1d8C1Ev=0x08328cc4 _ZN9T087cb1d8D1Ev=0x08305d40 */
#include "CHBString.h"

struct T087cb1d8 {
    T087cb1d8();
    ~T087cb1d8();
    char m_0[8];
};
extern const char vt087cb1d8[] __asm__("d_096247ac");
extern const char s087cb1d8a[] __asm__("s_096247c0");
extern const char s087cb1d8b[] __asm__("s_096247dc");
extern const char s087cb1d8c[] __asm__("s_096247e8");
void base087cb1d8(void *p) __asm__("FUN_08f5b190");
void list087cb1d8a(void *p, int n) __asm__("FUN_0806c468");
void list087cb1d8b(void *p, int n) __asm__("FUN_085cb354");
const char *tr087cb1d8(const char *s) __asm__("FUN_08049494");
void f087cb1d8(char *self) __asm__("FUN_087cb1d8");

void f087cb1d8(char *self)
{
    base087cb1d8(self);
    *(const char **)self = vt087cb1d8;
    list087cb1d8a(self + 4, 10);
    list087cb1d8b(self + 20, 10);
    T087cb1d8 tmp;
    CHBString s1(s087cb1d8a);
    {
        CHBString s3(tr087cb1d8(s087cb1d8b));
        s1.append(s3);
    }
    s1.append(s087cb1d8c);
}
